#include "ecosim/cli.hpp"

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <system_error>

namespace ecosim
{
namespace
{
std::optional<std::uint64_t> parse_u64(std::string_view str)
{
    const auto* const end = std::to_address(str.end());

    std::uint64_t value = 0;
    const auto [ptr, ec] = std::from_chars(std::to_address(str.begin()), end, value);

    if (ec != std::errc() || ptr != end)
    {
        return std::nullopt;
    }

    return value;
}
} // namespace

ParseResult parse_args(std::span<const std::string_view> args)
{
    ParseResult result;

    for (std::size_t i = 0; i < args.size(); i++)
    {
        const auto& arg = args[i]; // Get the current argument

        if (arg == "--help" || arg == "-h")
        {
            result.options.showHelp = true;
            return result;
        }
        else if (arg == "--ticks" || arg == "-t")
        {
            if (i + 1 >= args.size())
            {
                result.errorMessage = "Missing value for --ticks argument";
                return result;
            }

            if (const auto value = parse_u64(args[++i])) // next argument is value
            {
                result.options.ticks = value.value();
            }
            else
            {
                result.errorMessage = "Invalid value for --ticks argument: " + std::string(args[i]);
                return result;
            }
        }
        else if (arg == "--seed" || arg == "-s")
        {
            if (i + 1 >= args.size())
            {
                result.errorMessage = "Missing value for --seed argument";
                return result;
            }

            if (const auto value = parse_u64(args[++i])) // next argument is value
            {
                result.options.seed = value.value();
            }
            else
            {
                result.errorMessage = "Invalid value for --seed argument: " + std::string(args[i]);
                return result;
            }
        }
        else
        {
            result.errorMessage = "Unknown argument: " + std::string(args[i]);
            return result;
        }
    }

    return result;
}

} // namespace ecosim
