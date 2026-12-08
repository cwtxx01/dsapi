#include "dsapi/detail/common.hpp"

#include <array>
#include <future>
#include <gtest/gtest.h>

namespace {
using dsapi::Literal;

TEST(Literal, accepts_strings_views_and_string_literals) {
    constexpr std::string_view input = "a literal long enough to be owned!";
    const auto key = input.substr(0, input.size() - 1);
    const Literal from_view(key);
    const Literal from_string{std::string(key)};
    const Literal from_literal("a literal long enough to be owned");

    const std::string_view interned = from_view;
    EXPECT_EQ(interned, key);
    EXPECT_NE(interned.data(), key.data());
    EXPECT_EQ(interned.data(), std::string_view(from_string).data());
    EXPECT_EQ(interned.data(), std::string_view(from_literal).data());
}

TEST(Literal, keeps_one_owned_copy_across_insertions) {
    const auto interned = Literal::from(std::string("stable literal"));
    for (int i = 0; i < 1024; ++i) {
        Literal::from("literal " + std::to_string(i));
    }

    EXPECT_EQ(interned, "stable literal");
    EXPECT_EQ(interned.data(), Literal::from("stable literal").data());
}

TEST(Literal, concurrent_calls_share_the_same_storage) {
    std::array<std::future<std::string_view>, 4> results;
    for (auto& result : results) {
        result = std::async(std::launch::async,
                            [] { return Literal::from("concurrent literal"); });
    }

    const auto interned = results.front().get();
    EXPECT_EQ(interned, "concurrent literal");
    for (auto it = results.begin() + 1; it != results.end(); ++it) {
        EXPECT_EQ(it->get().data(), interned.data());
    }
}
}  // namespace
