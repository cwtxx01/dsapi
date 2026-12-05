/******************************************
 *@file         model_list.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_MODEL_LIST_HPP__
#define DSAPI_MODEL_LIST_HPP__

#include <cstdint>
#include <nlohmann/json_fwd.hpp>
#include <string>
#include <vector>

#include "detail/common.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod MODEL_LIST_METHOD = HttpMethod::get;
inline constexpr char MODEL_LIST_PATH[] = "/models";

// List response and model metadata (object is shared by both).
inline constexpr char K_OBJECT[] = "object";
inline constexpr char K_DATA[] = "data";
inline constexpr char K_ID[] = "id";
inline constexpr char K_OWNED_BY[] = "owned_by";
inline constexpr char K_NAME[] = "name";
inline constexpr char K_CONTEXT_WINDOW[] = "context_window";
inline constexpr char K_MAX_OUTPUT_TOKENS[] = "max_output_tokens";
inline constexpr char K_INPUT_MODALITIES[] = "input_modalities";
inline constexpr char K_OUTPUT_MODALITIES[] = "output_modalities";
inline constexpr char K_EFFORT[] = "effort";
inline constexpr char K_API_CAPABILITIES[] = "api_capabilities";

// Nested effort and API capability metadata.
inline constexpr char K_SUPPORTED_LEVELS[] = "supported_levels";
inline constexpr char K_DEFAULT_LEVEL[] = "default_level";
inline constexpr char K_ANTHROPIC_MESSAGES[] = "anthropic_messages";
inline constexpr char K_SYSTEM_PROMPT_UPDATE[] = "system_prompt_update";
inline constexpr char K_TOOL_UPDATE[] = "tool_update";

namespace detail {
class ModelListResponse;
}

struct ModelMeta {
    struct Effort {
        std::vector<std::string> supported;
        std::string default_effort = missing_value<std::string>();

        friend void from_json(const nlohmann::json& src, Effort& dst);
        friend void to_json(nlohmann::json& dst, const Effort& src);
    };

    struct ApiCapabilities {
        struct Messages {
            std::string sys_prompt_update;
            std::string tool_update;

            friend void from_json(const nlohmann::json& src, Messages& dst);
            friend void to_json(nlohmann::json& dst, const Messages& src);
        };

        Opt<Messages> anthropic_messages;

        friend void from_json(const nlohmann::json& src, ApiCapabilities& dst);
        friend void to_json(nlohmann::json& dst, const ApiCapabilities& src);
    };

    std::string id;
    std::string object;
    std::string owned_by;
    std::string name = missing_value<std::string>();
    int64_t ctx_window = missing_value<int64_t>();
    int64_t max_output_tokens = missing_value<int64_t>();
    std::vector<std::string> input_modalities;
    std::vector<std::string> output_modalities;
    Effort effort;
    ApiCapabilities api_caps;

    friend void from_json(const nlohmann::json& src, ModelMeta& dst);
    friend void to_json(nlohmann::json& dst, const ModelMeta& src);
};

struct ModelListResponse : private dsapi::detail::Pimpl<detail::ModelListResponse> {
    ModelListResponse();

    explicit ModelListResponse(const nlohmann::json&);
    ~ModelListResponse();
    ModelListResponse(ModelListResponse&&) noexcept;
    ModelListResponse& operator=(ModelListResponse&&) noexcept;

    // always is "list" if normal
    const std::string& object() const;

    const std::vector<ModelMeta>& modellist() const;

    const ModelMeta& modellist(size_t idx) const;

    size_t modellist_length() const;

    nlohmann::json to_json() const;

    static ModelListResponse from_json(const nlohmann::json& src);

    friend void from_json(const nlohmann::json& src, ModelListResponse& dst);

    friend void to_json(nlohmann::json& dst, const ModelListResponse& src);
};
}  // namespace dsapi

#endif  // DSAPI_MODEL_LIST_HPP__