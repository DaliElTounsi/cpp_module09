#include "BitcoinExchange.hpp"
#include <sstream>
#include <cctype>
#include <fstream>
#include <iostream>

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& copy)
{
    *this = copy;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& copy)
{
    if (this != &copy)
        this->_rates = copy._rates;
    return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

std::string BitcoinExchange::trim(const std::string& str) const
{
    std::string::size_type start = str.find_first_not_of(" \t\r\n");

    if (start == std::string::npos)
        return "";

    std::string::size_type end = str.find_last_not_of(" \t\r\n");

    return str.substr(start, end - start + 1);
}
bool BitcoinExchange::isLeapYear(int year) const
{
    if (year % 400 == 0)
        return true;
    if (year % 100 == 0)
        return false;
    if (year % 4 == 0)
        return true;
    return false;
}

bool BitcoinExchange::isValidDayMonth(int day, int month, int year) const
{
    int maxDays[13] = {
        0,
        31,
        28,
        31,
        30,
        31,
        30,
        31,
        31,
        30,
        31,
        30,
        31
    };

    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > 31)
        return false;
    if (month == 2 && isLeapYear(year))
        maxDays[2] = 29;
    if (day > maxDays[month])
        return false;
    return true;
}

void BitcoinExchange::loadDatabase(const std::string& filename)
{
    std::ifstream file(filename.c_str());

    if (!file.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line);

    while (std::getline(file, line))
    {
        std::string date;
        std::string rateStr;

        std::stringstream ss(line);

        std::getline(ss, date, ',');
        std::getline(ss, rateStr);

        double rateValue = stringToDouble(rateStr);

        _rates[date] = rateValue;
    }

    std::cout << "Database loaded: " << _rates.size() << " entries" << std::endl;
}

void BitcoinExchange::processInputFile(const std::string& filename) const
{
    std::ifstream file(filename.c_str());

    if (!file.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;

    if (!std::getline(file, line))
        return;

    while (std::getline(file, line))
    {
        std::string originalLine = line;
        std::string date;
        std::string valueStr;

        std::stringstream ss(line);

        if (!std::getline(ss, date, '|') || !std::getline(ss, valueStr))
        {
            std::cout << "Error: bad input => " << originalLine << std::endl;
            continue;
        }

        if (valueStr.find('|') != std::string::npos)
        {
            std::cout << "Error: bad input => " << originalLine << std::endl;
            continue;
        }

        date = trim(date);
        valueStr = trim(valueStr);

        if (date.empty() || valueStr.empty() || !isValidDate(date))
        {
            std::cout << "Error: bad input => " << originalLine << std::endl;
            continue;
        }

        double value = 0.0;
        std::stringstream valueStream(valueStr);

        valueStream >> value;

        if (valueStream.fail() || !valueStream.eof())
        {
            std::cout << "Error: bad input => " << originalLine << std::endl;
            continue;
        }

        if (value < 0)
        {
            std::cout << "Error: not a positive number." << std::endl;
            continue;
        }

        if (value > 1000)
        {
            std::cout << "Error: too large a number." << std::endl;
            continue;
        }

        std::map<std::string, double>::const_iterator it;

        it = _rates.upper_bound(date);

        if (it == _rates.begin())
        {
            std::cout << "Error: bad input => " << originalLine << std::endl;
            continue;
        }

        --it;

        std::cout << date << " => " << value << " = " << value * it->second << std::endl;
    }
}

bool BitcoinExchange::isValidDate(const std::string& date) const
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    for (int i = 0; i < 10; i++)
    {
        if (i == 4 || i == 7)
            continue;

        if (!std::isdigit(date[i]))
            return false;
    }

    std::string yearStr = date.substr(0, 4);
    std::string monthStr = date.substr(5, 2);
    std::string dayStr = date.substr(8, 2);

    int year;
    int month;
    int day;

    std::stringstream ssYear(yearStr);
    std::stringstream ssMonth(monthStr);
    std::stringstream ssDay(dayStr);

    ssYear >> year;
    ssMonth >> month;
    ssDay >> day;

    if (!isValidDayMonth(day, month, year))
        return false;

    return true;
}

double BitcoinExchange::stringToDouble(const std::string& str) const
{
    double value = 0.0;
    std::stringstream ss(str);

    ss >> value;
    return value;
}