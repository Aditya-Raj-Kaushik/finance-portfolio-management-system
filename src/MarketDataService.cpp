
#include "MarketDataService.h"

#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include <cstdlib>
#include <stdexcept>
#include <string>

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

MarketDataService::MarketDataService() {
}

Marketdata MarketDataService::getMarketData(
    const string& symbol
) {
    const char* apiKey = getenv("TWELVE_DATA_API_KEY");

    if (apiKey == nullptr || string(apiKey).empty()) {
        throw runtime_error(
            "TWELVE_DATA_API_KEY environment variable is not set."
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
    } catch (const json::exception&) {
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

    } catch (const json::exception&) {
        throw runtime_error("Invalid market data fields.");
    } catch (const invalid_argument&) {
        throw runtime_error("Could not convert market data values.");
    } catch (const out_of_range&) {
        throw runtime_error("Market data value is out of range.");
    }
}
