#include "dsapi/balance.hpp"

#include "detail/pimpl_model.hpp"

namespace dsapi {
DSAPI_JSON(BalanceInfo, DSAPI_FIELD(currency), DSAPI_FIELD(total_balance),
           DSAPI_FIELD(granted_balance), DSAPI_FIELD(topped_up_balance))

namespace detail {
class BalanceResponse {
public:
    bool is_available = false;
    std::vector<BalanceInfo> balance_infos;
};

DSAPI_JSON(BalanceResponse, DSAPI_FIELD(is_available),
           DSAPI_FIELD(balance_infos))
}  // namespace detail

DSAPI_PIMPL_JSON(BalanceResponse)
DSAPI_PIMPL_VALUE(BalanceResponse, bool, is_available)
DSAPI_PIMPL_GET(BalanceResponse, std::vector<BalanceInfo>, balance_infos)

const BalanceInfo& BalanceResponse::balance_infos(size_t idx) const {
    return balance_infos().at(idx);
}

size_t BalanceResponse::size() const { return balance_infos().size(); }
}  // namespace dsapi
