#include "ecosim/rng.hpp"
#include <array>
#include <catch2/catch_test_macros.hpp>
#include <cstdint>

TEST_CASE("same seed and stream gives consistent random numbers")
{
    ecosim::Rng rng1(42, 54);
    ecosim::Rng rng2(42, 54);

    for (int i = 0; i < 1000; ++i)
    {
        REQUIRE(rng1.next_u32() == rng2.next_u32());
    }
}

TEST_CASE("known answer for uniform_int(5, 5) should always return 5")
{
    ecosim::Rng rng(42, 54);
    for (int i = 0; i < 1000; ++i)
    {
        REQUIRE(rng.uniform_int(5, 5) == 5);
    }
}

TEST_CASE("overflow should not cause problems in uniform_int(min, max)")
{
    ecosim::Rng rng(42, 54);
    for (int i = 0; i < 1000; ++i)
    {
        const int32_t randomValue = rng.uniform_int(INT32_MIN, INT32_MAX);
        REQUIRE(randomValue >= INT32_MIN);
        REQUIRE(randomValue <= INT32_MAX);
    }
}

TEST_CASE("uniform_int should produce values within the specified range")
{
    ecosim::Rng rng(42, 54);
    const int32_t min = 1;
    const int32_t max = 6;

    for (int i = 0; i < 3000; ++i)
    {
        const int32_t randomValue = rng.uniform_int(min, max);
        REQUIRE(randomValue >= min);
        REQUIRE(randomValue <= max);
    }
}

TEST_CASE("uniform_float should produce values in the range [0, 1)")
{
    ecosim::Rng rng(42, 54);

    for (int i = 0; i < 3000; ++i)
    {
        const float randomValue = rng.uniform_float();
        REQUIRE(randomValue >= 0.0F);
        REQUIRE(randomValue < 1.0F);
    }
}

TEST_CASE("PCG32 matches ground truth of known reference with seed 42, stream 54")
{
    // PCG reference value (from pcg32-demo.c, seed 42, stream 54)
    constexpr std::array<std::uint32_t, 6> expected{
        0xa15c02b7U, 0x7b47f409U, 0xba1d3330U, 0x83d2f293U, 0xbfa4784bU, 0xcbed606eU,
    }; // safe because unsighned arithmetic wraps around on overflow.

    ecosim::Rng rng(42, 54);
    for (const std::uint32_t value : expected)
    {
        REQUIRE(rng.next_u32() == value);
    }
}
