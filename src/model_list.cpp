#include "dsapi/model_list.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi {
DSAPI_JSON(ModelMeta::Effort,
           DSAPI_DEFAULT_FIELD(K_SUPPORTED_LEVELS, supported),
           DSAPI_DEFAULT_FIELD(K_DEFAULT_LEVEL, default_effort))

DSAPI_JSON(ModelMeta::ApiCapabilities::Messages,
           DSAPI_DEFAULT_FIELD(K_SYSTEM_PROMPT_UPDATE, sys_prompt_update),
           DSAPI_DEFAULT_FIELD(K_TOOL_UPDATE, tool_update))

DSAPI_JSON(ModelMeta::ApiCapabilities, DSAPI_FIELD(anthropic_messages))

DSAPI_JSON(ModelMeta, DSAPI_FIELD(id), DSAPI_FIELD(object),
           DSAPI_FIELD(owned_by), DSAPI_DEFAULT_FIELD(K_NAME, name),
           DSAPI_DEFAULT_FIELD(K_CONTEXT_WINDOW, ctx_window),
           DSAPI_DEFAULT_FIELD(K_MAX_OUTPUT_TOKENS, max_output_tokens),
           DSAPI_DEFAULT_FIELD(K_INPUT_MODALITIES, input_modalities),
           DSAPI_DEFAULT_FIELD(K_OUTPUT_MODALITIES, output_modalities),
           DSAPI_DEFAULT_FIELD(K_EFFORT, effort),
           DSAPI_DEFAULT_FIELD(K_API_CAPABILITIES, api_caps))

namespace detail {
class ModelListResponse {
public:
    std::string object;
    std::vector<ModelMeta> modellist;
};

DSAPI_JSON(ModelListResponse, DSAPI_FIELD(object),
           DSAPI_NAMED_FIELD(K_DATA, modellist))
}  // namespace detail

DSAPI_PIMPL_JSON(ModelListResponse)
DSAPI_PIMPL_GET(ModelListResponse, std::string, object)
DSAPI_PIMPL_GET(ModelListResponse, std::vector<ModelMeta>, modellist)

const ModelMeta& ModelListResponse::modellist(size_t idx) const {
    return modellist().at(idx);
}

size_t ModelListResponse::modellist_length() const {
    return modellist().size();
}
}  // namespace dsapi
