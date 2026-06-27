#include <iostream>
#include <cctype>
#include <sstream>
#include <vector>
#include <deque>
#include <climits>
#include <string>
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <ctime>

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

PmergeMe::~PmergeMe()
{
}

void PmergeMe::run(int ac, char **av)
{
    std::vector<int> sortedVector;
    std::deque<int> sortedDeque;
    std::vector<int>::iterator it_vector;
    clock_t dataStart;
    clock_t dataEnd;
    double dataTime;
    double vectorTime;
    double dequeTime;
    double totalVectorTime;
    double totalDequeTime;
    
    dataStart = clock();
    /*Je vérifie que chaque argument est bien un nombre positif valide, puis je le
    transforme en int, et je le range dans mes deux conteneurs.*/
    parseArguments(ac, av);
    dataEnd = clock();
    dataTime = static_cast<double>(dataEnd - dataStart) / CLOCKS_PER_SEC * 1000000;

    
    /* J'affiche la séquence originale. */
    printBefore();

    dataStart = clock();
    /* Je stocke le résultat trié retourné par sortVector. */
    sortedVector = sortVector(_vectorInput);
    dataEnd = clock();
    vectorTime  = static_cast<double>(dataEnd - dataStart) / CLOCKS_PER_SEC * 1000000;

    dataStart = clock();
    /* Je stocke le résultat trié retourné par sortDeque. */
    sortedDeque = sortDeque(_dequeInput);
    dataEnd = clock();
    dequeTime = static_cast<double>(dataEnd - dataStart) / CLOCKS_PER_SEC * 1000000;

    if (sortedDeque.size() != sortedVector.size())
        throw std::runtime_error("Error");


    totalDequeTime = dataTime + dequeTime;
    totalVectorTime = dataTime + vectorTime;
    /* J'affiche la séquence triée. */
    std::cout << "After: ";
    for (it_vector = sortedVector.begin(); it_vector != sortedVector.end(); ++it_vector)
    {
        std::cout << *it_vector;
        if (it_vector + 1 != sortedVector.end())
            std::cout << " ";
    }
    std::cout << std::endl;

    std::cout << "Time to process a range of "<< _vectorInput.size() <<  " elements with std::vector : " << totalVectorTime << " us" << std::endl; 
    std::cout << "Time to process a range of "<< _dequeInput.size() <<  " elements with std::deque : " << totalDequeTime << " us" << std::endl;
}

void PmergeMe::parseArguments(int ac, char **av)
{
    if (ac < 2)
        throw std::runtime_error("Error");

    int i = 1;

    while (i < ac)
    {
        std::string arg;
        arg = av[i];

        if (arg.empty())
            throw std::runtime_error("Error");

        std::string::size_type j = 0;
        while (j < arg.size())
        {
            if (!std::isdigit(arg[j]))
                throw std::runtime_error("Error");
            j++;
        }

        long argValue;
        std::stringstream fluValue(arg);

        fluValue >> argValue;

        if (fluValue.fail())
            throw std::runtime_error("Error");

        if (argValue > INT_MAX)
            throw std::runtime_error("Error");

        if (argValue <= 0)
            throw std::runtime_error("Error");

        _vectorInput.push_back(static_cast<int>(argValue));
        _dequeInput.push_back(static_cast<int>(argValue));
        i++;
    }
}

void PmergeMe::printBefore() const
{
    
    std::vector<int>::const_iterator it_vector;

    std::cout << "Before: ";
    for (it_vector = _vectorInput.begin(); it_vector != _vectorInput.end(); ++it_vector)
    {
        std::cout << *it_vector;
        if (it_vector + 1 != _vectorInput.end())
            std::cout << " ";
    }
    std::cout << std::endl;
}

