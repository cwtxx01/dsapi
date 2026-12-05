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

namespace detail {
class ModelListResponse;
}

struct ModelMeta {
    struct Effort {
        std::vector<std::string> supported_levels;
        std::string default_level = missing_value<std::string>();

        friend void from_json(const nlohmann::json& src, Effort& dst);
        friend void to_json(nlohmann::json& dst, const Effort& src);
    };

    struct ApiCapabilities {
        struct Messages {
            std::string system_prompt_update;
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
    int64_t context_window = missing_value<int64_t>();
    int64_t max_output_tokens = missing_value<int64_t>();
    std::vector<std::string> input_modalities;
    std::vector<std::string> output_modalities;
    Effort effort;
    ApiCapabilities api_capabilities;

    friend void from_json(const nlohmann::json& src, ModelMeta& dst);
    friend void to_json(nlohmann::json& dst, const ModelMeta& src);
};

struct ModelListResponse : private detail::Pimpl<detail::ModelListResponse> {
    ModelListResponse();

    explicit ModelListResponse(const nlohmann::json&);
    ~ModelListResponse();
    ModelListResponse(ModelListResponse&&) noexcept;
    ModelListResponse& operator=(ModelListResponse&&) noexcept;

    // always is "list" if normal
    const std::string& object() const;

    const std::vector<ModelMeta>& data() const;

    const ModelMeta& data(size_t idx) const;

    size_t size() const;

    nlohmann::json to_json() const;

    static ModelListResponse from_json(const nlohmann::json& src);

    friend void from_json(const nlohmann::json& src, ModelListResponse& dst);

    friend void to_json(nlohmann::json& dst, const ModelListResponse& src);
};
}  // namespace dsapi

#endif  // DSAPI_MODEL_LIST_HPP__