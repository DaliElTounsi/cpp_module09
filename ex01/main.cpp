#include <iostream>
#include "RPN.hpp"
#include <exception>

int main (int ac, char **av)
{
    if (ac != 2)
    {
        std::cerr << "Error" << std::endl;
        return 1;
    }
        
    try
    {
        RPN stack;
        std::cout << stack.evaluate(av[1]) << std::endl; 
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}