std::vector<int> PmergeMe::getInsertionOrder(int size) const
{
     /* Génère l'ordre d'insertion des index de pending selon Jacobsthal. */
    /* Jacobsthal choisit quel pending insérer, lower_bound choisira où l'insérer. */

    /* Liste finale des index à retourner pour l'insertion. */
    std::vector<int> order;

    /* On démarre avec les bornes Jacobsthal 1 et 3. */
    int jacobPrev = 1;
    int jacobCurr = 3;
    
    /* start = début du groupe. */
    int start;
    /* end = fin du groupe. */
    int end;

    /* index = index qu'on ajoute dans order. */
    int index;

    /* jacobNext = prochaine borne Jacobsthal. */
    int jacobNext;

    if (size <= 0)
        return order;

    
    while (static_cast<int>(order.size()) < size)
    {
       /* Le groupe courant commence après jacobPrev et finit à jacobCurr. */
        start = jacobPrev + 1;
        end = jacobCurr;


        /* On coupe end pour ne pas dépasser le dernier b disponible. */
        if (end > size + 1)
            end = size + 1;


        /* Conversion : b2 correspond à pending[0], donc index = b - 2. */ 
        index = end - 2;

        /* On ajoute les index du groupe en partant de la fin. */
        while (index >= start - 2)
        {
            order.push_back(index);
            index--;
        }

        
       

        /* On calcule la prochaine borne Jacobsthal. */
        jacobNext = jacobCurr + 2 * jacobPrev;
        
        /* Exemple : si jacobNext = 3 + 2 * 1 = 5, alors jacobPrev = 3 et jacobCurr = 5. */

        /* On décale les bornes pour passer au groupe suivant. */
        jacobPrev = jacobCurr;
        jacobCurr = jacobNext;
    }

    return order;
}

std::vector<int> PmergeMe::sortVector(std::vector<int> input)
{
    /* Cas d'arrêt : un vector vide ou avec un seul élément est déjà trié. */
    if (input.size() < 2)
        return input;

    /* Chaque paire garde le grand en first et le petit en second. */
    std::vector<std::pair<int, int> > pairs;

    /* Sert à mémoriser l'élément seul si le nombre d'éléments est impair. */
    bool hasUnpaired = false;
    int unpaired = 0;

    std::vector<int>::size_type i = 0;
    int first;
    int second;

    /* On parcourt input deux par deux pour construire les paires. */
    while (i + 1 < input.size())
    {
        first = input[i];
        second = input[i + 1];

        if (first > second)
            pairs.push_back(std::make_pair(first, second));
        else
            pairs.push_back(std::make_pair(second, first));

        i = i + 2;
    }

    /* Si un élément reste seul, il sera inséré plus tard dans mainChain. */
    if (i < input.size())
    {
        hasUnpaired = true;
        unpaired = input[i];
    }

    std::vector<std::pair<int, int> >::iterator it_pair;

    /* big contient uniquement les grands de chaque paire. */
    std::vector<int> big;
    std::vector<int>::iterator it_big;

    for (it_pair = pairs.begin(); it_pair != pairs.end(); ++it_pair)
    {
        big.push_back(it_pair->first);
    }

    /* On trie récursivement les grands avec la même fonction. */
    big = sortVector(big);

    /* sortedPairs remet les paires dans l'ordre des grands triés. */
    std::vector<std::pair<int, int> > sortedPairs;

    for (it_big = big.begin(); it_big != big.end(); ++it_big)
    {
        for (it_pair = pairs.begin(); it_pair != pairs.end(); ++it_pair)
        {
            if (it_pair->first == *it_big)
            {
                sortedPairs.push_back(*it_pair);

                /* On supprime la paire utilisée pour éviter les doublons repris. */
                pairs.erase(it_pair);
                break;
            }
        }
    }

    std::vector<int> mainChain;
    std::vector<int> pending;
   

    /* Le premier petit est placé avant le plus petit des grands. */
    mainChain.push_back(sortedPairs[0].second);

    /* On ajoute tous les grands dans mainChain. */
    for (it_pair = sortedPairs.begin(); it_pair != sortedPairs.end(); ++it_pair)
    {
        mainChain.push_back(it_pair->first);
    }

    /* Les autres petits attendent d'être insérés dans mainChain. */
    it_pair = sortedPairs.begin();
    ++it_pair;
    for (; it_pair != sortedPairs.end(); ++it_pair)
    {
        pending.push_back(it_pair->second);
    }

    std::vector<int>::iterator insertPos;
    std::vector<int> insertionOrder;
    std::vector<int>::iterator it_order;


   

    /* Je demande l'ordre Jacobsthal adapté à la taille de pending. */
    insertionOrder = getInsertionOrder(static_cast<int>(pending.size()));

    /* On insère les valeurs de pending selon l'ordre Jacobsthal. */
    for (it_order = insertionOrder.begin(); it_order != insertionOrder.end(); ++it_order)
    {
        /* lower_bound cherche la position finale dans mainChain. */
        insertPos = std::lower_bound(mainChain.begin(), mainChain.end(), pending[*it_order]);
        mainChain.insert(insertPos, pending[*it_order]);
    }

    /* Si un élément était seul, on l'insère aussi dans mainChain. */
    if (hasUnpaired)
    {
        insertPos = std::lower_bound(mainChain.begin(), mainChain.end(), unpaired);
        mainChain.insert(insertPos, unpaired);
    }
   
    return mainChain;
}

