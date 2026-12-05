#include "dsapi/model_list.hpp"

#include "dsapi/detail/pimpl.tpp"

namespace dsapi {
namespace detail {
class ModelListResponse {
    std::vector<ModelMeta> models_;

public:
    std::string object_;

    ModelListResponse() = default;

    explicit ModelListResponse(const nlohmann::json& j)
        : models_(j.at(K_DATA).get<std::vector<ModelMeta>>()),
          object_(j.at(K_OBJECT).get<std::string>()) {}

    const std::vector<ModelMeta>& models() const { return models_; }
};

}  // namespace detail

template class Pimpl<detail::ModelListResponse>;

void from_json(const nlohmann::json& src, ModelMeta::Effort& dst) {
    dst = {src.value(K_SUPPORTED_LEVELS, std::vector<std::string>{}),
           src.value(K_DEFAULT_LEVEL, missing_value<std::string>())};
}

void to_json(nlohmann::json& dst, const ModelMeta::Effort& src) {
    dst = nlohmann::json::object();
    if (!src.supported.empty()) {
        dst[K_SUPPORTED_LEVELS] = src.supported;
    }
    if (!src.default_effort.empty()) {
        dst[K_DEFAULT_LEVEL] = src.default_effort;
    }
}

void from_json(const nlohmann::json& src,
               ModelMeta::ApiCapabilities::Messages& dst) {
    dst = {src.value(K_SYSTEM_PROMPT_UPDATE, std::string{}),
           src.value(K_TOOL_UPDATE, std::string{})};
}

void to_json(nlohmann::json& dst,
             const ModelMeta::ApiCapabilities::Messages& src) {
    dst = nlohmann::json::object();
    if (!src.sys_prompt_update.empty()) {
        dst[K_SYSTEM_PROMPT_UPDATE] = src.sys_prompt_update;
    }
    if (!src.tool_update.empty()) {
        dst[K_TOOL_UPDATE] = src.tool_update;
    }
}

void from_json(const nlohmann::json& src, ModelMeta::ApiCapabilities& dst) {
    const auto& object = src.get_ref<const nlohmann::json::object_t&>();
    const auto it = object.find(K_ANTHROPIC_MESSAGES);
    dst.anthropic_messages =
        it == object.end()
            ? Opt<ModelMeta::ApiCapabilities::Messages>{}
            : it->second.get<ModelMeta::ApiCapabilities::Messages>();
}

void to_json(nlohmann::json& dst, const ModelMeta::ApiCapabilities& src) {
    dst = nlohmann::json::object();
    if (src.anthropic_messages) {
        dst[K_ANTHROPIC_MESSAGES] = *src.anthropic_messages;
    }
}

void from_json(const nlohmann::json& src, ModelMeta& dst) {
    ModelMeta model;
    src.at(K_ID).get_to(model.id);
    src.at(K_OBJECT).get_to(model.object);
    src.at(K_OWNED_BY).get_to(model.owned_by);
    model.name = src.value(K_NAME, model.name);
    model.ctx_window = src.value(K_CONTEXT_WINDOW, model.ctx_window);
    model.max_output_tokens =
        src.value(K_MAX_OUTPUT_TOKENS, model.max_output_tokens);
    model.input_modalities =
        src.value(K_INPUT_MODALITIES, model.input_modalities);
    model.output_modalities =
        src.value(K_OUTPUT_MODALITIES, model.output_modalities);
    model.effort = src.value(K_EFFORT, model.effort);
    model.api_caps = src.value(K_API_CAPABILITIES, model.api_caps);
    dst = std::move(model);
}

void to_json(nlohmann::json& dst, const ModelMeta& src) {
    dst = {{K_ID, src.id}, {K_OBJECT, src.object}, {K_OWNED_BY, src.owned_by}};
    if (!src.name.empty()) {
        dst[K_NAME] = src.name;
    }
    if (src.ctx_window != missing_value<int64_t>()) {
        dst[K_CONTEXT_WINDOW] = src.ctx_window;
    }
    if (src.max_output_tokens != missing_value<int64_t>()) {
        dst[K_MAX_OUTPUT_TOKENS] = src.max_output_tokens;
    }
    if (!src.input_modalities.empty()) {
        dst[K_INPUT_MODALITIES] = src.input_modalities;
    }
    if (!src.output_modalities.empty()) {
        dst[K_OUTPUT_MODALITIES] = src.output_modalities;
    }

    nlohmann::json effort = src.effort;
    if (!effort.empty()) {
        dst[K_EFFORT] = std::move(effort);
    }
    nlohmann::json api_caps = src.api_caps;
    if (!api_caps.empty()) {
        dst[K_API_CAPABILITIES] = std::move(api_caps);
    }
}

ModelListResponse::ModelListResponse() {}

ModelListResponse::ModelListResponse(const nlohmann::json& j) : Pimpl(j) {}

const std::string& ModelListResponse::object() const { return impl().object_; }

const std::vector<ModelMeta>& ModelListResponse::modellist() const {
    return impl().models();
}

const ModelMeta& ModelListResponse::modellist(size_t idx) const {
    return impl().models().at(idx);
}

size_t ModelListResponse::modellist_length() const {
    return impl().models().size();
}

nlohmann::json ModelListResponse::to_json() const {
    return {{K_OBJECT, object()}, {K_DATA, modellist()}};
}

void from_json(const nlohmann::json& src, ModelListResponse& dst) {
    dst.impl() = detail::ModelListResponse(src);
}

void to_json(nlohmann::json& dst, const ModelListResponse& src) {
    dst = src.to_json();
}
}  // namespace dsapi