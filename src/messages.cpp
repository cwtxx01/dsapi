#include "dsapi/messages.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi::messages {
bool StreamEvent::is_terminal() const {
    return type() == "message_stop" || type() == "error";
}

DSAPI_JSON(Message, DSAPI_FIELD(role), DSAPI_FIELD(content))
DSAPI_JSON(Thinking, DSAPI_FIELD(type), DSAPI_FIELD(budget_tokens))
DSAPI_JSON(OutputConfig, DSAPI_FIELD(effort))
DSAPI_JSON(Metadata, DSAPI_FIELD(user_id))
DSAPI_JSON(ToolChoice, DSAPI_FIELD(type), DSAPI_FIELD(name),
           DSAPI_FIELD(disable_parallel_tool_use))
DSAPI_JSON(StopDetails, DSAPI_FIELD(type), DSAPI_FIELD(category),
           DSAPI_FIELD(explanation))
DSAPI_JSON(OutputTokensDetails, DSAPI_FIELD(thinking_tokens),
           DSAPI_FIELD(safety_tokens))
DSAPI_JSON(Usage, DSAPI_FIELD(input_tokens), DSAPI_FIELD(output_tokens),
           DSAPI_FIELD(cache_creation_input_tokens),
           DSAPI_FIELD(cache_read_input_tokens), DSAPI_FIELD(service_tier),
           DSAPI_FIELD(output_tokens_details), DSAPI_FIELD(server_tool_use))
DSAPI_JSON(ContentBlock, DSAPI_FIELD(type), DSAPI_FIELD(text),
           DSAPI_FIELD(thinking), DSAPI_FIELD(signature), DSAPI_FIELD(id),
           DSAPI_FIELD(name), DSAPI_FIELD(input), DSAPI_FIELD(tool_use_id),
           DSAPI_FIELD(content), DSAPI_FIELD(citations), DSAPI_FIELD(kind),
           DSAPI_FIELD(caller))
DSAPI_JSON(Delta, DSAPI_FIELD(type), DSAPI_FIELD(text), DSAPI_FIELD(thinking),
           DSAPI_FIELD(signature), DSAPI_FIELD(partial_json),
           DSAPI_FIELD(citation), DSAPI_FIELD(stop_reason),
           DSAPI_FIELD(stop_sequence), DSAPI_FIELD(stop_details),
           DSAPI_FIELD(title))

namespace detail {
class Request : public dsapi::JsonModel<Request> {
public:
    std::string model;
    std::vector<Message> messages;
    Opt<Json> system;
    Opt<Nullable<int64_t>> max_tokens;
    Opt<Nullable<bool>> stream;
    Opt<Nullable<Thinking>> thinking;
    Opt<Nullable<OutputConfig>> output_config;
    Opt<Nullable<std::vector<Json>>> tools;
    Opt<Nullable<ToolChoice>> tool_choice;
    Opt<Nullable<std::vector<std::string>>> stop_sequences;
    Opt<Nullable<double>> temperature;
    Opt<Nullable<double>> top_p;
    Opt<Nullable<Metadata>> metadata;
    Opt<Nullable<SafetyCheck>> safety_check;
    Opt<Nullable<Title>> title;
};

DSAPI_JSON(Request, DSAPI_FIELD(model), DSAPI_FIELD(messages),
           DSAPI_FIELD(system), DSAPI_FIELD(max_tokens), DSAPI_FIELD(stream),
           DSAPI_FIELD(thinking), DSAPI_FIELD(output_config),
           DSAPI_FIELD(tools), DSAPI_FIELD(tool_choice),
           DSAPI_FIELD(stop_sequences), DSAPI_FIELD(temperature),
           DSAPI_FIELD(top_p), DSAPI_FIELD(metadata), DSAPI_FIELD(safety_check),
           DSAPI_FIELD(title))
}  // namespace detail

