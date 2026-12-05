#include <exception>
#include <iostream>
#include <string>
#include <string_view>

#include <dsapi/balance.hpp>
#include <dsapi/chat.hpp>
#include <dsapi/fim.hpp>
#include <dsapi/messages.hpp>
#include <dsapi/model_list.hpp>
#include <dsapi/responses.hpp>

namespace example {
// Implemented by the platform launcher selected by CMake.
dsapi::Json call_script(const char* name, const dsapi::Json& request);
}

namespace {
using dsapi::Json;

dsapi::chat::Request make_chat_request(const std::string& prompt) {
    dsapi::chat::Request request;
    request.model() = "deepseek-flash";
    request.max_tokens().emplace(32);
    request.stream().emplace(false);
    request.thinking().emplace().value.emplace().type = "disabled";
    auto& message = request.messages().emplace_back();
    message.role = "user";
    message.content = prompt;
    return request;
}

void show_chat_request() {
    const Json body = make_chat_request("Say hello.").to_json();
    std::cout << "Chat request: " << body.dump() << '\n';

    const auto decoded = body.get<dsapi::chat::Request>();  // ADL from_json.
    std::cout << "Decoded role: " << decoded.messages().at(0).role << '\n';
}

#ifdef DSAPI_EXAMPLE_SCRIPTS_DIR
template<class Response, class Request>
Response send_request(const char* script, const Request& request) {
    const Json body = request.to_json();
    std::cout << "Request:\n" << body.dump(2) << std::endl;
    auto reply = Response::from_json(example::call_script(script, body));
    std::cout << "Response:\n" << reply.to_json().dump(2) << '\n';
    return reply;
}

std::string run_chat() {
    const auto request = make_chat_request("Say hello.");
    const auto reply = send_request<dsapi::chat::Response>("chat.py", request);
    return reply.choices().empty() ? "" :
        reply.choices().front().message.content.value.value_or("");
}

std::string run_responses() {
    dsapi::responses::Request request;
    request.model() = "deepseek-flash";
    request.input() = "Say hello.";
    request.max_output_tokens(32);
    request.reasoning().effort = "none";
    request.stream(false);
    const auto reply = send_request<dsapi::responses::Response>("responses.py", request);
    std::string text;
    for (const auto& item : reply.output()) {
        if (!item.content) continue;
        for (const auto& part : *item.content) {
            if (part.is_object() && part.value("type", "") == "output_text") {
                text += part.at("text").get<std::string>();
            }
        }
    }
    return text;
}

std::string run_messages() {
    dsapi::messages::Request request;
    request.model() = "deepseek-flash";
    request.max_tokens().emplace(32);
    request.stream().emplace(false);
    request.thinking().emplace().value.emplace().type = "disabled";
    auto& message = request.messages().emplace_back();
    message.role = "user";
    message.content = "Say hello.";
    const auto reply = send_request<dsapi::messages::Response>("messages.py", request);
    std::string text;
    for (const auto& block : reply.content()) {
        if (block.type == "text" && block.text) text += *block.text;
    }
    return text;
}

std::string run_fim() {
    dsapi::fim::Request request;
    request.model() = "deepseek-flash";
    request.prompt() = "def add(a, b):\n    ";
    request.suffix().emplace("\n");
    request.max_tokens().emplace(32);
    request.temperature().emplace(0.0);
    request.stream().emplace(false);
    const auto reply = send_request<dsapi::fim::Response>("fim.py", request);
    return reply.choices().empty() ? "" : reply.choices().front().text;
}

template<class Response>
Response query(const char* path, const char* script) {
    std::cout << "GET " << path << std::endl;
    auto reply = Response::from_json(example::call_script(script, Json::object()));
    std::cout << "Response:\n" << reply.to_json().dump(2) << '\n';
    return reply;
}

std::string run_model_list() {
    const auto reply = query<dsapi::ModelListResponse>(dsapi::MODEL_LIST_PATH, "model_list.py");
    std::string result = "Models:";
    for (const auto& model : reply.data()) result += " " + model.id;
    return reply.data().empty() ? "Models: (none)" : result;
}

std::string run_balance() {
    const auto reply = query<dsapi::BalanceResponse>(dsapi::BALANCE_PATH, "balance.py");
    std::string result = reply.is_available() ? "Account available" : "Account unavailable";
    for (const auto& info : reply.balance_infos()) {
        result += "\nTotal balance: " + info.total_balance + " " + info.currency;
    }
    return result;
}

struct ApiExample {
    std::string_view flag;
    const char* name;
    std::string (*run)();
};

constexpr ApiExample api_examples[] = {
    {"--chat", "Chat Completions", run_chat},
    {"--responses", "Responses", run_responses},
    {"--messages", "Messages", run_messages},
    {"--fim", "FIM", run_fim},
    {"--model-list", "Model list", run_model_list},
    {"--balance", "Balance", run_balance},
};

bool show_api(const ApiExample& example) {
    try {
        std::cout << "=== " << example.name << " ===\n";
        const auto text = example.run();
        std::cout << "Result: " << (text.empty() ? "(no text)" : text)
                  << std::endl;
        return true;
    } catch (const std::exception& error) {
        std::cerr << example.name << ": " << error.what() << '\n';
        return false;
    }
}
#endif
}  // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            show_chat_request();
            return 0;
        }
#ifdef DSAPI_EXAMPLE_SCRIPTS_DIR
        const std::string_view flag = argv[1];
        if (flag == "--all" && argc == 2) {
            bool ok = true;
            for (const auto& example : api_examples) {
                if (!show_api(example)) ok = false;
            }
            return ok ? 0 : 1;
        }
        if (argc == 2) {
            for (const auto& example : api_examples) {
                if (flag == example.flag) {
                    return show_api(example) ? 0 : 1;
                }
            }
        }
        std::cerr << "Usage: " << argv[0]
                  << " [--all | --chat | --responses | --messages | --fim | --model-list | --balance]\n";
#else
        std::cerr << "The HTTP examples require Windows or a POSIX system.\n";
#endif
        return 2;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
