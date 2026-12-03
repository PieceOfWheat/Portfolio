#include "ecosim/cli.hpp"

#include <array>
#include <catch2/catch_test_macros.hpp>
#include <string_view>

TEST_CASE("parses --seed and --ticks")
{
    constexpr std::array<std::string_view, 4> args{"--seed", "7", "--ticks", "500"};
    const auto result = ecosim::parse_args(args);
    REQUIRE(result.errorMessage.empty());
    REQUIRE(result.options.seed == 7);
    REQUIRE(result.options.ticks == 500);
}

TEST_CASE("unknown flag is an error")
{
    constexpr std::array<std::string_view, 1> args{"--bogus"};
    const auto result = ecosim::parse_args(args);
    REQUIRE_FALSE(result.errorMessage.empty());
}
