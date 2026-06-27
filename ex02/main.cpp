#include <iostream>
#include <exception>
#include "PmergeMe.hpp"


int main(int ac, char **av)
{

    try
    {
        PmergeMe vect;
        vect.run(ac, av);
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}