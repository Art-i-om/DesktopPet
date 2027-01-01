#include "OpenAIClient.h"

#include <stdexcept>
#include <utility>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include "../core/Config.h"
#include <iostream>


OpenAIClient::OpenAIClient(std::string apiKey, std::string model)
    : apiKey(std::move(apiKey)), model(std::move(model))
{
}

std::string OpenAIClient::sendMessage(const std::string &message) {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    CURL* curl = curl_easy_init();

    if (!curl) {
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

    curl_slist* headers = nullptr;

    headers = curl_slist_append(
        headers, ("Authorization: Bearer " + apiKey).c_str()
    );

    headers = curl_slist_append(
        headers, "Content-Type: application/json"
    );

    curl_easy_setopt(curl, CURLOPT_URL,
        Config::AI::API_URL);

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

    std::string response;

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode result = curl_easy_perform(curl);

    if (result != CURLE_OK) {
        std::cerr << curl_easy_strerror(result) << '\n';
        return "";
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

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
}

size_t OpenAIClient::writeCallback(char *data, size_t size, size_t nmemb, void *userdata) {
    const size_t totalSize = size * nmemb;

    auto* response = static_cast<std::string*>(userdata);

    response->append(data, totalSize);
    return totalSize;
}
