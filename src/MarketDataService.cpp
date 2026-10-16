
#include "MarketDataService.h"

#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>

using namespace std;
using json = nlohmann::json;

// Append HTTP response data.
static size_t writeCallback(
    char* data,
    size_t size,
    size_t count,
    string* response
) {
    const size_t bytes = size * count;
    response->append(data, bytes);
    return bytes;
}

// Load the API key from .env only when it is not already set.
static void loadEnvFile() {
    const char* existingKey = getenv("TWELVE_DATA_API_KEY");

    if (existingKey != nullptr && existingKey[0] != '\0') {
        return;
    }

    ifstream file(".env");
    if (!file.is_open()) {
        return;
    }

    string line;
    const string prefix = "TWELVE_DATA_API_KEY=";

    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        if (line.rfind(prefix, 0) != 0) {
            continue;
        }

        string value = line.substr(prefix.length());

        const size_t first =
            value.find_first_not_of(" \t\r\n");

        if (first == string::npos) {
            continue;
        }

        const size_t last =
            value.find_last_not_of(" \t\r\n");

        value = value.substr(first, last - first + 1);

        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }

        if (value.empty()) {
            continue;
        }

#ifdef _WIN32
        if (_putenv_s("TWELVE_DATA_API_KEY", value.c_str()) != 0) {
            throw runtime_error("Could not set the API key environment variable.");
        }
#else
        if (setenv("TWELVE_DATA_API_KEY", value.c_str(), 0) != 0) {
            throw runtime_error("Could not set the API key environment variable.");
        }
#endif

        return;
    }
}

// Retrieve the API key, loading .env whenever necessary.
static string getApiKey() {
    loadEnvFile();

    const char* key = getenv("TWELVE_DATA_API_KEY");

    if (key == nullptr || key[0] == '\0') {
        throw runtime_error(
            "TWELVE_DATA_API_KEY is not set. "
            "Check your .env file in the project root."
        );
    }

    return key;
}

// URL-encode a query parameter using libcurl.
static string urlEncode(CURL* curl, const string& value) {
    if (value.size() >
        static_cast<size_t>(numeric_limits<int>::max())) {
        throw runtime_error("Query parameter is too long.");
    }

    char* encoded = curl_easy_escape(
        curl,
        value.c_str(),
        static_cast<int>(value.size())
    );

    if (encoded == nullptr) {
        throw runtime_error("Failed to encode URL parameter.");
    }

    string result(encoded);
    curl_free(encoded);

    return result;
}

// Check Twelve Data API error responses.
static void checkApiError(const json& data) {
    if (data.contains("status") &&
        data["status"].is_string() &&
        data["status"].get<string>() == "error") {

        string message = "Unknown API error.";

        if (data.contains("message") &&
            data["message"].is_string()) {
            message = data["message"].get<string>();
        }

        throw runtime_error("Twelve Data error: " + message);
    }
}

// Send a GET request and parse the JSON response.
static json fetchJson(const string& endpoint, const string& query) {
    const string apiKey = getApiKey();

    CURL* curl = curl_easy_init();

    if (curl == nullptr) {
        throw runtime_error("Failed to initialize libcurl.");
    }

    string response;
    string url;

    try {
        const string encodedQuery = urlEncode(curl, query);
        const string encodedKey = urlEncode(curl, apiKey);

        url = "https://api.twelvedata.com/" + endpoint +
              "?symbol=" + encodedQuery +
              "&apikey=" + encodedKey;
    }
    catch (...) {
        curl_easy_cleanup(curl);
        throw;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 0L);

    const CURLcode result = curl_easy_perform(curl);

    long statusCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &statusCode);

    curl_easy_cleanup(curl);

    if (result != CURLE_OK) {
        throw runtime_error(
            string("HTTP request failed: ") +
            curl_easy_strerror(result)
        );
    }

    if (statusCode != 200) {
        throw runtime_error(
            "Twelve Data returned HTTP status " +
            to_string(statusCode)
        );
    }

    json data;

    try {
        data = json::parse(response);
    }
    catch (const json::exception&) {
        throw runtime_error("Invalid JSON received from Twelve Data.");
    }

    checkApiError(data);

    return data;
}