std::deque<int> PmergeMe::sortDeque(std::deque<int> input)
{
    /* Cas d'arrêt : un deque vide ou avec un seul élément est déjà trié. */
    if (input.size() < 2)
        return input;

    /* Chaque paire garde le grand en first et le petit en second. */
    std::deque<std::pair<int, int> > pairs;

    /* Sert à mémoriser l'élément seul si le nombre d'éléments est impair. */
    bool hasUnpaired = false;
    int unpaired = 0;

    std::deque<int>::size_type i = 0;
    int first;
    int second;

    /* On parcourt input deux par deux pour construire les paires. */
    while (i + 1 < input.size())
    {
        first = input[i];
        second = input[i + 1];

        if (first > second)
            pairs.push_back(std::make_pair(first, second));
        else
            pairs.push_back(std::make_pair(second, first));

        i = i + 2;
    }

    /* Si un élément reste seul, il sera inséré plus tard dans mainChain. */
    if (i < input.size())
    {
        hasUnpaired = true;
        unpaired = input[i];
    }

    std::deque<std::pair<int, int> >::iterator it_pair;

    /* big contient uniquement les grands de chaque paire. */
    std::deque<int> big;
    std::deque<int>::iterator it_big;

    for (it_pair = pairs.begin(); it_pair != pairs.end(); ++it_pair)
    {
        big.push_back(it_pair->first);
    }

    /* On trie récursivement les grands avec la même fonction. */
    big = sortDeque(big);

    /* sortedPairs remet les paires dans l'ordre des grands triés. */
    std::deque<std::pair<int, int> > sortedPairs;

    for (it_big = big.begin(); it_big != big.end(); ++it_big)
    {
        for (it_pair = pairs.begin(); it_pair != pairs.end(); ++it_pair)
        {
            if (it_pair->first == *it_big)
            {
                sortedPairs.push_back(*it_pair);

                /* On supprime la paire utilisée pour éviter les doublons repris. */
                pairs.erase(it_pair);
                break;
            }
        }
    }

    std::deque<int> mainChain;
    std::deque<int> pending;

    /* Le premier petit est placé avant le plus petit des grands. */
    mainChain.push_back(sortedPairs[0].second);

    /* On ajoute tous les grands dans mainChain. */
    for (it_pair = sortedPairs.begin(); it_pair != sortedPairs.end(); ++it_pair)
    {
        mainChain.push_back(it_pair->first);
    }

    /* Les autres petits attendent d'être insérés dans mainChain. */
    it_pair = sortedPairs.begin();
    ++it_pair;
    for (; it_pair != sortedPairs.end(); ++it_pair)
    {
        pending.push_back(it_pair->second);
    }


    std::deque<int>::iterator insertPos;
    std::vector<int> insertionOrder;
    std::vector<int>::iterator it_order;

    /* Je demande l'ordre Jacobsthal adapté à la taille de pending. */
    insertionOrder = getInsertionOrder(static_cast<int>(pending.size()));

    /* On insère les valeurs de pending selon l'ordre Jacobsthal. */
    for (it_order = insertionOrder.begin(); it_order != insertionOrder.end(); ++it_order)
    {
        /* lower_bound cherche la position finale dans mainChain. */
        insertPos = std::lower_bound(mainChain.begin(), mainChain.end(), pending[*it_order]);
        mainChain.insert(insertPos, pending[*it_order]);
    }

    /* Si un élément était seul, on l'insère aussi dans mainChain. */
    if (hasUnpaired)
    {
        insertPos = std::lower_bound(mainChain.begin(), mainChain.end(), unpaired);
        mainChain.insert(insertPos, unpaired);
    }
   
    return mainChain;
}