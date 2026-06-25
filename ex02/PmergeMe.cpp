#include <iostream>
#include <cctype>
#include <sstream>
#include <vector>
#include <deque>
#include <climits>
#include <string>

#include "PmergeMe.hpp"

PmergeMe::PmergeMe()
{

}
PmergeMe::PmergeMe(const PmergeMe& copy)
{
    *this = copy;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& copy)
{
    if (this != &copy)
    {
        this->_dequeInput = copy._dequeInput;
        this->_vectorInput = copy._vectorInput;
    }
    return *this;
}
PmergeMe::~PmergeMe() {}


void run(int ac, char **av);
void PmergeMe::parseArguments(int ac, char **av)
{
    if (ac < 2)
    {
        std::cerr << "Error" << std::endl;
        return ;
    }
    int i = 1;
    
    while (i < ac)
    {
        std::string arg;
        arg = av[i];

        if (arg.empty())
        {
            std::cerr << "Error" << std::endl;
            return ;
        }

        std::string::size_type j = 0;
        while (j < arg.size())
        {
            if (!std::isdigit(arg[j]))
            {
                std::cerr << "Error" << std::endl;
                return 1;
            }
            j++;
        }

        
        long argValue;
        std::stringstream fluValue(arg);
       
        fluValue >> argValue;

         if (fluValue.fail())
        {
            std::cerr << "Error" << std::endl;
            return ;
        }

        if (argValue > INT_MAX)
        {
            std::cerr << "Error" << std::endl;
            return ;
        }

        if (argValue <= 0)
        {
            std::cerr << "Error" << std::endl;
            return ;
        }


        _vectorInput.push_back(static_cast<int>(argValue));
        _dequeInput.push_back(static_cast<int>(argValue));
        i++;
    }
}
void PmergeMe::printBefore() const
{
    std::vector<int> mainChain;
    std::vector<int> pending;
    int oddValue = 0;
    bool hasOdd = false;
    std::vector<int>::iterator it_mainChain;
    std::vector<int>::iterator it_pending;

    std::cout << "------------maiChain--------------" << std::endl;
    for (it_mainChain = mainChain.begin(); it_mainChain != mainChain.end(); ++it_mainChain)
    {
        std::cout << *it_mainChain;
        if (it_mainChain + 1 != mainChain.end())
            std::cout << " ";
    }
    std::cout << std::endl;

    std::cout << "------------pendig--------------" << std::endl;
    for (it_pending = pending.begin(); it_pending != pending.end(); ++it_pending)
    {
        std::cout << *it_pending;
        if (it_pending + 1 != pending.end())
            std::cout << " ";
    }
    std::cout << std::endl;

    std::cout << "------------oddValue--------------" << std::endl;
    if (hasOdd)
        std::cout << oddValue << std::endl;
    std::vector<int>::iterator it_vector;
    std::cout << "---------------Before------------------------: " << std::endl;
    for (it_vector = _vectorInput.begin(); it_vector != _vectorInput.end(); ++it_vector)
    {
        std::cout << *it_vector;
        if (it_vector + 1 != _vectorInput.end())
            std::cout << " ";
    }
    std::cout << std::endl;
}
void PmergeMe::debugSplitVector() const
{
    std::vector<int> mainChain;
    std::vector<int> pending;
    int oddValue = 0;
    bool hasOdd = false;
    int first, second;
    std::vector<int>::size_type k = 0;
    while (k + 1 < _vectorInput.size())
    {
        first = _vectorInput[k];
        second = _vectorInput[k + 1];
        if (first > second)
        {
            mainChain.push_back(first);
            pending.push_back(second);
        }
        else
        {
            mainChain.push_back(second);
            pending.push_back(first); 
        }
        k = k + 2;
    }
    if (k < _vectorInput.size())
    {
        hasOdd = true;
        oddValue =_vectorInput[k];
    }
}