// Convert a numeric JSON string or number into a double.
// Reject malformed strings, NaN, and infinity.
static double parseFiniteNumber(
    const json& value,
    const string& fieldName
) {
    double number;

    try {
        if (value.is_string()) {
            const string textValue = value.get<string>();
            size_t parsedCharacters = 0;

            number = stod(textValue, &parsedCharacters);

            if (parsedCharacters != textValue.size()) {
                throw runtime_error(
                    "Invalid numeric value for " + fieldName + "."
                );
            }
        }
        else if (value.is_number()) {
            number = value.get<double>();
        }
        else {
            throw runtime_error(
                "Invalid data type for " + fieldName + "."
            );
        }
    }
    catch (const invalid_argument&) {
        throw runtime_error(
            "Could not parse numeric field: " + fieldName + "."
        );
    }
    catch (const out_of_range&) {
        throw runtime_error(
            "Numeric field is out of range: " + fieldName + "."
        );
    }

    if (!isfinite(number)) {
        throw runtime_error(
            "Non-finite numeric value for " + fieldName + "."
        );
    }

    return number;
}

// Constructor still loads .env, but API methods also initialize the key.
MarketDataService::MarketDataService() {
    loadEnvFile();
}

double MarketDataService::getExchangeRate(
    const string& fromCurrency,
    const string& toCurrency
) {
    if (fromCurrency.empty() || toCurrency.empty()) {
        throw runtime_error("Currency codes cannot be empty.");
    }

    if (fromCurrency == toCurrency) {
        return 1.0;
    }

    const string pair = fromCurrency + "/" + toCurrency;

    json data = fetchJson("exchange_rate", pair);

    if (!data.contains("rate")) {
        throw runtime_error(
            "Exchange-rate response does not contain a rate."
        );
    }

    const double rate =
        parseFiniteNumber(data["rate"], "exchange rate");

    if (rate <= 0.0) {
        throw runtime_error("Exchange rate must be positive.");
    }

    return rate;
}

Marketdata MarketDataService::getMarketData(
    const string& symbol
) {
    if (symbol.empty()) {
        throw runtime_error("Stock symbol cannot be empty.");
    }

    // /price returns the latest available price.
    json priceData = fetchJson("price", symbol);

    if (!priceData.contains("price")) {
        throw runtime_error(
            "Price response does not contain a price."
        );
    }

    const double price =
        parseFiniteNumber(priceData["price"], "price");

    if (price <= 0.0 ||
        price > numeric_limits<float>::max()) {
        throw runtime_error(
            "Price must be positive and within the supported range."
        );
    }

    // /quote provides metadata, including currency and volume.
    json quoteData = fetchJson("quote", symbol);

    if (!quoteData.contains("currency") ||
        !quoteData["currency"].is_string()) {
        throw runtime_error(
            "Quote response does not contain a valid currency."
        );
    }

    const string currency =
        quoteData["currency"].get<string>();

    if (currency.empty()) {
        throw runtime_error("Currency cannot be empty.");
    }

    long int volume = 0;

    // Volume may be unavailable for some instruments.
    if (quoteData.contains("volume") &&
        !quoteData["volume"].is_null() &&
        !(quoteData["volume"].is_string() &&
          quoteData["volume"].get<string>().empty())) {

        const double volumeValue =
            parseFiniteNumber(quoteData["volume"], "volume");

        if (volumeValue < 0.0 ||
            volumeValue > numeric_limits<long int>::max() ||
            floor(volumeValue) != volumeValue) {
            throw runtime_error(
                "Volume must be a nonnegative whole number."
            );
        }

        volume = static_cast<long int>(volumeValue);
    }

    return Marketdata(
        static_cast<float>(price),
        volume,
        currency
    );
}
