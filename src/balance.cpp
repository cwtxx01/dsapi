#include "dsapi/balance.hpp"

#include "dsapi/detail/pimpl.tpp"

namespace dsapi {
namespace detail {
class BalanceResponse {
    bool is_available_ = false;
    std::vector<BalanceInfo> infos_;

public:
    BalanceResponse() = default;

    explicit BalanceResponse(const nlohmann::json& j)
        : is_available_(j.at(K_IS_AVAILABLE).get<bool>()),
          infos_(j.at(K_BALANCE_INFOS).get<std::vector<BalanceInfo>>()) {}

    bool is_available() const { return is_available_; }

    const std::vector<BalanceInfo>& info() const { return infos_; }
};
}  // namespace detail

template class Pimpl<detail::BalanceResponse>;

void from_json(const nlohmann::json& src, BalanceInfo& dst) {
    dst = {src.at(K_CURRENCY).get<std::string>(),
           src.at(K_TOTAL_BALANCE).get<std::string>(),
           src.at(K_GRANTED_BALANCE).get<std::string>(),
           src.at(K_TOPPED_UP_BALANCE).get<std::string>()};
}

void to_json(nlohmann::json& dst, const BalanceInfo& src) {
    dst = {{K_CURRENCY, src.currency},
           {K_TOTAL_BALANCE, src.total_balance},
           {K_GRANTED_BALANCE, src.granted_balance},
           {K_TOPPED_UP_BALANCE, src.topped_up_balance}};
}

BalanceResponse::BalanceResponse() = default;

BalanceResponse::BalanceResponse(const nlohmann::json& j) : Pimpl(j) {}

bool BalanceResponse::is_available() const { return impl().is_available(); }

const std::vector<BalanceInfo>& BalanceResponse::info() const {
    return impl().info();
}

const BalanceInfo& BalanceResponse::info(size_t idx) const {
    return impl().info().at(idx);
}

size_t BalanceResponse::size() const { return impl().info().size(); }

nlohmann::json BalanceResponse::to_json() const {
    return {{K_IS_AVAILABLE, is_available()}, {K_BALANCE_INFOS, info()}};
}

void from_json(const nlohmann::json& src, BalanceResponse& dst) {
    dst.impl() = detail::BalanceResponse(src);
}

void to_json(nlohmann::json& dst, const BalanceResponse& src) {
    dst = src.to_json();
}
}  // namespace dsapi