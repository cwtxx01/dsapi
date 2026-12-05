#ifndef DSAPI_MESSAGES_HPP__
#define DSAPI_MESSAGES_HPP__

#include <vector>

#include "completion.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod MESSAGES_METHOD = HttpMethod::post;
inline constexpr char MESSAGES_PATH[] = "/anthropic/v1/messages";
}  // namespace dsapi

namespace dsapi::messages {
inline constexpr char VERSION_HEADER[] = "anthropic-version";
inline constexpr char BETA_HEADER[] = "anthropic-beta";
inline constexpr char FILES_BETA[] = "files-api-2025-04-14";

struct Message : dsapi::JsonModel<Message> {
    std::string role;
    Json content;

    friend void from_json(const Json& src, Message& dst);
    friend void to_json(Json& dst, const Message& src);
};

struct Thinking : dsapi::JsonModel<Thinking> {
    std::string type;
    Opt<Nullable<int64_t>> budget_tokens;

    friend void from_json(const Json& src, Thinking& dst);
    friend void to_json(Json& dst, const Thinking& src);
};

struct OutputConfig : dsapi::JsonModel<OutputConfig> {
    Opt<Nullable<std::string>> effort;

    friend void from_json(const Json& src, OutputConfig& dst);
    friend void to_json(Json& dst, const OutputConfig& src);
};

struct Metadata : dsapi::JsonModel<Metadata> {
    Opt<Nullable<std::string>> user_id;

    friend void from_json(const Json& src, Metadata& dst);
    friend void to_json(Json& dst, const Metadata& src);
};

struct ToolChoice : dsapi::JsonModel<ToolChoice> {
    std::string type;
    Opt<std::string> name;
    Opt<Nullable<bool>> disable_parallel_tool_use;

    friend void from_json(const Json& src, ToolChoice& dst);
    friend void to_json(Json& dst, const ToolChoice& src);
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
    Opt<Json>& system();
    const Opt<Json>& system() const;
    Opt<Nullable<int64_t>>& max_tokens();
    const Opt<Nullable<int64_t>>& max_tokens() const;
    Opt<Nullable<bool>>& stream();
    const Opt<Nullable<bool>>& stream() const;
    Opt<Nullable<Thinking>>& thinking();
    const Opt<Nullable<Thinking>>& thinking() const;
    Opt<Nullable<OutputConfig>>& output_config();
    const Opt<Nullable<OutputConfig>>& output_config() const;
    Opt<Nullable<std::vector<Json>>>& tools();
    const Opt<Nullable<std::vector<Json>>>& tools() const;
    Opt<Nullable<ToolChoice>>& tool_choice();
    const Opt<Nullable<ToolChoice>>& tool_choice() const;
    Opt<Nullable<std::vector<std::string>>>& stop_sequences();
    const Opt<Nullable<std::vector<std::string>>>& stop_sequences() const;
    Opt<Nullable<double>>& temperature();
    const Opt<Nullable<double>>& temperature() const;
    Opt<Nullable<double>>& top_p();
    const Opt<Nullable<double>>& top_p() const;
    Opt<Nullable<Metadata>>& metadata();
    const Opt<Nullable<Metadata>>& metadata() const;
    Opt<Nullable<SafetyCheck>>& safety_check();
    const Opt<Nullable<SafetyCheck>>& safety_check() const;
    Opt<Nullable<Title>>& title();
    const Opt<Nullable<Title>>& title() const;
    Json& extra();
    const Json& extra() const;

    Json to_json() const;
    static Request from_json(const Json& src);

    friend void from_json(const Json& src, Request& dst);
    friend void to_json(Json& dst, const Request& src);
};

struct StopDetails : dsapi::JsonModel<StopDetails> {
    std::string type;
    Opt<Nullable<std::string>> category;
    Opt<Nullable<std::string>> explanation;

