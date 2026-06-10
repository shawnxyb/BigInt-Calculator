#ifndef DOUBLE_STACK_EVALUATOR_H
#define DOUBLE_STACK_EVALUATOR_H

#include <string>
#include <stack>
#include "BigInt.h"

class DoubleStackEvaluator {
public:
    BigInt calculate(std::string expression);

private:
    void processTopOperator(std::stack<BigInt>& values, std::stack<std::string>& ops) const;
};

#endif 
