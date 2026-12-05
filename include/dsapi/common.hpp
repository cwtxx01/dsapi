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
#include <utility>

namespace dsapi {
enum class HttpMethod { get, post, del };

inline constexpr char DEEPSEEK_API_URL[] = "https://api.deepseek.com";

template <typename T>
using Opt = std::optional<T>;

std::pair<std::string, std::string> make_auth(std::string_view api_key);

template <typename T>
const T& missing_value() {
    using Type = std::decay_t<T>;
    if constexpr (std::is_same_v<Type, int64_t>) {
        static constexpr int64_t inst = std::numeric_limits<int64_t>::min();
        return inst;
    } else if constexpr (std::is_same_v<Type, std::string>) {
        static const std::string inst{};
        return inst;
    } else if constexpr (std::is_same_v<Type, nlohmann::json>) {
        static const nlohmann::json inst{};
        return inst;
    }
}
}  // namespace dsapi

#endif  // DSAPI_COMMON_HPP__