DSAPI_PIMPL_JSON(Request)
DSAPI_PIMPL_ACCESS(Request, std::string, model)
DSAPI_PIMPL_ACCESS(Request, std::vector<Message>, messages)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, system)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<int64_t>>, max_tokens)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<bool>>, stream)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<Thinking>>, thinking)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<OutputConfig>>, output_config)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<std::vector<Json>>>, tools)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<ToolChoice>>, tool_choice)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<std::vector<std::string>>>,
                   stop_sequences)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<double>>, temperature)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<double>>, top_p)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<Metadata>>, metadata)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<SafetyCheck>>, safety_check)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<Title>>, title)
DSAPI_PIMPL_ACCESS(Request, Json, extra)

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::string id;
    std::string type;
    std::string role;
    std::string model;
    std::vector<ContentBlock> content;
    Nullable<std::string> stop_reason;
    Nullable<std::string> stop_sequence;
    Opt<Nullable<StopDetails>> stop_details;
    Opt<std::string> title;
    Usage usage;
};

DSAPI_JSON(Response, DSAPI_FIELD(id), DSAPI_FIELD(type), DSAPI_FIELD(role),
           DSAPI_FIELD(model), DSAPI_FIELD(content), DSAPI_FIELD(stop_reason),
           DSAPI_FIELD(stop_sequence), DSAPI_FIELD(stop_details),
           DSAPI_FIELD(title), DSAPI_FIELD(usage))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::string, id)
DSAPI_PIMPL_GET(Response, std::string, type)
DSAPI_PIMPL_GET(Response, std::string, role)
DSAPI_PIMPL_GET(Response, std::string, model)
DSAPI_PIMPL_GET(Response, std::vector<ContentBlock>, content)
DSAPI_PIMPL_GET(Response, Nullable<std::string>, stop_reason)
DSAPI_PIMPL_GET(Response, Nullable<std::string>, stop_sequence)
DSAPI_PIMPL_GET(Response, Opt<Nullable<StopDetails>>, stop_details)
DSAPI_PIMPL_GET(Response, Opt<std::string>, title)
DSAPI_PIMPL_GET(Response, Usage, usage)
DSAPI_PIMPL_GET(Response, Json, extra)

namespace detail {
class StreamEvent : public dsapi::JsonModel<StreamEvent> {
public:
    std::string type;
    Opt<int64_t> index;
    Opt<messages::Response> message;
    Opt<ContentBlock> content_block;
    Opt<Delta> delta;
    Opt<Usage> usage;
    Opt<ErrorInfo> error;
};

DSAPI_JSON(StreamEvent, DSAPI_FIELD(type), DSAPI_FIELD(index),
           DSAPI_FIELD(message), DSAPI_FIELD(content_block), DSAPI_FIELD(delta),
           DSAPI_FIELD(usage), DSAPI_FIELD(error))
}  // namespace detail

DSAPI_PIMPL_JSON(StreamEvent)
DSAPI_PIMPL_GET(StreamEvent, std::string, type)
DSAPI_PIMPL_GET(StreamEvent, Opt<int64_t>, index)
DSAPI_PIMPL_GET(StreamEvent, Opt<Response>, message)
DSAPI_PIMPL_GET(StreamEvent, Opt<ContentBlock>, content_block)
DSAPI_PIMPL_GET(StreamEvent, Opt<Delta>, delta)
DSAPI_PIMPL_GET(StreamEvent, Opt<Usage>, usage)
DSAPI_PIMPL_GET(StreamEvent, Opt<ErrorInfo>, error)
DSAPI_PIMPL_GET(StreamEvent, Json, extra)

namespace detail {
class ErrorResponse : public dsapi::JsonModel<ErrorResponse> {
public:
    std::string type;
    ErrorInfo error;
};

DSAPI_JSON(ErrorResponse, DSAPI_FIELD(type), DSAPI_FIELD(error))
}  // namespace detail

DSAPI_PIMPL_JSON(ErrorResponse)
DSAPI_PIMPL_GET(ErrorResponse, std::string, type)
DSAPI_PIMPL_GET(ErrorResponse, ErrorInfo, error)
DSAPI_PIMPL_GET(ErrorResponse, Json, extra)

}  // namespace dsapi::messages
