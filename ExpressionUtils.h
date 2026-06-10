#ifndef EXPRESSION_UTILS_H
#define EXPRESSION_UTILS_H

#include <string>
#include <vector>
#include "BigInt.h"

namespace ExpressionUtils {
    bool isNumberToken(const std::string& token);
    std::vector<std::string> tokenize(const std::string& expr);
    int getPrecedence(const std::string& op);
    bool shouldPopOperator(const std::string& topOp, const std::string& currentOp);
    BigInt applyBinaryOperator(const BigInt& a, const BigInt& b, char op);
}

#endif 