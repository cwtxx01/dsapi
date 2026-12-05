#include "dsapi/responses.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi::responses::detail {
class Request : public dsapi::JsonModel<Request> {
public:
    std::string model;
    Opt<Input> input;
    Opt<Nullable<std::string>> instructions;
    Opt<Nullable<Reason>> reasoning;
    Opt<Nullable<int64_t>> max_output_tokens;
    Opt<Nullable<bool>> stream;
    Opt<Nullable<double>> temperature;
    Opt<Nullable<double>> top_p;
    Opt<Nullable<Text>> text;
    Opt<Nullable<std::vector<Tool>>> tools;
    Opt<ToolChoice> tool_choice;
    Opt<Nullable<int64_t>> top_logprobs;
    Opt<Nullable<std::string>> user;
    Opt<Nullable<SafetyCheck>> safety_check;
    Opt<Nullable<Title>> title;
};

DSAPI_JSON(Request, DSAPI_FIELD(model), DSAPI_FIELD(input),
           DSAPI_FIELD(instructions), DSAPI_FIELD(reasoning),
           DSAPI_FIELD(max_output_tokens), DSAPI_FIELD(stream),
           DSAPI_FIELD(temperature), DSAPI_FIELD(top_p), DSAPI_FIELD(text),
           DSAPI_FIELD(tools), DSAPI_FIELD(tool_choice),
           DSAPI_FIELD(top_logprobs), DSAPI_FIELD(user),
           DSAPI_FIELD(safety_check), DSAPI_FIELD(title))
}  // namespace dsapi::responses::detail

namespace dsapi::responses {
namespace {
template <typename T>
T& present(Opt<T>& field) {
    return field ? *field : field.emplace();
}

template <typename T>
T& present(Opt<Nullable<T>>& field) {
    return present(present<Nullable<T>>(field).value);
}

template <typename T>
const T& value_or_default(const Opt<T>& field) {
    static const T empty{};
    return field ? *field : empty;
}

template <typename T>
const T& value_or_default(const Opt<Nullable<T>>& field) {
    return value_or_default(value_or_default<Nullable<T>>(field).value);
}

template <typename T>
T value_or_missing(const Opt<Nullable<T>>& field) {
    return field ? field->value.value_or(missing_value<T>())
                 : missing_value<T>();
}
}  // namespace

DSAPI_PIMPL_JSON(Request)

std::string& Request::model() { return impl().model; }
const std::string& Request::model() const { return impl().model; }

#define DSAPI_RESPONSE_ACCESSOR(Type, name)                \
    Type& Request::name() { return present(impl().name); } \
    const Type& Request::name() const { return value_or_default(impl().name); }
DSAPI_RESPONSE_ACCESSOR(Input, input)
DSAPI_RESPONSE_ACCESSOR(std::string, instructions)
DSAPI_RESPONSE_ACCESSOR(Reason, reasoning)
DSAPI_RESPONSE_ACCESSOR(Text, text)
DSAPI_RESPONSE_ACCESSOR(std::vector<Tool>, tools)
DSAPI_RESPONSE_ACCESSOR(ToolChoice, tool_choice)
DSAPI_RESPONSE_ACCESSOR(std::string, user)
DSAPI_RESPONSE_ACCESSOR(SafetyCheck, safety_check)
DSAPI_RESPONSE_ACCESSOR(Title, title)
#undef DSAPI_RESPONSE_ACCESSOR

#define DSAPI_RESPONSE_SCALAR(Type, name)                                   \
    void Request::name(Type value) { impl().name = Nullable<Type>(value); } \
    Type Request::name() const { return value_or_missing(impl().name); }
DSAPI_RESPONSE_SCALAR(int64_t, max_output_tokens)
DSAPI_RESPONSE_SCALAR(bool, stream)
DSAPI_RESPONSE_SCALAR(double, temperature)
DSAPI_RESPONSE_SCALAR(double, top_p)
DSAPI_RESPONSE_SCALAR(int64_t, top_logprobs)
#undef DSAPI_RESPONSE_SCALAR

DSAPI_PIMPL_ACCESS(Request, Json, extra)

bool StreamEvent::is_terminal() const {
    return type() == "response.completed" || type() == "response.incomplete" ||
           type() == "response.failed";
}

DSAPI_JSON(Reason, DSAPI_FIELD(effort))
DSAPI_JSON(Format, DSAPI_FIELD(type), DSAPI_FIELD(name), DSAPI_FIELD(schema))
DSAPI_JSON(Text, DSAPI_FIELD(format))
DSAPI_JSON(Tool, DSAPI_FIELD(type), DSAPI_FIELD(name), DSAPI_FIELD(description),
           DSAPI_FIELD(parameters), DSAPI_FIELD(execution))
DSAPI_JSON(InputItem, DSAPI_FIELD(type), DSAPI_FIELD(role),
           DSAPI_FIELD(content), DSAPI_FIELD(call_id), DSAPI_FIELD(name),
           DSAPI_FIELD(arguments), DSAPI_FIELD(output), DSAPI_FIELD(execution),
           DSAPI_FIELD(tools))
DSAPI_JSON(OutputItem, DSAPI_FIELD(type), DSAPI_FIELD(id), DSAPI_FIELD(status),
           DSAPI_FIELD(role), DSAPI_FIELD(content), DSAPI_FIELD(call_id),
           DSAPI_FIELD(name), DSAPI_FIELD(arguments), DSAPI_FIELD(execution),
           DSAPI_FIELD(kind), DSAPI_FIELD(action), DSAPI_FIELD(page),
           DSAPI_FIELD(signature), DSAPI_FIELD(error))
DSAPI_JSON(IncompleteDetails, DSAPI_FIELD(reason))
DSAPI_JSON(Usage, DSAPI_FIELD(input_tokens), DSAPI_FIELD(output_tokens),
           DSAPI_FIELD(total_tokens), DSAPI_FIELD(input_tokens_details),
           DSAPI_FIELD(output_tokens_details), DSAPI_FIELD(server_tool_use))

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::string id;
    std::string object;
    int64_t created_at = {};
    std::string status;
    std::string model;
    std::vector<OutputItem> output;
    Opt<Nullable<ErrorInfo>> error;
    Opt<Nullable<IncompleteDetails>> incomplete_details;
    Opt<std::string> title;
    Opt<Nullable<Usage>> usage;
};

