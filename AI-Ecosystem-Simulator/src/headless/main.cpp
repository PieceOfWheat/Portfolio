#include "ecosim/version.hpp"
#include <cstdio>
#include <exception>
#include <iostream>


int main()
{
    try
    {
        std::cout << "Ecosystem Simulator (headless) v" << ecosim::version() << '\n';
    }
    catch (const std::exception& e)
    {
        std::fputs(e.what(), stderr); // C stdio: doesn't throw
        return 1;
    }
    catch (...) // anything not derived from std::exception
    {
        return 1;
    }
    return 0;
}
