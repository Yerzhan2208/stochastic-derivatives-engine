#include <iostream>
#include <black_scholes.hpp>

int main()
{
    std::cout << black_scholes_call(100, 100, 0.05, 0.2, 1);
}