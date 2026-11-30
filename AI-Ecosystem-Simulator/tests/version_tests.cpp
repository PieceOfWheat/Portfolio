#include <catch2/catch_test_macros.hpp>

#include "ecosim/version.hpp"

TEST_CASE("version string is not empty")
{
    REQUIRE_FALSE(ecosim::version().empty());
}
