#include "ecosim/simulation.hpp"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("same seed gives consistent world after 1000 ticks")
{
    ecosim::Simulation sim1(42);
    ecosim::Simulation sim2(42);

    for (int i = 0; i < 1000; ++i)
    {
        sim1.step();
        sim2.step();
    }

    REQUIRE(sim1 == sim2);
    REQUIRE(sim1.tick() == 1000);
}

TEST_CASE("new simulation starts at tick 0")
{
    const ecosim::Simulation sim(42);
    REQUIRE(sim.tick() == 0);
}

TEST_CASE("different seeds give different simulations")
{
    ecosim::Simulation sim1(42);
    ecosim::Simulation sim2(43);

    for (int i = 0; i < 1000; ++i)
    {
        sim1.step();
        sim2.step();
    }

    REQUIRE(sim1 != sim2);
}
