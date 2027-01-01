#include "core/Application.h"
#include <curl/curl.h>
#include <nlohmann/json.hpp>

#include "ai/OpenAIClient.h"

int main() {
    const std::string apiKey = std::getenv("OPENAI_API_KEY");

    if (apiKey.empty()) {
        throw std::runtime_error("Failed to get apiKey");
    }

    auto client = OpenAIClient(apiKey, Config::AI::MODEL);

    std::string result = client.sendMessage("Hello, world!");

    std::cout << result << std::endl;

    // int windowWidth = 1200;
    // int windowHeight = 1000;
    //
    // Application app(windowWidth, windowHeight);
    // app.run();
}
