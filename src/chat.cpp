#include "dsapi/chat.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi::chat {
DSAPI_JSON(Thinking, DSAPI_FIELD(type))
DSAPI_JSON(ResponseFormat, DSAPI_FIELD(type))
DSAPI_JSON(FunctionCall, DSAPI_FIELD(name), DSAPI_FIELD(arguments))
DSAPI_JSON(ToolCall, DSAPI_FIELD(id), DSAPI_FIELD(type), DSAPI_FIELD(function))
DSAPI_JSON(FunctionDelta, DSAPI_FIELD(name), DSAPI_FIELD(arguments))
DSAPI_JSON(ToolCallDelta, DSAPI_FIELD(index), DSAPI_FIELD(id),
           DSAPI_FIELD(type), DSAPI_FIELD(function))
DSAPI_JSON(Message, DSAPI_FIELD(role), DSAPI_FIELD(content), DSAPI_FIELD(name),
           DSAPI_FIELD(prefix), DSAPI_FIELD(reasoning_content),
           DSAPI_FIELD(tool_call_id), DSAPI_FIELD(tool_calls),
           DSAPI_FIELD(server_tool_calls))
DSAPI_JSON(OutputMessage, DSAPI_FIELD(role), DSAPI_FIELD(content),
           DSAPI_FIELD(reasoning_content), DSAPI_FIELD(tool_calls),
           DSAPI_FIELD(annotations), DSAPI_FIELD(server_tool_calls),
           DSAPI_FIELD(title), DSAPI_FIELD(refusal))
DSAPI_JSON(Delta, DSAPI_FIELD(role), DSAPI_FIELD(content),
           DSAPI_FIELD(reasoning_content), DSAPI_FIELD(tool_calls),
           DSAPI_FIELD(annotations), DSAPI_FIELD(server_tool_calls),
           DSAPI_FIELD(title), DSAPI_FIELD(refusal))
DSAPI_JSON(TopLogprob, DSAPI_FIELD(token), DSAPI_FIELD(logprob),
           DSAPI_FIELD(bytes))
DSAPI_JSON(TokenLogprob, DSAPI_FIELD(token), DSAPI_FIELD(logprob),
           DSAPI_FIELD(bytes), DSAPI_FIELD(top_logprobs))
DSAPI_JSON(Logprobs, DSAPI_FIELD(content), DSAPI_FIELD(reasoning_content))
DSAPI_JSON(Choice, DSAPI_FIELD(index), DSAPI_FIELD(message),
           DSAPI_FIELD(finish_reason), DSAPI_FIELD(logprobs))
DSAPI_JSON(StreamChoice, DSAPI_FIELD(index), DSAPI_FIELD(delta),
           DSAPI_FIELD(finish_reason), DSAPI_FIELD(logprobs),
           DSAPI_FIELD(server_tool_event))

namespace detail {
class Request : public dsapi::JsonModel<Request> {
public:
    std::string model;
    std::vector<Message> messages;
    Opt<Nullable<Thinking>> thinking;
    Opt<std::string> reasoning_effort;
    Opt<Nullable<int64_t>> max_tokens;
    Opt<Nullable<ResponseFormat>> response_format;
    Opt<Json> stop;
    Opt<Nullable<bool>> stream;
    Opt<Nullable<StreamOptions>> stream_options;
    Opt<Nullable<double>> temperature;
    Opt<Nullable<double>> top_p;
    Opt<Nullable<std::vector<Json>>> tools;
    Opt<Json> tool_choice;
    Opt<Nullable<SafetyCheck>> safety_check;
    Opt<Nullable<Title>> title;
    Opt<Nullable<bool>> logprobs;
    Opt<Nullable<int64_t>> top_logprobs;
    Opt<Nullable<std::string>> user_id;
    Opt<Json> frequency_penalty;
    Opt<Json> presence_penalty;
};

DSAPI_JSON(Request, DSAPI_FIELD(model), DSAPI_FIELD(messages),
           DSAPI_FIELD(thinking), DSAPI_FIELD(reasoning_effort),
           DSAPI_FIELD(max_tokens), DSAPI_FIELD(response_format),
           DSAPI_FIELD(stop), DSAPI_FIELD(stream), DSAPI_FIELD(stream_options),
           DSAPI_FIELD(temperature), DSAPI_FIELD(top_p), DSAPI_FIELD(tools),
           DSAPI_FIELD(tool_choice), DSAPI_FIELD(safety_check),
           DSAPI_FIELD(title), DSAPI_FIELD(logprobs), DSAPI_FIELD(top_logprobs),
           DSAPI_FIELD(user_id), DSAPI_FIELD(frequency_penalty),
           DSAPI_FIELD(presence_penalty))
}  // namespace detail

