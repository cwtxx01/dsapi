#include "dsapi/completion.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi {
DSAPI_JSON(SafetyCheck, DSAPI_FIELD(level))
DSAPI_JSON(Title, DSAPI_FIELD(enabled))
DSAPI_JSON(StreamOptions, DSAPI_FIELD(include_usage))
DSAPI_JSON(PromptTokensDetails, DSAPI_FIELD(cached_tokens))
DSAPI_JSON(CompletionTokensDetails, DSAPI_FIELD(reasoning_tokens),
           DSAPI_FIELD(safety_tokens))
DSAPI_JSON(ServerToolUse, DSAPI_FIELD(web_search_requests),
           DSAPI_FIELD(web_fetch_requests), DSAPI_FIELD(tool_search),
           DSAPI_FIELD(tool_fetch), DSAPI_FIELD(tool_image_search))
DSAPI_JSON(CompletionUsage, DSAPI_FIELD(prompt_tokens),
           DSAPI_FIELD(completion_tokens), DSAPI_FIELD(total_tokens),
           DSAPI_FIELD(prompt_tokens_details),
           DSAPI_FIELD(prompt_cache_hit_tokens),
           DSAPI_FIELD(prompt_cache_miss_tokens),
           DSAPI_FIELD(completion_tokens_details), DSAPI_FIELD(server_tool_use))
DSAPI_JSON(ErrorInfo, DSAPI_FIELD(message), DSAPI_FIELD(type),
           DSAPI_FIELD(code), DSAPI_FIELD(param))

namespace detail {
class ErrorResponse : public dsapi::JsonModel<ErrorResponse> {
public:
    ErrorInfo error;
};

DSAPI_JSON(ErrorResponse, DSAPI_FIELD(error))
}  // namespace detail

DSAPI_PIMPL_JSON(ErrorResponse)
DSAPI_PIMPL_GET(ErrorResponse, ErrorInfo, error)
DSAPI_PIMPL_GET(ErrorResponse, Json, extra)

}  // namespace dsapi
