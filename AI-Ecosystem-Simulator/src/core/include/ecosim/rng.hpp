/**
 * @file rng.hpp
 * @brief Defines a simple Random Number Generator class using PSG32.
 * @author Daniel van der Merwe
 */

#pragma once
#include <atomic>
#include <cstdint>

namespace ecosim
{
/**
 * @class Rng
 * @brief A simple Random Number Generator class using PSG32.
 *
 * This class provides a way to generate pseudo-random numbers. Note the input is a seed and stream,
 * which are used to initialize the generator. The generator is based on the PSG32 algorithm. It is
 * important that the input types are fixed-width integers (std::uint64_t) to ensure consistent
 * behavior across different platforms.
 */
class Rng
{

  public:
    /**
     * @brief Construct a new Rng object.
     * @param seed The starting point for the rng.
     * @param stream The stream picks one of 2^63 independent sequences.
     */
    explicit Rng(std::uint64_t seed,
                 std::uint64_t stream); // use std::uint for fixed-width integer types

    /**
     * @brief Generate the 32-bit random number.
     * @return The next 32-bit random number.
     */
    std::uint32_t next_u32();

    /**
     * @brief Generate a uniform random integer in the range [min, max).
     * @param min The lower bound of the range (inclusive).
     * @param max The upper bound of the range (exclusive).
     * @return A uniform random integer in the specified range.
     */
    std::int32_t uniform_int(std::int32_t min, std::int32_t max);

    /**
     * @brief Generate a uniform random float in the range [0, 1).
     * @return A uniform random float between 0 and 1.
     */
    float uniform_float();

    bool operator==(const Rng& other) const = default; ///< compare two Rng objects for equality.

  private:
    std::uint64_t state_ = 0; ///< The internal state of the generator.
    std::uint64_t inc_ = 0;   ///< The increment value for the generator.
}; // class Rng
} // namespace ecosim
