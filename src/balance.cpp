#include "dsapi/balance.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi {
DSAPI_JSON(BalanceInfo, DSAPI_FIELD(currency), DSAPI_FIELD(total_balance),
           DSAPI_FIELD(granted_balance), DSAPI_FIELD(topped_up_balance))

namespace detail {
class BalanceResponse {
public:
    bool is_available = false;
    std::vector<BalanceInfo> info;
};

DSAPI_JSON(BalanceResponse, DSAPI_FIELD(is_available),
           DSAPI_NAMED_FIELD(K_BALANCE_INFOS, info))
}  // namespace detail

DSAPI_PIMPL_JSON(BalanceResponse)
DSAPI_PIMPL_VALUE(BalanceResponse, bool, is_available)
DSAPI_PIMPL_GET(BalanceResponse, std::vector<BalanceInfo>, info)

const BalanceInfo& BalanceResponse::info(size_t idx) const {
    return info().at(idx);
}

size_t BalanceResponse::size() const { return info().size(); }
}  // namespace dsapi
