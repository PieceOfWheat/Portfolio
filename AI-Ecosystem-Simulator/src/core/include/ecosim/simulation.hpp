/**
 * @file simulation.hpp
 * @brief Defines the Simulation class.
 * @author Daniel van der Merwe
 */

#pragma once
#include "ecosim/rng.hpp"
#include <cstdint>

namespace ecosim
{

/**
 * @class Simulation
 * @brief A simple Simulation class.
 *
 * This class provides a way to run a simulation with a fixed time step. The simulation uses a
 * random number generator to introduce stochasticity.
 */
class Simulation
{
  public:
    /**
     * @brief Construct a new Simulation object.
     * @param seed The starting point for the rng.
     */
    explicit Simulation(std::uint64_t seed);

    /**
     * @brief Advance the simulation by one fixed tick.
     */
    void step();

    /**
     * @brief Summarised world state
     */
    [[nodiscard]] std::uint64_t check_sum() const noexcept;

    /**
     * @brief Get the current simulation tick.
     * @return The current simulation tick.
     */
    [[nodiscard]] std::uint64_t tick() const noexcept; // simple getter function.

    /**
     * @brief compare two Simulation objects for equality.
     * @param other The other Simulation object to compare with.
     * @return true if the objects are equal, false otherwise.
     */
    bool operator==(const Simulation&) const = default;

  private:
    Rng rng_;                ///< The random number generator used in the simulation.
    std::uint64_t tick_ = 0; ///< The current simulation tick.
};

} // namespace ecosim