DSAPI_JSON(Response, DSAPI_FIELD(id), DSAPI_FIELD(object),
           DSAPI_FIELD(created_at), DSAPI_FIELD(status), DSAPI_FIELD(model),
           DSAPI_FIELD(output), DSAPI_FIELD(error),
           DSAPI_FIELD(incomplete_details), DSAPI_FIELD(title),
           DSAPI_FIELD(usage))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::string, id)
DSAPI_PIMPL_GET(Response, std::string, object)
DSAPI_PIMPL_GET(Response, int64_t, created_at)
DSAPI_PIMPL_GET(Response, std::string, status)
DSAPI_PIMPL_GET(Response, std::string, model)
DSAPI_PIMPL_GET(Response, std::vector<OutputItem>, output)
DSAPI_PIMPL_GET(Response, Opt<Nullable<ErrorInfo>>, error)
DSAPI_PIMPL_GET(Response, Opt<Nullable<IncompleteDetails>>, incomplete_details)
DSAPI_PIMPL_GET(Response, Opt<std::string>, title)
DSAPI_PIMPL_GET(Response, Opt<Nullable<Usage>>, usage)
DSAPI_PIMPL_GET(Response, Json, extra)

namespace detail {
class StreamEvent : public dsapi::JsonModel<StreamEvent> {
public:
    std::string type;
    int64_t sequence_number = {};
    Opt<responses::Response> response;
    Opt<OutputItem> item;
    Opt<std::string> item_id;
    Opt<int64_t> output_index;
    Opt<int64_t> content_index;
    Opt<int64_t> summary_index;
    Opt<Json> part;
    Opt<Json> delta;
    Opt<std::string> text;
    Opt<std::string> arguments;
    Opt<std::vector<Json>> logprobs;
};

DSAPI_JSON(StreamEvent, DSAPI_FIELD(type), DSAPI_FIELD(sequence_number),
           DSAPI_FIELD(response), DSAPI_FIELD(item), DSAPI_FIELD(item_id),
           DSAPI_FIELD(output_index), DSAPI_FIELD(content_index),
           DSAPI_FIELD(summary_index), DSAPI_FIELD(part), DSAPI_FIELD(delta),
           DSAPI_FIELD(text), DSAPI_FIELD(arguments), DSAPI_FIELD(logprobs))
}  // namespace detail

DSAPI_PIMPL_JSON(StreamEvent)
DSAPI_PIMPL_GET(StreamEvent, std::string, type)
DSAPI_PIMPL_GET(StreamEvent, int64_t, sequence_number)
DSAPI_PIMPL_GET(StreamEvent, Opt<Response>, response)
DSAPI_PIMPL_GET(StreamEvent, Opt<OutputItem>, item)
DSAPI_PIMPL_GET(StreamEvent, Opt<std::string>, item_id)
DSAPI_PIMPL_GET(StreamEvent, Opt<int64_t>, output_index)
DSAPI_PIMPL_GET(StreamEvent, Opt<int64_t>, content_index)
DSAPI_PIMPL_GET(StreamEvent, Opt<int64_t>, summary_index)
DSAPI_PIMPL_GET(StreamEvent, Opt<Json>, part)
DSAPI_PIMPL_GET(StreamEvent, Opt<Json>, delta)
DSAPI_PIMPL_GET(StreamEvent, Opt<std::string>, text)
DSAPI_PIMPL_GET(StreamEvent, Opt<std::string>, arguments)
DSAPI_PIMPL_GET(StreamEvent, Opt<std::vector<Json>>, logprobs)
DSAPI_PIMPL_GET(StreamEvent, Json, extra)

}  // namespace dsapi::responses
