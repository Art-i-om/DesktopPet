#include "OpenAIClient.h"

#include <stdexcept>
#include <utility>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include "../core/Config.h"
#include <memory>

OpenAIClient::OpenAIClient(std::string apiKey, std::string model)
    : apiKey(std::move(apiKey)), model(std::move(model))
{
    if (this->apiKey.empty()) {
        throw std::invalid_argument("API key is empty");
    }
}

std::string OpenAIClient::sendMessage(const std::string &message) {
    using CurlHandle = std::unique_ptr<
        CURL,
        decltype(&curl_easy_cleanup)
    >;

    using CurlHeaders = std::unique_ptr<
        curl_slist,
        decltype(&curl_slist_free_all)
    >;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    CurlHandle curl(
        curl_easy_init(),
        &curl_easy_cleanup);

    if (!curl.get()) {
        throw std::runtime_error("Failed to initialize CURL");
    }

    nlohmann::json request = {
        {"model", model},
        {"input", message},
        {"reasoning", {
                {"effort", Config::AI::REASONING_EFFORT}
        }},
        {"max_output_tokens", Config::AI::MAX_OUTPUT_TOKENS}
    };

    if (apiKey.empty()) {
        throw std::runtime_error("Failed to find OPENAI_API_KEY");
    }

    std::string body = request.dump();

    CurlHeaders headers(nullptr, &curl_slist_free_all);

    auto appendHeader = [](CurlHeaders& headers, const std::string& value) {
        auto* updated = curl_slist_append(
            headers.get(), value.c_str()
        );

        if (!updated) {
            throw std::runtime_error(
                "Failed to append HTTP header"
            );
        }

        headers.release();
        headers.reset(updated);
    };

    appendHeader(headers, "Authorization: Bearer " + apiKey);
    appendHeader(headers, "Content-Type: application/json");

    curl_easy_setopt(curl.get(), CURLOPT_URL,
        Config::AI::API_URL);

    curl_easy_setopt(curl.get(), CURLOPT_HTTPHEADER, headers.get());
    curl_easy_setopt(curl.get(), CURLOPT_POST, 1L);
    curl_easy_setopt(curl.get(), CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(curl.get(), CURLOPT_TIMEOUT, Config::AI::REQUEST_TIMEOUT);

    std::string response;

    curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &response);

    CURLcode result = curl_easy_perform(curl.get());

    if (result != CURLE_OK) {
        throw std::runtime_error(
            std::string("CURL error: ") +
            curl_easy_strerror(result)
        );
    }

    long statusCode = 0;
    curl_easy_getinfo(
        curl.get(),
        CURLINFO_RESPONSE_CODE,
        &statusCode
    );

    if (statusCode < 200 || statusCode >= 300) {
        throw std::runtime_error(
            "OpenAI API error: HTTP " +
            std::to_string(statusCode) +
            "\n" + response
        );
    }

    auto json = nlohmann::json::parse(response);

    std::string answer;

    for (const auto& item : json.at("output")) {
        if (item.value("type", "") != "message") {
            continue;
        }

        for (const auto& content : item.at("content")) {
            if (content.value("type", "") == "output_text") {
                answer += content.at("text").get<std::string>();
            }
        }
    }

    curl_global_cleanup();

    return answer;
}

size_t OpenAIClient::writeCallback(char *data, size_t size, size_t nmemb, void *userdata) {
    const size_t totalSize = size * nmemb;

    auto* response = static_cast<std::string*>(userdata);

    response->append(data, totalSize);
    return totalSize;
}
