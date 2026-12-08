#include "dsapi/detail/json_model.hpp"

#include <gtest/gtest.h>

namespace {
using dsapi::FieldSchema;
using dsapi::JsonModel;
using dsapi::Schema;
using dsapi::TextMode;

struct NestedModel : JsonModel<NestedModel> {
    static const std::vector<FieldSchema>& schema() {
        static const std::vector<FieldSchema> fields{
            {"request",
             {},
             true,
             "object",
             false,
             {{"id", {}, true, "string", true, {}, "required id"},
              {"options",
               {},
               false,
               "object",
               false,
               {{"enabled", {}, false, "bool", true, {}, "flag"}},
               ""}},
             "root"},
            {"status", {}, true, "string", false, {}, ""},
        };
        return fields;
    }
};

struct EmptyModel : JsonModel<EmptyModel> {
    static const std::vector<FieldSchema>& schema() {
        static const std::vector<FieldSchema> fields;
        return fields;
    }
};

struct MarkdownModel : JsonModel<MarkdownModel> {
    static const std::vector<FieldSchema>& schema() {
        static const std::vector<FieldSchema> fields{
            {"value", {}, true, "string|integer", false, {},
             "a\\b|c\r\nnext\nline\rlast"},
        };
        return fields;
    }
};

struct SchemaOnlyModel {
    static const std::vector<FieldSchema>& schema();
};

template <typename Model>
concept SupportsSchema = requires { typename Schema<Model>; };

static_assert(SupportsSchema<NestedModel>);
static_assert(!SupportsSchema<SchemaOnlyModel>);

TEST(SchemaText, list_is_default_and_flattens_nested_fields) {
    const Schema<NestedModel> schema;
    const auto expected =
        "| request | object | yes | no | id,options | root |\n"
        "| request.id | string | yes | yes |  | required id |\n"
        "| request.options | object | no | no | enabled |  |\n"
        "| request.options.enabled | bool | no | yes |  | flag |\n"
        "| status | string | yes | no |  |  |\n";

    EXPECT_EQ(schema.as_text(), expected);
    EXPECT_EQ(schema.as_text(TextMode::list), expected);
}

TEST(SchemaText, table_pads_each_column_to_the_widest_cell) {
    const Schema<NestedModel> schema;
    EXPECT_EQ(
        schema.as_text(TextMode::table),
        R"(+-------------------------+--------+----------+----------+-------------+-------------+
| path                    | types  | required | nullable | constraints | description |
+-------------------------+--------+----------+----------+-------------+-------------+
| request                 | object | yes      | no       | id,options  | root        |
| request.id              | string | yes      | yes      |             | required id |
| request.options         | object | no       | no       | enabled     |             |
| request.options.enabled | bool   | no       | yes      |             | flag        |
| status                  | string | yes      | no       |             |             |
+-------------------------+--------+----------+----------+-------------+-------------+
)");
}

TEST(SchemaText, markdown_uses_a_header_and_unpadded_rows) {
    const Schema<NestedModel> schema;
    EXPECT_EQ(schema.as_text(TextMode::markdown),
              "| path | types | required | nullable | constraints | description |\n"
              "|---|---|---|---|---|---|\n"
              "| request | object | yes | no | id,options | root |\n"
              "| request.id | string | yes | yes |  | required id |\n"
              "| request.options | object | no | no | enabled |  |\n"
              "| request.options.enabled | bool | no | yes |  | flag |\n"
              "| status | string | yes | no |  |  |\n");
}

TEST(SchemaText, markdown_keeps_pipes_and_line_breaks_inside_cells) {
    const Schema<MarkdownModel> schema;
    EXPECT_EQ(schema.as_text(TextMode::markdown),
              "| path | types | required | nullable | constraints | description |\n"
              "|---|---|---|---|---|---|\n"
              "| value | string\\|integer | yes | no |  | "
              "a\\\\b\\|c<br>next<br>line<br>last |\n");
}

TEST(SchemaText, empty_schema_only_emits_headers_in_table_modes) {
    const Schema<EmptyModel> schema;
    EXPECT_TRUE(schema.as_text().empty());
    EXPECT_EQ(schema.as_text(TextMode::table),
              "+------+-------+----------+----------+-------------+-------------+\n"
              "| path | types | required | nullable | constraints | description |\n"
              "+------+-------+----------+----------+-------------+-------------+\n");
    EXPECT_EQ(schema.as_text(TextMode::markdown),
              "| path | types | required | nullable | constraints | description |\n"
              "|---|---|---|---|---|---|\n");
}
}  // namespace
