#pragma once

#include <string>

class OpenAIClient {
public:
    explicit OpenAIClient(std::string apiKey, std::string model);

    std::string sendMessage(const std::string& message);
    void showMessage();

private:
    std::string apiKey;
    std::string model;

    static size_t writeCallback(
        char* data,
        size_t size,
        size_t nmemb,
        void* userdata
    );
};
