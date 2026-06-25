#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <string>

class RPN
{
private:
    std::stack<int> _stack;

    bool isOperator(const std::string& token) const;
    void applyOperator(const std::string& token);

public:
    RPN();
    RPN(const RPN& copy);
    RPN& operator=(const RPN& copy);
    ~RPN();

    int evaluate(const std::string& expression);
};

#endif