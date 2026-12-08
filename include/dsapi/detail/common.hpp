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

// A binary string owns the complete file, including any embedded NUL bytes.
struct UploadFile {
    std::string filename;
    std::string content_type;
    std::string bytes;
};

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

class Literal {
    std::string_view literal_;

public:
    explicit Literal(std::string_view key) : literal_(from(key)) {}

    operator std::string_view() const noexcept { return literal_; }

    static std::string_view from(std::string_view);
};

}  // namespace dsapi

#endif  // DSAPI_COMMON_HPP__