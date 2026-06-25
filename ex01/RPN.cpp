#include <stack>
#include <string>
#include <iostream>
#include <stdexcept>
#include <sstream>
#include <cctype>



#include "RPN.hpp"


RPN::RPN() {}

RPN::RPN(const RPN& copy)
{
    *this = copy;
}

RPN& RPN::operator=(const RPN& copy)
{
    if (this != &copy)
        this->_stack = copy._stack;
    return *this;
}

RPN::~RPN(){}

int RPN::evaluate(const std::string& expression)
{
    while (!_stack.empty())
        _stack.pop();
    int nb;
    std::stringstream fluString(expression);
    std::string token;
    while (fluString >> token)
    {
        if (token.size() == 1 && std::isdigit(token[0]))
        {
            nb = token[0] - '0';
            _stack.push(nb);
        }
        else if (isOperator(token))
        {
            applyOperator(token);
        }
        else
            throw std::runtime_error("Error");
    }
    if (_stack.size() != 1)
        throw std::runtime_error("Error");
    return _stack.top();
}

bool RPN::isOperator(const std::string& token) const
{
    if(token == "+" || token == "-" || token == "*" || token == "/")
        return true;
    return false;
}

void RPN::applyOperator(const std::string& token)
{
    int left, right, value;
    if (_stack.size() < 2)
        throw std::runtime_error("Error");
    right = _stack.top();
    _stack.pop();

    left = _stack.top();
    _stack.pop();

    if (token == "+")
        value = left + right;
    else if (token == "-")
        value = left - right;
    else if (token == "*")
        value = left * right;
    else if (token == "/")
    {
        if (right == 0)
            throw std::runtime_error("Error");
        value = left / right;
    }
    else
        throw std::runtime_error("Error");  
    _stack.push(value);
}