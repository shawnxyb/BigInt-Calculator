#include "DoubleStackEvaluator.h"
#include "ExpressionUtils.h"
#include <stdexcept>

using namespace std;

void DoubleStackEvaluator::processTopOperator(stack<BigInt>& values, stack<string>& ops) const {
    if (ops.empty()) return;
    string op = ops.top();
    ops.pop();

    if (op == "~") {
        if (values.empty()) throw runtime_error("Insufficient operands");
        BigInt val = values.top();
        values.pop();
        values.push(-val);
    }
    else {
        if (values.size() < 2) throw runtime_error("Insufficient operands for binary operator");
        BigInt r = values.top(); values.pop();
        BigInt l = values.top(); values.pop();
        values.push(ExpressionUtils::applyBinaryOperator(l, r, op[0]));
    }
}

BigInt DoubleStackEvaluator::calculate(string expression) {
    vector<string> tokens = ExpressionUtils::tokenize(expression);
    stack<BigInt> values;
    stack<string> ops;

    for (const string& token : tokens) {
        if (ExpressionUtils::isNumberToken(token)) {
            values.push(BigInt(token));
        }
        else if (token == "(") {
            ops.push(token);
        }
        else if (token == ")") {
            while (!ops.empty() && ops.top() != "(") {
                processTopOperator(values, ops);
            }
            if (ops.empty()) throw runtime_error("Mismatched parentheses");
            ops.pop();
        }
        else {
            while (!ops.empty() && ops.top() != "(") {
                if (ExpressionUtils::shouldPopOperator(ops.top(), token)) {
                    processTopOperator(values, ops);
                }
                else {
                    break;
                }
            }
            ops.push(token);
        }
    }

    while (!ops.empty()) {
        if (ops.top() == "(") throw runtime_error("Mismatched parentheses");
        processTopOperator(values, ops);
    }

    if (values.empty()) throw runtime_error("Empty expression");
    if (values.size() > 1) throw runtime_error("Invalid expression");

    return values.top();
}
