#include "ecosim/cli.hpp"
#include "ecosim/simulation.hpp"

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <exception>
#include <iostream>
#include <ratio> //std::milli
#include <span>
#include <string_view>
#include <vector>

// Private variables
namespace
{
constexpr std::string_view usageText = "Usage: ecosim_headless [--seed N] [--ticks N] [--help]\n";
} // namespace

int main(int argc, char* argv[])
{
    try
    {
        // Bundle arguments
        const std::span<char*> raw(argv, static_cast<std::size_t>(argc));
        const auto rest = raw.empty() ? raw : raw.subspan(1);               // drop the program name
        const std::vector<std::string_view> args(rest.begin(), rest.end()); // store args
        const auto result = ecosim::parse_args(args);                       // create parse object

        // Expected error handling
        if (!result.errorMessage.empty())
        {
            std::cerr << "error: " << result.errorMessage << '\n' << usageText;
            return 2;
        }
        if (result.options.showHelp)
        {
            std::cout << usageText;
            return 0;
        }

        // No errors so start simulation
        ecosim::Simulation sim(result.options.seed);
        const auto start = std::chrono::steady_clock::now();

        // Timestep loop
        for (std::uint64_t i = 0; i < result.options.ticks; ++i)
        {
            sim.step();
        }

        // End simulation
        const auto elapsed = std::chrono::steady_clock::now() - start;
        const double ms = std::chrono::duration<double, std::milli>(elapsed).count();
        std::cout << "seed=" << result.options.seed << " ticks=" << result.options.ticks
                  << " elapsed_ms=" << ms << " last_sim_tick=" << sim.tick() << "\n";
    }
    catch (const std::exception& e) // standard exceptions
    {
        std::fputs(e.what(), stderr);
        std::fputs("\n", stderr);
        return 1;
    }
    catch (...) // non-standard exceptions
    {
        std::fputs("Unknown error\n", stderr);
        return 1;
    }
    return 0;
}
