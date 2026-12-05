#include "dsapi/model_list.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi {
DSAPI_JSON(ModelMeta::Effort, DSAPI_DEFAULT_FIELD(supported_levels),
           DSAPI_DEFAULT_FIELD(default_level))

DSAPI_JSON(ModelMeta::ApiCapabilities::Messages,
           DSAPI_DEFAULT_FIELD(system_prompt_update),
           DSAPI_DEFAULT_FIELD(tool_update))

DSAPI_JSON(ModelMeta::ApiCapabilities, DSAPI_FIELD(anthropic_messages))

DSAPI_JSON(ModelMeta, DSAPI_FIELD(id), DSAPI_FIELD(object),
           DSAPI_FIELD(owned_by), DSAPI_DEFAULT_FIELD(name),
           DSAPI_DEFAULT_FIELD(context_window),
           DSAPI_DEFAULT_FIELD(max_output_tokens),
           DSAPI_DEFAULT_FIELD(input_modalities),
           DSAPI_DEFAULT_FIELD(output_modalities),
           DSAPI_DEFAULT_FIELD(effort), DSAPI_DEFAULT_FIELD(api_capabilities))

namespace detail {
class ModelListResponse {
public:
    std::string object;
    std::vector<ModelMeta> data;
};

DSAPI_JSON(ModelListResponse, DSAPI_FIELD(object), DSAPI_FIELD(data))
}  // namespace detail

DSAPI_PIMPL_JSON(ModelListResponse)
DSAPI_PIMPL_GET(ModelListResponse, std::string, object)
DSAPI_PIMPL_GET(ModelListResponse, std::vector<ModelMeta>, data)

const ModelMeta& ModelListResponse::data(size_t idx) const {
    return data().at(idx);
}

size_t ModelListResponse::size() const { return data().size(); }
}  // namespace dsapi
