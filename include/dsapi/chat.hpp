#ifndef DSAPI_CHAT_HPP__
#define DSAPI_CHAT_HPP__

#include <vector>

#include "completion.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod CHAT_METHOD = HttpMethod::post;
inline constexpr char CHAT_PATH[] = "/chat/completions";
}  // namespace dsapi

namespace dsapi::chat {
struct Thinking : dsapi::JsonModel<Thinking> {
    std::string type;

    friend void from_json(const Json& src, Thinking& dst);
    friend void to_json(Json& dst, const Thinking& src);
};

struct ResponseFormat : dsapi::JsonModel<ResponseFormat> {
    std::string type;

    friend void from_json(const Json& src, ResponseFormat& dst);
    friend void to_json(Json& dst, const ResponseFormat& src);
};

struct FunctionCall : dsapi::JsonModel<FunctionCall> {
    std::string name;
    std::string arguments;

    friend void from_json(const Json& src, FunctionCall& dst);
    friend void to_json(Json& dst, const FunctionCall& src);
};

struct ToolCall : dsapi::JsonModel<ToolCall> {
    std::string id;
    std::string type;
    FunctionCall function;

    friend void from_json(const Json& src, ToolCall& dst);
    friend void to_json(Json& dst, const ToolCall& src);
};

struct FunctionDelta : dsapi::JsonModel<FunctionDelta> {
    Opt<std::string> name;
    Opt<std::string> arguments;

    friend void from_json(const Json& src, FunctionDelta& dst);
    friend void to_json(Json& dst, const FunctionDelta& src);
};

struct ToolCallDelta : dsapi::JsonModel<ToolCallDelta> {
    int64_t index = {};
    Opt<std::string> id;
    Opt<std::string> type;
    Opt<FunctionDelta> function;

    friend void from_json(const Json& src, ToolCallDelta& dst);
    friend void to_json(Json& dst, const ToolCallDelta& src);
};

struct Message : dsapi::JsonModel<Message> {
    std::string role;
    Opt<Json> content;
    Opt<std::string> name;
    Opt<bool> prefix;
    Opt<Nullable<std::string>> reasoning_content;
    Opt<std::string> tool_call_id;
    Opt<std::vector<ToolCall>> tool_calls;
    Opt<std::vector<Json>> server_tool_calls;

    friend void from_json(const Json& src, Message& dst);
    friend void to_json(Json& dst, const Message& src);
};

namespace detail {
class Request;
}

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    explicit Request(const Json& src);
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    std::string& model();
    const std::string& model() const;
    std::vector<Message>& messages();
    const std::vector<Message>& messages() const;
    Opt<Nullable<Thinking>>& thinking();
    const Opt<Nullable<Thinking>>& thinking() const;
    Opt<std::string>& reasoning_effort();
    const Opt<std::string>& reasoning_effort() const;
    Opt<Nullable<int64_t>>& max_tokens();
    const Opt<Nullable<int64_t>>& max_tokens() const;
    Opt<Nullable<ResponseFormat>>& response_format();
    const Opt<Nullable<ResponseFormat>>& response_format() const;
    Opt<Json>& stop();
    const Opt<Json>& stop() const;
    Opt<Nullable<bool>>& stream();
    const Opt<Nullable<bool>>& stream() const;
    Opt<Nullable<StreamOptions>>& stream_options();
    const Opt<Nullable<StreamOptions>>& stream_options() const;
    Opt<Nullable<double>>& temperature();
    const Opt<Nullable<double>>& temperature() const;
    Opt<Nullable<double>>& top_p();
    const Opt<Nullable<double>>& top_p() const;
    Opt<Nullable<std::vector<Json>>>& tools();
    const Opt<Nullable<std::vector<Json>>>& tools() const;
    Opt<Json>& tool_choice();
    const Opt<Json>& tool_choice() const;
    Opt<Nullable<SafetyCheck>>& safety_check();
    const Opt<Nullable<SafetyCheck>>& safety_check() const;
    Opt<Nullable<Title>>& title();
    const Opt<Nullable<Title>>& title() const;
    Opt<Nullable<bool>>& logprobs();
    const Opt<Nullable<bool>>& logprobs() const;
    Opt<Nullable<int64_t>>& top_logprobs();
    const Opt<Nullable<int64_t>>& top_logprobs() const;
    Opt<Nullable<std::string>>& user_id();
    const Opt<Nullable<std::string>>& user_id() const;
    Opt<Json>& frequency_penalty();
    const Opt<Json>& frequency_penalty() const;
    Opt<Json>& presence_penalty();
    const Opt<Json>& presence_penalty() const;
    Json& extra();
    const Json& extra() const;