DSAPI_PIMPL_JSON(Request)
DSAPI_PIMPL_ACCESS(Request, std::string, model)
DSAPI_PIMPL_ACCESS(Request, std::vector<Message>, messages)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<Thinking>>, thinking)
DSAPI_PIMPL_ACCESS(Request, Opt<std::string>, reasoning_effort)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<int64_t>>, max_tokens)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<ResponseFormat>>, response_format)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, stop)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<bool>>, stream)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<StreamOptions>>, stream_options)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<double>>, temperature)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<double>>, top_p)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<std::vector<Json>>>, tools)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, tool_choice)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<SafetyCheck>>, safety_check)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<Title>>, title)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<bool>>, logprobs)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<int64_t>>, top_logprobs)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<std::string>>, user_id)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, frequency_penalty)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, presence_penalty)
DSAPI_PIMPL_ACCESS(Request, Json, extra)

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::string id;
    std::string object;
    int64_t created = {};
    std::string model;
    Opt<Nullable<std::string>> system_fingerprint;
    std::vector<Choice> choices;
    Opt<Nullable<CompletionUsage>> usage;
};

DSAPI_JSON(Response, DSAPI_FIELD(id), DSAPI_FIELD(object), DSAPI_FIELD(created),
           DSAPI_FIELD(model), DSAPI_FIELD(system_fingerprint),
           DSAPI_FIELD(choices), DSAPI_FIELD(usage))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::string, id)
DSAPI_PIMPL_GET(Response, std::string, object)
DSAPI_PIMPL_GET(Response, int64_t, created)
DSAPI_PIMPL_GET(Response, std::string, model)
DSAPI_PIMPL_GET(Response, Opt<Nullable<std::string>>, system_fingerprint)
DSAPI_PIMPL_GET(Response, std::vector<Choice>, choices)
DSAPI_PIMPL_GET(Response, Opt<Nullable<CompletionUsage>>, usage)
DSAPI_PIMPL_GET(Response, Json, extra)

namespace detail {
class StreamResponse : public dsapi::JsonModel<StreamResponse> {
public:
    std::string id;
    std::string object;
    int64_t created = {};
    std::string model;
    Opt<Nullable<std::string>> system_fingerprint;
    std::vector<StreamChoice> choices;
    Opt<Nullable<CompletionUsage>> usage;
};

DSAPI_JSON(StreamResponse, DSAPI_FIELD(id), DSAPI_FIELD(object),
           DSAPI_FIELD(created), DSAPI_FIELD(model),
           DSAPI_FIELD(system_fingerprint), DSAPI_FIELD(choices),
           DSAPI_FIELD(usage))
}  // namespace detail

DSAPI_PIMPL_JSON(StreamResponse)
DSAPI_PIMPL_GET(StreamResponse, std::string, id)
DSAPI_PIMPL_GET(StreamResponse, std::string, object)
DSAPI_PIMPL_GET(StreamResponse, int64_t, created)
DSAPI_PIMPL_GET(StreamResponse, std::string, model)
DSAPI_PIMPL_GET(StreamResponse, Opt<Nullable<std::string>>, system_fingerprint)
DSAPI_PIMPL_GET(StreamResponse, std::vector<StreamChoice>, choices)
DSAPI_PIMPL_GET(StreamResponse, Opt<Nullable<CompletionUsage>>, usage)
DSAPI_PIMPL_GET(StreamResponse, Json, extra)

}  // namespace dsapi::chat
