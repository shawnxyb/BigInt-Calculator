#ifndef RPN_EVALUATOR_H
#define RPN_EVALUATOR_H

#include <string>
#include <vector>
#include <queue>
#include "BigInt.h"

class RPNEvaluator {
public:
    BigInt calculate(std::string expression);

private:
    std::queue<std::string> infixToPostfix(const std::vector<std::string>& tokens) const;
    BigInt calculatePostfix(std::queue<std::string>& postfix) const;
};

#endif 
