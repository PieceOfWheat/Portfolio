#include <iostream>

#include "ecosim/version.hpp"

int main()
{
    std::cout << "Ecosystem Simulator (headless) v" << ecosim::version() << '\n';
    return 0;
}
