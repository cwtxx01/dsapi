#include "dsapi/fim.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi::fim {
DSAPI_JSON(Logprobs, DSAPI_FIELD(text_offset), DSAPI_FIELD(token_logprobs),
           DSAPI_FIELD(tokens), DSAPI_FIELD(top_logprobs))
DSAPI_JSON(Choice, DSAPI_FIELD(text), DSAPI_FIELD(index),
           DSAPI_FIELD(finish_reason), DSAPI_FIELD(logprobs))

namespace detail {
class Request : public dsapi::JsonModel<Request> {
public:
    std::string model;
    std::string prompt;
    Opt<Nullable<bool>> echo;
    Opt<Nullable<int64_t>> logprobs;
    Opt<Nullable<int64_t>> max_tokens;
    Opt<Json> stop;
    Opt<Nullable<bool>> stream;
    Opt<Nullable<StreamOptions>> stream_options;
    Opt<Nullable<std::string>> suffix;
    Opt<Nullable<double>> temperature;
    Opt<Nullable<double>> top_p;
    Opt<Json> frequency_penalty;
    Opt<Json> presence_penalty;
};

DSAPI_JSON(Request, DSAPI_FIELD(model), DSAPI_FIELD(prompt), DSAPI_FIELD(echo),
           DSAPI_FIELD(logprobs), DSAPI_FIELD(max_tokens), DSAPI_FIELD(stop),
           DSAPI_FIELD(stream), DSAPI_FIELD(stream_options),
           DSAPI_FIELD(suffix), DSAPI_FIELD(temperature), DSAPI_FIELD(top_p),
           DSAPI_FIELD(frequency_penalty), DSAPI_FIELD(presence_penalty))
}  // namespace detail

DSAPI_PIMPL_JSON(Request)
DSAPI_PIMPL_ACCESS(Request, std::string, model)
DSAPI_PIMPL_ACCESS(Request, std::string, prompt)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<bool>>, echo)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<int64_t>>, logprobs)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<int64_t>>, max_tokens)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, stop)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<bool>>, stream)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<StreamOptions>>, stream_options)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<std::string>>, suffix)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<double>>, temperature)
DSAPI_PIMPL_ACCESS(Request, Opt<Nullable<double>>, top_p)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, frequency_penalty)
DSAPI_PIMPL_ACCESS(Request, Opt<Json>, presence_penalty)
DSAPI_PIMPL_ACCESS(Request, Json, extra)

namespace detail {
class Response : public dsapi::JsonModel<Response> {
public:
    std::string id;
    std::string object;
    std::string model;
    int64_t created = {};
    std::vector<Choice> choices;
    Opt<Nullable<std::string>> system_fingerprint;
    Opt<Nullable<CompletionUsage>> usage;
};

DSAPI_JSON(Response, DSAPI_FIELD(id), DSAPI_FIELD(object), DSAPI_FIELD(model),
           DSAPI_FIELD(created), DSAPI_FIELD(choices),
           DSAPI_FIELD(system_fingerprint), DSAPI_FIELD(usage))
}  // namespace detail

DSAPI_PIMPL_JSON(Response)
DSAPI_PIMPL_GET(Response, std::string, id)
DSAPI_PIMPL_GET(Response, std::string, object)
DSAPI_PIMPL_GET(Response, std::string, model)
DSAPI_PIMPL_GET(Response, int64_t, created)
DSAPI_PIMPL_GET(Response, std::vector<Choice>, choices)
DSAPI_PIMPL_GET(Response, Opt<Nullable<std::string>>, system_fingerprint)
DSAPI_PIMPL_GET(Response, Opt<Nullable<CompletionUsage>>, usage)
DSAPI_PIMPL_GET(Response, Json, extra)

}  // namespace dsapi::fim
