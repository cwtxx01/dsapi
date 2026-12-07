/******************************************
 * @file        common.hpp
 * @brief
 * @author      cwtxx
 * @date        26-12-04
 ******************************************/
#ifndef DSAPI_COMMON_HPP__
#define DSAPI_COMMON_HPP__

#include <cstdint>
#include <limits>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>

namespace dsapi {
using Json = nlohmann::json;

enum class HttpMethod { get, post, del };

inline constexpr char DEEPSEEK_API_URL[] = "https://api.deepseek.com";

template <typename T>
using Opt = std::optional<T>;

inline std::pair<std::string, std::string> make_auth(std::string_view api_key) {
    return std::make_pair("Authorization",
                          std::string("Bearer ").append(api_key));
}

template <typename T>
constexpr std::decay_t<T> missing_value() {
    using Type = std::decay_t<T>;
    if constexpr (std::is_same_v<Type, int64_t>) {
        return std::numeric_limits<int64_t>::min();
    } else if constexpr (std::is_same_v<Type, double>) {
        return std::numeric_limits<double>::infinity();
    } else {
        return Type{};
    }
}

struct FieldDescription {
    inline static constexpr size_t FIELD_SIZE = 6;
    inline static constexpr char DELIM = ',';

    std::string_view name;
    std::string_view types;
    bool optional;
    bool nullable;
    std::vector<FieldDescription> elements;
    std::string extra;

    std::array<std::string, FIELD_SIZE> to_fields() const {
        return std::array<std::string, FIELD_SIZE>{
            std::string(name),
            std::string(types),
            optional ? "true" : "false",
            nullable ? "true" : "false",
            [this]() {
                std::string elements_str;
                for (const auto& elem : elements) {
                    if (elements_str.empty()) {
                        elements_str.append(elem.name);
                    } else {
                        elements_str.append(",").append(elem.name);
                    }
                }
                return elements_str;
            }(),
            extra};
    }
};

enum class TextMode { list, table, markdown };

template <typename Model>
class Schema {
    void collect_rows(
        const FieldDescription& description, const std::string& prefix,
        std::vector<std::array<std::string, FieldDescription::FIELD_SIZE>>&
            table) {
        auto row = description.to_fields();
        if (!prefix.empty()) {
            row[0] = prefix + "." + row[0];
        }
        table.push_back(std::move(row));

        for (const auto& child : description.elements) {
            collect_rows(child, row[0], table);
        }
    }

public:
    const std::vector<FieldDescription>& as_fields() const {
        return Model::schema();
    }

    std::string as_text(TextMode mode = TextMode::list) const {
        static std::array<std::string_view, FieldDescription::FIELD_SIZE>
            headers{"field name", "types",    "optional",
                    "nullable",   "elements", "extra"};

        std::vector<std::array<std::string, FieldDescription::FIELD_SIZE>>
            table;
        for (const auto& description : as_fields()) {
            collect_rows(description, "", table);
        }

        if (mode == TextMode::table) {
        }
    }

    nlohmann::json as_json() const {}
};

}  // namespace dsapi

#endif  // DSAPI_COMMON_HPP__