    friend void from_json(const Json& src, StopDetails& dst);
    friend void to_json(Json& dst, const StopDetails& src);
};

struct OutputTokensDetails : dsapi::JsonModel<OutputTokensDetails> {
    Opt<int64_t> thinking_tokens;
    Opt<int64_t> safety_tokens;

    friend void from_json(const Json& src, OutputTokensDetails& dst);
    friend void to_json(Json& dst, const OutputTokensDetails& src);
};

struct Usage : dsapi::JsonModel<Usage> {
    Opt<int64_t> input_tokens;
    int64_t output_tokens = {};
    Opt<int64_t> cache_creation_input_tokens;
    Opt<int64_t> cache_read_input_tokens;
    Opt<std::string> service_tier;
    Opt<Nullable<OutputTokensDetails>> output_tokens_details;
    Opt<Nullable<ServerToolUse>> server_tool_use;

    friend void from_json(const Json& src, Usage& dst);
    friend void to_json(Json& dst, const Usage& src);
};

struct ContentBlock : dsapi::JsonModel<ContentBlock> {
    std::string type;
    Opt<std::string> text;
    Opt<std::string> thinking;
    Opt<Nullable<std::string>> signature;
    Opt<std::string> id;
    Opt<std::string> name;
    Opt<Json> input;
    Opt<std::string> tool_use_id;
    Opt<Json> content;
    Opt<Nullable<std::vector<Json>>> citations;
    Opt<std::string> kind;
    Opt<Json> caller;

    friend void from_json(const Json& src, ContentBlock& dst);
    friend void to_json(Json& dst, const ContentBlock& src);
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
    const std::string& type() const;
    const std::string& role() const;
    const std::string& model() const;
    const std::vector<ContentBlock>& content() const;
    const Nullable<std::string>& stop_reason() const;
    const Nullable<std::string>& stop_sequence() const;
    const Opt<Nullable<StopDetails>>& stop_details() const;
    const Opt<std::string>& title() const;
    const Usage& usage() const;
    const Json& extra() const;

    Json to_json() const;
    static Response from_json(const Json& src);

    friend void from_json(const Json& src, Response& dst);
    friend void to_json(Json& dst, const Response& src);
};

struct Delta : dsapi::JsonModel<Delta> {
    Opt<std::string> type;
    Opt<std::string> text;
    Opt<std::string> thinking;
    Opt<std::string> signature;
    Opt<std::string> partial_json;
    Opt<Json> citation;
    Opt<Nullable<std::string>> stop_reason;
    Opt<Nullable<std::string>> stop_sequence;
    Opt<Nullable<StopDetails>> stop_details;
    Opt<std::string> title;

    friend void from_json(const Json& src, Delta& dst);
    friend void to_json(Json& dst, const Delta& src);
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
    const Opt<int64_t>& index() const;
    const Opt<Response>& message() const;
    const Opt<ContentBlock>& content_block() const;
    const Opt<Delta>& delta() const;
    const Opt<Usage>& usage() const;
    const Opt<ErrorInfo>& error() const;
    const Json& extra() const;

    bool is_terminal() const;
    Json to_json() const;
    static StreamEvent from_json(const Json& src);

    friend void from_json(const Json& src, StreamEvent& dst);
    friend void to_json(Json& dst, const StreamEvent& src);
};

namespace detail {
class ErrorResponse;
}

struct ErrorResponse : private dsapi::detail::Pimpl<detail::ErrorResponse> {
    ErrorResponse();
    explicit ErrorResponse(const Json& src);
    ~ErrorResponse();
    ErrorResponse(ErrorResponse&&) noexcept;
    ErrorResponse& operator=(ErrorResponse&&) noexcept;

    const std::string& type() const;
    const ErrorInfo& error() const;
    const Json& extra() const;

    Json to_json() const;
    static ErrorResponse from_json(const Json& src);

    friend void from_json(const Json& src, ErrorResponse& dst);
    friend void to_json(Json& dst, const ErrorResponse& src);
};

}  // namespace dsapi::messages

#endif  // DSAPI_MESSAGES_HPP__
