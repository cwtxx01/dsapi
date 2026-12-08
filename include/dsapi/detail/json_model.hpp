#ifndef DSAPI_DETAIL_JSON_MODEL_HPP__
#define DSAPI_DETAIL_JSON_MODEL_HPP__

#include "common.hpp"

namespace dsapi {

// Opt<T> means a field may be absent; Nullable<T> means it may be JSON null.
// Combine them as Opt<Nullable<T>> when both possibilities are meaningful.
template <typename T>
struct Nullable {
    Opt<T> value;

    Nullable() = default;
    Nullable(std::nullptr_t) {}
    Nullable(T v) : value(std::move(v)) {}

    friend void from_json(const Json& src, Nullable& dst) {
        if (src.is_null()) {
            dst.value.reset();
        } else {
            dst.value = src.template get<T>();
        }
    }

    friend void to_json(Json& dst, const Nullable& src) {
        dst = src.value ? Json(*src.value) : Json(nullptr);
    }
};

struct FieldSchema;

struct ValueSchema {
    std::string_view types;
    std::string description;
    std::vector<FieldSchema> properties;
    std::vector<ValueSchema> items;
    Opt<int64_t> min_items;
    Opt<int64_t> max_items;
    bool nullable;
};

struct FieldSchema {
    inline static constexpr size_t FIELD_SIZE = 6;
    inline static constexpr char DELIM = ',';

    std::string_view name;
    ValueSchema value;
    bool required;
    std::string_view types;
    bool nullable;
    std::vector<FieldSchema> elements;
    std::string extra;

    std::array<std::string, FIELD_SIZE> to_fields() const {
        return std::array<std::string, FIELD_SIZE>{
            std::string(name),
            std::string(types),
            required ? "true" : "false",
            nullable ? "true" : "false",
            [this]() {
                std::string elements_str;
                for (const auto& elem : elements) {
                    if (elements_str.empty()) {
                        elements_str.append(elem.name);
                    } else {
                        elements_str.append(1, DELIM).append(elem.name);
                    }
                }
                return elements_str;
            }(),
            extra};
    }
};

template <typename T>
struct JsonModel {
    using derived_type = T;

    // Unmodeled extension fields survive a round trip. Modeled fields take
    // precedence.
    Json extra = Json::object();

    static const std::vector<FieldSchema>& schema() {
        return derived_type::schema();
    }

    Json to_json() const { return static_cast<const T&>(*this); }

    static derived_type from_json(const Json& src) {
        return src.get<derived_type>();
    }
};

template <typename Model>
concept JsonModelLike =
    std::is_base_of_v<JsonModel<std::decay_t<Model>>, std::decay_t<Model>>;

enum class TextMode { list, table, markdown };

template <JsonModelLike Model>
class Schema {
    template <typename T>
    using Columns = std::array<T, FieldSchema::FIELD_SIZE>;

    inline static constexpr Columns<std::string_view> HEADERS{
        "path", "types", "required", "nullable", "constraints", "description"};

    static void collect_rows(const FieldSchema& description,
                             const std::string& prefix,
                             std::vector<Columns<std::string>>& table);

    static void append_markdown_cell(std::string_view field, std::string& text);

    template <typename Cell>
    static void append_row(TextMode mode, const Columns<Cell>& row,
                           const Columns<size_t>& widths, std::string& text);

    static std::string make_border(const Columns<size_t>& widths);

public:
    const std::vector<FieldSchema>& as_fields() const;

    std::string as_text(TextMode mode = TextMode::list) const;

    nlohmann::json as_json() const;
};

template <JsonModelLike Model>
inline void Schema<Model>::collect_rows(
    const FieldSchema& description, const std::string& prefix,
    std::vector<Columns<std::string>>& table) {
    auto row = description.to_fields();
    if (!prefix.empty()) {
        row[0] = prefix + "." + row[0];
    }
    const auto path = description.elements.empty() ? std::string{} : row[0];
    table.push_back(std::move(row));

    for (const auto& child : description.elements) {
        collect_rows(child, path, table);
    }
}

template <JsonModelLike Model>
inline void Schema<Model>::append_markdown_cell(std::string_view field,
                                                std::string& text) {
    for (size_t i = 0; i < field.size(); ++i) {
        const auto ch = field[i];
        if (ch == '\r' || ch == '\n') {
            if (ch == '\r' && i + 1 < field.size() && field[i + 1] == '\n') {
                ++i;
            }
            text.append("<br>");
        } else {
            if (ch == '|' || ch == '\\') {
                text.push_back('\\');
            }
            text.push_back(ch);
        }
    }
}

template <JsonModelLike Model>
template <typename Cell>
inline void Schema<Model>::append_row(TextMode mode, const Columns<Cell>& row,
                                      const Columns<size_t>& widths,
                                      std::string& text) {
    for (size_t i = 0; i < row.size(); ++i) {
        text.append("| ");
        if (mode == TextMode::markdown) {
            append_markdown_cell(row[i], text);
        } else {
            text.append(row[i]);
            if (mode == TextMode::table) {
                text.append(widths[i] - row[i].size(), ' ');
            }
        }
        text.push_back(' ');
    }
    text.append("|\n");
}

template <JsonModelLike Model>
inline std::string Schema<Model>::make_border(const Columns<size_t>& widths) {
    std::string border{"+"};
    for (const auto width : widths) {
        border.append(width + 2, '-').push_back('+');
    }
    border.push_back('\n');
    return border;
}

template <JsonModelLike Model>
inline const std::vector<FieldSchema>& Schema<Model>::as_fields() const {
    return JsonModel<Model>::schema();
}
template <JsonModelLike Model>
inline std::string Schema<Model>::as_text(TextMode mode) const {
    std::vector<Columns<std::string>> table;
    for (const auto& description : as_fields()) {
        collect_rows(description, "", table);
    }

    Columns<size_t> widths{};
    std::string border;
    std::string result;
    if (mode == TextMode::table) {
        for (size_t i = 0; i < HEADERS.size(); ++i) {
            widths[i] = HEADERS[i].size();
        }
        for (const auto& row : table) {
            for (size_t i = 0; i < row.size(); ++i) {
                const auto width = row[i].size();
                if (width > widths[i]) {
                    widths[i] = width;
                }
            }
        }
        border = make_border(widths);
        result.append(border);
        append_row(mode, HEADERS, widths, result);
        result.append(border);
    } else if (mode == TextMode::markdown) {
        append_row(mode, HEADERS, widths, result);
        for (size_t i = 0; i < HEADERS.size(); ++i) {
            result.append("|---");
        }
        result.append("|\n");
    }

    for (const auto& row : table) {
        append_row(mode, row, widths, result);
    }

    if (mode == TextMode::table && !table.empty()) {
        result.append(border);
    }

    return result;
}
template <JsonModelLike Model>
inline nlohmann::json Schema<Model>::as_json() const {
    return {};
}
}  // namespace dsapi

#endif  // DSAPI_DETAIL_JSON_MODEL_HPP__
