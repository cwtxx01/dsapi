#include "dsapi/detail/json_model.hpp"

#include <gtest/gtest.h>

namespace {
using dsapi::FieldDescription;
using dsapi::JsonModel;
using dsapi::Schema;
using dsapi::TextMode;

struct NestedModel : JsonModel<NestedModel> {
    static const std::vector<FieldDescription>& schema() {
        static const std::vector<FieldDescription> fields{
            {"request",
             "object",
             false,
             false,
             {{"id", "string", false, true, {}, "required id"},
              {"options",
               "object",
               true,
               false,
               {{"enabled", "bool", true, true, {}, "flag"}},
               ""}},
             "root"},
            {"status", "string", false, false, {}, ""},
        };
        return fields;
    }
};

struct EmptyModel : JsonModel<EmptyModel> {
    static const std::vector<FieldDescription>& schema() {
        static const std::vector<FieldDescription> fields;
        return fields;
    }
};

struct MarkdownModel : JsonModel<MarkdownModel> {
    static const std::vector<FieldDescription>& schema() {
        static const std::vector<FieldDescription> fields{
            {"value",
             "string|integer",
             false,
             false,
             {},
             "a\\b|c\r\nnext\nline\rlast"},
        };
        return fields;
    }
};

struct SchemaOnlyModel {
    static const std::vector<FieldDescription>& schema();
};

template <typename Model>
concept SupportsSchema = requires { typename Schema<Model>; };

static_assert(SupportsSchema<NestedModel>);
static_assert(!SupportsSchema<SchemaOnlyModel>);

TEST(SchemaText, list_is_default_and_flattens_nested_fields) {
    const Schema<NestedModel> schema;
    const auto expected =
        "| request | object | false | false | id,options | root |\n"
        "| request.id | string | false | true |  | required id |\n"
        "| request.options | object | true | false | enabled |  |\n"
        "| request.options.enabled | bool | true | true |  | flag |\n"
        "| status | string | false | false |  |  |\n";

    EXPECT_EQ(schema.as_text(), expected);
    EXPECT_EQ(schema.as_text(TextMode::list), expected);
}

TEST(SchemaText, table_pads_each_column_to_the_widest_cell) {
    const Schema<NestedModel> schema;
    EXPECT_EQ(
        schema.as_text(TextMode::table),
        R"(+-------------------------+--------+----------+----------+------------+-------------+
| field                   | types  | optional | nullable | elements   | extra       |
+-------------------------+--------+----------+----------+------------+-------------+
| request                 | object | false    | false    | id,options | root        |
| request.id              | string | false    | true     |            | required id |
| request.options         | object | true     | false    | enabled    |             |
| request.options.enabled | bool   | true     | true     |            | flag        |
| status                  | string | false    | false    |            |             |
+-------------------------+--------+----------+----------+------------+-------------+
)");
}

TEST(SchemaText, markdown_uses_a_header_and_unpadded_rows) {
    const Schema<NestedModel> schema;
    EXPECT_EQ(schema.as_text(TextMode::markdown),
              "| field | types | optional | nullable | elements | extra |\n"
              "|---|---|---|---|---|---|\n"
              "| request | object | false | false | id,options | root |\n"
              "| request.id | string | false | true |  | required id |\n"
              "| request.options | object | true | false | enabled |  |\n"
              "| request.options.enabled | bool | true | true |  | flag |\n"
              "| status | string | false | false |  |  |\n");
}

TEST(SchemaText, markdown_keeps_pipes_and_line_breaks_inside_cells) {
    const Schema<MarkdownModel> schema;
    EXPECT_EQ(schema.as_text(TextMode::markdown),
              "| field | types | optional | nullable | elements | extra |\n"
              "|---|---|---|---|---|---|\n"
              "| value | string\\|integer | false | false |  | "
              "a\\\\b\\|c<br>next<br>line<br>last |\n");
}

TEST(SchemaText, empty_schema_only_emits_headers_in_table_modes) {
    const Schema<EmptyModel> schema;
    EXPECT_TRUE(schema.as_text().empty());
    EXPECT_EQ(schema.as_text(TextMode::table),
              "+-------+-------+----------+----------+----------+-------+\n"
              "| field | types | optional | nullable | elements | extra |\n"
              "+-------+-------+----------+----------+----------+-------+\n");
    EXPECT_EQ(schema.as_text(TextMode::markdown),
              "| field | types | optional | nullable | elements | extra |\n"
              "|---|---|---|---|---|---|\n");
}
}  // namespace
