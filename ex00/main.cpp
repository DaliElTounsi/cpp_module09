#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <map>

/* int main()
{
    std::ifstream file("data.csv");
    std::string line;

    if (!file.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    int count = 0;
    std::map<std::string, double> rates;
    std::getline(file, line);
    while (std::getline(file, line))
    {
        std::string date;
        std::string rate_str;

        std::stringstream ss(line);
        std::getline(ss, date, ',');
        std::getline(ss, rate_str);
        std::stringstream ssrate(rate_str);
        double rateValue;
        ssrate >> rateValue;
        rates[date] = rateValue;
        if (count < 5)
            std::cout << "date : " << date << " | " << "rate double : " << rateValue << std::endl;
        count++;
    }

    std::map<std::string, double>::iterator it;
    std::cout << "Map size: " << rates.size() << std::endl;
    int mapCount = 0;
    for (it = rates.begin(); it != rates.end() && mapCount < 5;  ++it)
    {

        std::cout << it->first << " -> " << it->second << std::endl;
        mapCount++;
    }

    
    std::cout << "Total lines: " << count << std::endl;
    return 0;

}*/

#include "BitcoinExchange.hpp"
#include <iostream>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Error: could not open file." << std::endl;
        return 1;
    }

    BitcoinExchange btc;

    btc.loadDatabase("data.csv");
    btc.processInputFile(argv[1]);

    return 0;
}
