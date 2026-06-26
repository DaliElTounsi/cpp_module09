#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>

class PmergeMe
{
public:
    PmergeMe();
    PmergeMe(const PmergeMe& copy);
    PmergeMe& operator=(const PmergeMe& copy);
    ~PmergeMe();

    void run(int ac, char **av);
   

private:
    std::vector<int> _vectorInput;
    std::deque<int> _dequeInput;

    void parseArguments(int ac, char **av);
    void printBefore() const;
    void debugSplitVector() const;


};
#endif
