
#include "MarketDataService.h"

#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>
#include <cmath>

using namespace std;
using json = nlohmann::json;

// Stores the HTTP response received from the API.
static size_t writeCallback(
    char* data,
    size_t size,
    size_t count,
    string* response
) {
    response->append(data, size * count);
    return size * count;
}

// Loads TWELVE_DATA_API_KEY from .env if it is not already set.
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
        // Ignore empty lines and comments.
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // Find the API key entry.
        if (line.rfind(prefix, 0) != 0) {
            continue;
        }

        string value = line.substr(prefix.length());

        // Trim surrounding whitespace.
        const size_t first = value.find_first_not_of(" \t\r\n");

        if (first == string::npos) {
            continue;
        }

        const size_t last = value.find_last_not_of(" \t\r\n");
        value = value.substr(first, last - first + 1);

        // Allow optional single or double quotes.
        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }

        if (value.empty()) {
            continue;
        }

#ifdef _WIN32
        _putenv_s("TWELVE_DATA_API_KEY", value.c_str());
#else
        setenv("TWELVE_DATA_API_KEY", value.c_str(), 0);
#endif

        return;
    }
}



double MarketDataService::getExchangeRate(
    const string& fromCurrency,
    const string& toCurrency
) {
    if (fromCurrency == toCurrency) {
        return 1.0;
    }

    const char* apiKey = getenv("TWELVE_DATA_API_KEY");

    if (apiKey == nullptr || string(apiKey).empty()) {
        throw runtime_error(
            "TWELVE_DATA_API_KEY is not set."
        );
    }

    CURL* curl = curl_easy_init();

    if (curl == nullptr) {
        throw runtime_error(
            "Failed to initialize libcurl for exchange rate."
        );
    }

    string response;

    string url =
        "https://api.twelvedata.com/exchange_rate?symbol=" +
        fromCurrency + "/" + toCurrency +
        "&apikey=" + apiKey;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

    CURLcode result = curl_easy_perform(curl);

    long statusCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &statusCode);

    curl_easy_cleanup(curl);

    if (result != CURLE_OK) {
        throw runtime_error(
            string("Exchange-rate request failed: ") +
            curl_easy_strerror(result)
        );
    }

    if (statusCode != 200) {
        throw runtime_error(
            "Exchange-rate API returned HTTP status " +
            to_string(statusCode)
        );
    }

    json data;

    try {
        data = json::parse(response);
    }
    catch (const json::exception&) {
        throw runtime_error(
            "Invalid JSON received from exchange-rate API."
        );
    }

    if (data.contains("status") &&
        data["status"] == "error") {
        string message = "Unknown exchange-rate API error.";

        if (data.contains("message") &&
            data["message"].is_string()) {
            message = data["message"].get<string>();
        }

        throw runtime_error(
            "Twelve Data exchange-rate error: " + message
        );
    }

    if (!data.contains("rate")) {
        throw runtime_error(
            "Exchange-rate response does not contain a rate."
        );
    }

    try {
        double rate;

        if (data["rate"].is_string()) {
            rate = stod(data["rate"].get<string>());
        }
        else if (data["rate"].is_number()) {
            rate = data["rate"].get<double>();
        }
        else {
            throw runtime_error(
                "Exchange rate has an invalid data type."
            );
        }

        if (!std::isfinite(rate) || rate <= 0.0) {
            throw runtime_error(
                "Invalid exchange rate received."
            );
        }

        return rate;
    }
    catch (const json::exception&) {
        throw runtime_error(
            "Invalid exchange-rate data."
        );
    }
    catch (const invalid_argument&) {
        throw runtime_error(
            "Could not convert exchange rate."
        );
    }
    catch (const out_of_range&) {
        throw runtime_error(
            "Exchange rate is out of range."
        );
    }
}


MarketDataService::MarketDataService() {
    loadEnvFile();
}

Marketdata MarketDataService::getMarketData(
    const string& symbol
) {
    const char* apiKey = getenv("TWELVE_DATA_API_KEY");

    if (apiKey == nullptr || string(apiKey).empty()) {
        throw runtime_error(
            "TWELVE_DATA_API_KEY is not set. "
            "Check your .env file in the project root."
        );
    }

    CURL* curl = curl_easy_init();

    if (curl == nullptr) {
        throw runtime_error("Failed to initialize libcurl.");
    }

    string response;

    string url =
        "https://api.twelvedata.com/quote?symbol=" +
        symbol +
        "&apikey=" +
        apiKey;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

    CURLcode result = curl_easy_perform(curl);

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
            "API returned HTTP status " + to_string(statusCode)
        );
    }

    json data;

    try {
        data = json::parse(response);
    }
    catch (const json::exception&) {
        throw runtime_error("Invalid JSON received from the API.");
    }

    if (data.contains("status") &&
        data["status"] == "error") {

        string message = "Unknown API error.";

        if (data.contains("message") &&
            data["message"].is_string()) {
            message = data["message"].get<string>();
        }

        throw runtime_error("Twelve Data error: " + message);
    }

    if (!data.contains("close") ||
        !data["close"].is_string()) {
        throw runtime_error(
            "API response does not contain a valid closing price."
        );
    }

    if (!data.contains("currency") ||
        !data["currency"].is_string()) {
        throw runtime_error(
            "API response does not contain a valid currency."
        );
    }

    try {
        float price = stof(data["close"].get<string>());

        long int volume = 0;

        if (data.contains("volume") &&
            data["volume"].is_string()) {
            volume = stol(data["volume"].get<string>());
        }

        string currency = data["currency"].get<string>();

        if (price <= 0) {
            throw runtime_error("Invalid price received.");
        }

        return Marketdata(price, volume, currency);
    }
    catch (const json::exception&) {
        throw runtime_error("Invalid market data fields.");
    }
    catch (const invalid_argument&) {
        throw runtime_error("Could not convert market data values.");
    }
    catch (const out_of_range&) {
        throw runtime_error("Market data value is out of range.");
    }
}
