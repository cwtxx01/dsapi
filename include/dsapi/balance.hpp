/******************************************
 *@file         balance.hpp
 *@brief
 *@date         26-12-05
 ******************************************/
#ifndef DSAPI_BALANCE_HPP__
#define DSAPI_BALANCE_HPP__

#include <vector>

#include "detail/common.hpp"
#include "detail/pimpl.hpp"

namespace dsapi {
inline constexpr HttpMethod BALANCE_METHOD = HttpMethod::get;
inline constexpr char BALANCE_PATH[] = "/user/balance";

inline constexpr char K_IS_AVAILABLE[] = "is_available";
inline constexpr char K_BALANCE_INFOS[] = "balance_infos";
inline constexpr char K_CURRENCY[] = "currency";
inline constexpr char K_TOTAL_BALANCE[] = "total_balance";
inline constexpr char K_GRANTED_BALANCE[] = "granted_balance";
inline constexpr char K_TOPPED_UP_BALANCE[] = "topped_up_balance";

namespace detail {
class BalanceResponse;
}

struct BalanceInfo {
    std::string currency;
    std::string total_balance;
    std::string granted_balance;
    std::string topped_up_balance;

    friend void from_json(const nlohmann::json& src, BalanceInfo& dst);

    friend void to_json(nlohmann::json& dst, const BalanceInfo& src);
};

struct BalanceResponse : private dsapi::detail::Pimpl<detail::BalanceResponse> {
    BalanceResponse();

    explicit BalanceResponse(const nlohmann::json& j);
    ~BalanceResponse();
    BalanceResponse(BalanceResponse&&) noexcept;
    BalanceResponse& operator=(BalanceResponse&&) noexcept;

    bool is_available() const;

    const std::vector<BalanceInfo>& info() const;

    const BalanceInfo& info(size_t idx) const;

    size_t size() const;

    nlohmann::json to_json() const;

    static BalanceResponse from_json(const nlohmann::json& src);

    friend void from_json(const nlohmann::json& src, BalanceResponse& dst);

    friend void to_json(nlohmann::json& dst, const BalanceResponse& src);
};
}  // namespace dsapi

#endif  // DSAPI_BALANCE_HPP__