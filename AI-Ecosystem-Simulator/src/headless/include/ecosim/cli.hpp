/**
 * @file cli.hpp
 * @brief Command-line interface for the ecosim application, focused on parsing and handling user
 * inputs.
 */

#pragma once
#include <cstdint>
#include <span>
#include <string>
#include <string_view>

namespace ecosim
{
struct HeadlessOptions
{
    std::uint64_t seed = 42;    ///< Seed for random number generation
    std::uint64_t ticks = 1000; ///< Number of simulation ticks to run
    bool showHelp = false;      ///< Flag to indicate if help information should be displayed
};

struct ParseResult
{
    HeadlessOptions options;
    std::string errorMessage; ///< Error message if parsing fails
};

[[nodiscard]] ParseResult parse_args(std::span<const std::string_view> args);
} // namespace ecosim
