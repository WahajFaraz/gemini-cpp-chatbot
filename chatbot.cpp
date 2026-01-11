#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using nlohmann::json;

using json = nlohmann::json;

constexpr const char* kDefaultApiKey = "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";
constexpr const char* kDefaultModel = "google/gemini-2.0-flash-001";

std::string GetEnvVar(const char* name) {
#ifdef _WIN32
    char* buffer = nullptr;
    size_t size = 0;
    if (_dupenv_s(&buffer, &size, name) == 0 && buffer) {
        std::string value(buffer);
        free(buffer);
        return value;
    }
    return "";
#else
    const char* value = std::getenv(name);
    return value ? value : "";
#endif
}

struct ChatResponse {
    bool ok;
    std::string message;
};

// CURL response callback
size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// Send message to OpenRouter API
ChatResponse sendMessageToOpenRouter(const std::string& apiKey, const std::string& modelId, const std::vector<json>& messages) {
    CURL* curl = curl_easy_init();
    if (!curl) return {false, "Error: CURL init failed"};

    std::string response;

    const std::string url = "https://openrouter.ai/api/v1/chat/completions";

    json body;
    body["model"] = modelId;
    body["messages"] = messages;
    body["temperature"] = 0.7;

    std::string bodyStr = body.dump();

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    std::string authHeader = "Authorization: Bearer " + apiKey;
    headers = curl_slist_append(headers, authHeader.c_str());
    headers = curl_slist_append(headers, "HTTP-Referer: http://localhost");
    headers = curl_slist_append(headers, "X-Title: C++ CLI Chatbot");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);

    long httpCode;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        return {false, "CURL Error: " + std::string(curl_easy_strerror(res))};
    }

    if (httpCode != 200) {
        return {false, "HTTP Error: " + std::to_string(httpCode) + "\n" + response};
    }

    try {
        auto jsonResp = json::parse(response);
        if (jsonResp.contains("choices") && !jsonResp["choices"].empty()) {
            const auto& choice = jsonResp["choices"][0];
            if (choice.contains("message") && choice["message"].contains("content")) {
                const auto& content = choice["message"]["content"];
                if (content.is_string()) {
                    return {true, content.get<std::string>()};
                } else if (content.is_array() && !content.empty()) {
                    std::string combined;
                    for (const auto& part : content) {
                        if (part.is_string()) combined += part.get<std::string>();
                        else if (part.contains("text")) combined += part["text"].get<std::string>();
                    }
                    if (!combined.empty()) return {true, combined};
                }
            }
        }
        return {false, "Error: Unexpected response format\n" + response};
    } catch (...) {
        return {false, "Error parsing response:\n" + response};
    }
}

int main() {
    auto resolveApiKey = []() -> std::string {
        std::string envKey = GetEnvVar("OPENROUTER_API_KEY");
        if (!envKey.empty()) return envKey;
        return kDefaultApiKey;
    };

    std::string apiKey = resolveApiKey();
    std::string modelId = GetEnvVar("OPENROUTER_MODEL");
    if (modelId.empty()) {
        modelId = kDefaultModel;
    }

    std::cout << "=== C++ AI Chatbot (OpenRouter) ===\n";

    if (apiKey.empty()) {
        std::cerr << "API key required!\n";
        return 1;
    }

    std::cout << "Using model: " << modelId << "\n";
    std::cout << "Chatbot ready. Type 'exit' to quit.\n\n";

    std::vector<json> messages;

    while (true) {
        std::string input;
        std::cout << "You: ";
        std::getline(std::cin, input);

        if (input == "exit") break;
        if (input.empty()) continue;

        messages.push_back({{"role", "user"}, {"content", input}});

        std::cout << "Bot: ";
        ChatResponse reply = sendMessageToOpenRouter(apiKey, modelId, messages);
        std::cout << reply.message << "\n\n";

        if (reply.ok) {
            messages.push_back({{"role", "assistant"}, {"content", reply.message}});
        } else {
            // Remove last user message to avoid replaying failed attempts with partial context.
            messages.pop_back();
        }
    }

    return 0;
}
