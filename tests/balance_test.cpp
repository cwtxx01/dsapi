#include "dsapi/balance.hpp"

#include <gtest/gtest.h>

namespace {
using nlohmann::json;

TEST(Balance, round_trips_balance_response) {
    const auto src = json::parse(R"({
        "is_available": true,
        "balance_infos": [{
            "currency": "CNY",
            "total_balance": "12.30",
            "granted_balance": "2.30",
            "topped_up_balance": "10.00"
        }]
    })");

    const dsapi::BalanceResponse response(src);
    EXPECT_TRUE(response.is_available());
    ASSERT_EQ(response.size(), 1u);
    EXPECT_EQ(response.balance_infos(0).total_balance, "12.30");
    EXPECT_EQ(response.to_json(), src);
    EXPECT_EQ(dsapi::BalanceResponse::from_json(src).to_json(), src);
    EXPECT_EQ(json(src.get<dsapi::BalanceResponse>()), src);
}

TEST(Balance, defaults_to_unavailable_with_empty_balance_infos) {
    const json src = {{"is_available", false}, {"balance_infos", json::array()}};
    const dsapi::BalanceResponse response;

    EXPECT_EQ(json(response), src);
    EXPECT_EQ(json(src.get<dsapi::BalanceResponse>()), src);
}
}  // namespace