    Json to_json() const;
    static Request from_json(const Json& src);

    friend void from_json(const Json& src, Request& dst);
    friend void to_json(Json& dst, const Request& src);
};

struct OutputMessage : dsapi::JsonModel<OutputMessage> {
    std::string role;
    Nullable<std::string> content;
    Opt<Nullable<std::string>> reasoning_content;
    Opt<Nullable<std::vector<ToolCall>>> tool_calls;
    Opt<std::vector<Json>> annotations;
    Opt<std::vector<Json>> server_tool_calls;
    Opt<std::string> title;
    Opt<Nullable<std::string>> refusal;

    friend void from_json(const Json& src, OutputMessage& dst);
    friend void to_json(Json& dst, const OutputMessage& src);
};

struct Delta : dsapi::JsonModel<Delta> {
    Opt<std::string> role;
    Opt<Nullable<std::string>> content;
    Opt<Nullable<std::string>> reasoning_content;
    Opt<std::vector<ToolCallDelta>> tool_calls;
    Opt<std::vector<Json>> annotations;
    Opt<std::vector<Json>> server_tool_calls;
    Opt<std::string> title;
    Opt<Nullable<std::string>> refusal;

    friend void from_json(const Json& src, Delta& dst);
    friend void to_json(Json& dst, const Delta& src);
};

struct TopLogprob : dsapi::JsonModel<TopLogprob> {
    std::string token;
    double logprob = {};
    Nullable<std::vector<int64_t>> bytes;

    friend void from_json(const Json& src, TopLogprob& dst);
    friend void to_json(Json& dst, const TopLogprob& src);
};

struct TokenLogprob : dsapi::JsonModel<TokenLogprob> {
    std::string token;
    double logprob = {};
    Nullable<std::vector<int64_t>> bytes;
    std::vector<TopLogprob> top_logprobs;

    friend void from_json(const Json& src, TokenLogprob& dst);
    friend void to_json(Json& dst, const TokenLogprob& src);
};

struct Logprobs : dsapi::JsonModel<Logprobs> {
    Nullable<std::vector<TokenLogprob>> content;
    Opt<Nullable<std::vector<TokenLogprob>>> reasoning_content;

    friend void from_json(const Json& src, Logprobs& dst);
    friend void to_json(Json& dst, const Logprobs& src);
};

struct Choice : dsapi::JsonModel<Choice> {
    int64_t index = {};
    OutputMessage message;
    std::string finish_reason;
    Opt<Nullable<Logprobs>> logprobs;

    friend void from_json(const Json& src, Choice& dst);
    friend void to_json(Json& dst, const Choice& src);
};

struct StreamChoice : dsapi::JsonModel<StreamChoice> {
    int64_t index = {};
    Delta delta;
    Nullable<std::string> finish_reason;
    Opt<Nullable<Logprobs>> logprobs;
    Opt<Json> server_tool_event;

    friend void from_json(const Json& src, StreamChoice& dst);
    friend void to_json(Json& dst, const StreamChoice& src);
};

namespace detail {
class Response;
}

struct Response : private dsapi::detail::Pimpl<detail::Response> {
    Response();
    explicit Response(const Json& src);
    ~Response();
    Response(Response&&) noexcept;
    Response& operator=(Response&&) noexcept;

    const std::string& id() const;
    const std::string& object() const;
    const int64_t& created() const;
    const std::string& model() const;
    const Opt<Nullable<std::string>>& system_fingerprint() const;
    const std::vector<Choice>& choices() const;
    const Opt<Nullable<CompletionUsage>>& usage() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

namespace detail {
class StreamResponse;
}

struct StreamResponse : private dsapi::detail::Pimpl<detail::StreamResponse> {
    StreamResponse();
    explicit StreamResponse(const Json& src);
    ~StreamResponse();
    StreamResponse(StreamResponse&&) noexcept;
    StreamResponse& operator=(StreamResponse&&) noexcept;

    const std::string& id() const;
    const std::string& object() const;
    const int64_t& created() const;
    const std::string& model() const;
    const Opt<Nullable<std::string>>& system_fingerprint() const;
    const std::vector<StreamChoice>& choices() const;
    const Opt<Nullable<CompletionUsage>>& usage() const;
    const Json& extra() const;

    Json to_json() const;
    static StreamResponse from_json(const Json& src);

    friend void from_json(const Json& src, StreamResponse& dst);
    friend void to_json(Json& dst, const StreamResponse& src);
};

}  // namespace dsapi::chat

#endif  // DSAPI_CHAT_HPP__
