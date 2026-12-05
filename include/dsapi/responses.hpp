#ifndef DSAPI_RESPONSES_HPP__
#define DSAPI_RESPONSES_HPP__

#include <vector>

#include "completion.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod RESPONSES_METHOD = HttpMethod::post;
inline constexpr char RESPONSES_PATH[] = "/responses";
}  // namespace dsapi

namespace dsapi::responses {
using Input = Json;       // A string or an array of input items.
using ToolChoice = Json;  // A mode string or a named tool object.
using SafetyCheck = dsapi::SafetyCheck;
using Title = dsapi::Title;

namespace detail {
class Request;
}

struct Reason : dsapi::JsonModel<Reason> {
    Opt<std::string> effort;

    friend void from_json(const Json& src, Reason& dst);
    friend void to_json(Json& dst, const Reason& src);
};

struct Format : dsapi::JsonModel<Format> {
    std::string type;
    Opt<std::string> name;
    Opt<Json> schema;

    friend void from_json(const Json& src, Format& dst);
    friend void to_json(Json& dst, const Format& src);
};

struct Text : dsapi::JsonModel<Text> {
    Opt<Format> format;

    friend void from_json(const Json& src, Text& dst);
    friend void to_json(Json& dst, const Text& src);
};

struct Tool : dsapi::JsonModel<Tool> {
    std::string type;
    Opt<std::string> name;
    Opt<std::string> description;
    Opt<Json> parameters;
    Opt<std::string> execution;

    friend void from_json(const Json& src, Tool& dst);
    friend void to_json(Json& dst, const Tool& src);
};

struct InputItem : dsapi::JsonModel<InputItem> {
    Opt<std::string> type;
    Opt<std::string> role;
    Opt<Json> content;
    Opt<std::string> call_id;
    Opt<std::string> name;
    Opt<Json> arguments;
    Opt<Json> output;
    Opt<std::string> execution;
    Opt<std::vector<Tool>> tools;

    friend void from_json(const Json& src, InputItem& dst);
    friend void to_json(Json& dst, const InputItem& src);
};

struct Request : private dsapi::detail::Pimpl<detail::Request> {
    Request();
    explicit Request(const Json& src);
    ~Request();
    Request(Request&&) noexcept;
    Request& operator=(Request&&) noexcept;

    Json& extra();
    const Json& extra() const;

    // Mutable getters make the field present. Const getters leave it unchanged.
    std::string& model();
    const std::string& model() const;
    Input& input();
    const Input& input() const;
    std::string& instructions();
    const std::string& instructions() const;
    Reason& reasoning();
    const Reason& reasoning() const;
    Text& text();
    const Text& text() const;
    std::vector<Tool>& tools();
    const std::vector<Tool>& tools() const;
    ToolChoice& tool_choice();
    const ToolChoice& tool_choice() const;
    std::string& user();
    const std::string& user() const;
    SafetyCheck& safety_check();
    const SafetyCheck& safety_check() const;
    const SafetyCheck& safety_chekc() const { return safety_check(); }
    Title& title();
    const Title& title() const;

    // Absent/null numeric fields return missing_value<T>(); stream defaults to
    // false.
    void max_output_tokens(int64_t value);
    int64_t max_output_tokens() const;
    void stream(bool value);
    bool stream() const;
    void temperature(double value);
    double temperature() const;
    void top_p(double value);
    double top_p() const;
    void top_logprobs(int64_t value);
    int64_t top_logprobs() const;

    Json to_json() const;
    static Request from_json(const Json& src);
    friend void from_json(const Json& src, Request& dst);
    friend void to_json(Json& dst, const Request& src);
};

struct OutputItem : dsapi::JsonModel<OutputItem> {
    Opt<std::string> type;
    Opt<std::string> id;
    Opt<std::string> status;
    Opt<std::string> role;
    Opt<std::vector<Json>> content;
    Opt<std::string> call_id;
    Opt<std::string> name;
    Opt<Json> arguments;
    Opt<std::string> execution;
    Opt<std::string> kind;
    Opt<Json> action;
    Opt<Json> page;
    Opt<std::string> signature;
    Opt<Json> error;

    friend void from_json(const Json& src, OutputItem& dst);
    friend void to_json(Json& dst, const OutputItem& src);
};

struct IncompleteDetails : dsapi::JsonModel<IncompleteDetails> {
    Opt<std::string> reason;

    friend void from_json(const Json& src, IncompleteDetails& dst);
    friend void to_json(Json& dst, const IncompleteDetails& src);
};

struct Usage : dsapi::JsonModel<Usage> {
    int64_t input_tokens = {};
    int64_t output_tokens = {};
    int64_t total_tokens = {};
    Opt<Nullable<PromptTokensDetails>> input_tokens_details;
    Opt<Nullable<CompletionTokensDetails>> output_tokens_details;
    Opt<Nullable<ServerToolUse>> server_tool_use;

    friend void from_json(const Json& src, Usage& dst);
    friend void to_json(Json& dst, const Usage& src);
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
    const int64_t& created_at() const;
    const std::string& status() const;
    const std::string& model() const;
    const std::vector<OutputItem>& output() const;
    const Opt<Nullable<ErrorInfo>>& error() const;
    const Opt<Nullable<IncompleteDetails>>& incomplete_details() const;
    const Opt<std::string>& title() const;
    const Opt<Nullable<Usage>>& usage() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

namespace detail {
class StreamEvent;
}

struct StreamEvent : private dsapi::detail::Pimpl<detail::StreamEvent> {
    StreamEvent();
    explicit StreamEvent(const Json& src);
    ~StreamEvent();
    StreamEvent(StreamEvent&&) noexcept;
    StreamEvent& operator=(StreamEvent&&) noexcept;

    const std::string& type() const;
    const int64_t& sequence_number() const;
    const Opt<Response>& response() const;
    const Opt<OutputItem>& item() const;
    const Opt<std::string>& item_id() const;
    const Opt<int64_t>& output_index() const;
    const Opt<int64_t>& content_index() const;
    const Opt<int64_t>& summary_index() const;
    const Opt<Json>& part() const;
    const Opt<Json>& delta() const;
    const Opt<std::string>& text() const;
    const Opt<std::string>& arguments() const;
    const Opt<std::vector<Json>>& logprobs() const;
    const Json& extra() const;

    bool is_terminal() const;
    Json to_json() const;
    static StreamEvent from_json(const Json& src);

    friend void from_json(const Json& src, StreamEvent& dst);
    friend void to_json(Json& dst, const StreamEvent& src);
};

}  // namespace dsapi::responses

#endif  // DSAPI_RESPONSES_HPP__
