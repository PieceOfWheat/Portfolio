#include "ecosim/rng.hpp"

#include <bit>
#include <cassert>
#include <cstdint>

namespace ecosim
{
namespace
{
constexpr std::uint64_t pcgMultiplier = 6364136223846793005ULL;
} // namespace

// Implentation based on https : www.pcg-random.org/download.html
Rng::Rng(std::uint64_t seed, std::uint64_t stream) : inc_{(stream << 1U) | 1U} // Inc_ must be odd
{
    // Advance generator one step
    Rng::next_u32();

    // Initialize state
    this->state_ += seed;

    // Advance generator one step
    Rng::next_u32();
}

std::uint32_t Rng::next_u32()
{
    // Save current state in a local variable
    const std::uint64_t oldState = this->state_;

    // Advance state. Overflow is intended.
    this->state_ = (oldState * pcgMultiplier) + inc_;

    // Compute output function (XSH RR), uses old state for max ILP
    auto xorshifted = static_cast<std::uint32_t>(((oldState >> 18U) ^ oldState) >> 27U);
    const std::uint64_t rot = oldState >> 59U; // top 5 bits (number from 0 to 31)

    return std::rotr(xorshifted, static_cast<int>(rot));
}

std::int32_t Rng::uniform_int(std::int32_t min, std::int32_t max)
{
    // Checker
    assert(min <= max);

    // Get range of possible values
    const auto range = static_cast<std::uint64_t>(max) - static_cast<std::uint64_t>(min) + 1U;

    // If range is a full 32-bit, no rejection needed
    if (range == (std::uint64_t{1} << 32U))
    {
        return static_cast<std::int32_t>(Rng::next_u32());
    }

    // Fit range into 32 bits
    const auto range32 = static_cast<std::uint32_t>(range);
    // Compute how many low values to reject.
    const std::uint32_t threshold = (0U - range32) % range32;

    // Loop until random number is in the desired range
    while (true)
    {
        const auto r = Rng::next_u32();
        if (r >= threshold)
        {
            return static_cast<std::int32_t>(min + (r % range32));
        }
    }
}

float Rng::uniform_float()
{
    return static_cast<float>(Rng::next_u32() >> 8U) * 0x1.0p-24F; // 24 bits of precision
}
} // namespace ecosim
