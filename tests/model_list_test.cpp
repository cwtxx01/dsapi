#include "dsapi/model_list.hpp"

#include <gtest/gtest.h>

namespace {
using nlohmann::json;

TEST(ModelList, round_trips_extended_metadata) {
    const auto src = json::parse(R"({
        "object": "list",
        "data": [{
            "id": "example-model",
            "object": "model",
            "owned_by": "example",
            "name": "Example Model",
            "context_window": 128000,
            "max_output_tokens": 8192,
            "input_modalities": ["text"],
            "output_modalities": ["text"],
            "effort": {"supported_levels": ["low", "high"], "default_level": "low"},
            "api_capabilities": {
                "anthropic_messages": {"system_prompt_update": "supported", "tool_update": "supported"}
            }
        }]
    })");

    const dsapi::ModelListResponse response(src);
    EXPECT_EQ(response.object(), "list");
    ASSERT_EQ(response.size(), 1u);
    const auto& model = response.data(0);
    EXPECT_EQ(model.context_window, 128'000);
    ASSERT_TRUE(model.api_capabilities.anthropic_messages.has_value());
    EXPECT_EQ(model.api_capabilities.anthropic_messages->system_prompt_update,
              "supported");
    EXPECT_EQ(response.to_json(), src);
    EXPECT_EQ(dsapi::ModelListResponse::from_json(src).to_json(), src);
}

TEST(ModelList, converts_response_via_json_adl) {
    const json src = {{"object", "list"}, {"data", json::array()}};

    auto response = src.get<dsapi::ModelListResponse>();
    const json serialized = response;

    EXPECT_EQ(response.object(), "list");
    EXPECT_TRUE(response.data().empty());
    EXPECT_EQ(serialized, src);
}

TEST(ModelList, missing_metadata_resets_previous_values) {
    const json src = {
        {"id", "example-model"}, {"object", "model"}, {"owned_by", "example"}};
    dsapi::ModelMeta model;
    model.name = "Old Name";
    model.context_window = 123;
    model.effort.default_level = "high";
    model.api_capabilities.anthropic_messages.emplace();

    src.get_to(model);

    EXPECT_EQ(model.context_window, dsapi::missing_value<int64_t>());
    EXPECT_TRUE(model.effort.default_level.empty());
    EXPECT_FALSE(model.api_capabilities.anthropic_messages.has_value());
    EXPECT_EQ(json(model), src);
}

TEST(ModelList, rejects_missing_required_field_and_wrong_nested_type) {
    json src = {{"id", "example-model"}, {"object", "model"}};
    EXPECT_THROW(src.get<dsapi::ModelMeta>(), json::out_of_range);
    src["owned_by"] = "example";
    src["api_capabilities"] = {{"anthropic_messages", json::array()}};
    EXPECT_THROW(src.get<dsapi::ModelMeta>(), json::type_error);
}
}  // namespace
