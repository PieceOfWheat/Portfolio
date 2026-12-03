#include "ecosim/simulation.hpp"

#include <cstdint>

namespace ecosim
{
namespace
{
constexpr std::uint64_t defaultStream = 54;
} // namespace

Simulation::Simulation(std::uint64_t seed) : rng_{seed, defaultStream}
{
}

void Simulation::step()
{
    // TODO: implementation will change once world exists.

    // Advance the RNG state
    rng_.next_u32();
    // Advance the simulation tick
    ++tick_;
}

std::uint64_t Simulation::tick() const noexcept
{
    return tick_;
}

std::uint64_t Simulation::check_sum() const noexcept
{
}
} // namespace ecosim
