#include "RPNEvaluator.h"
#include "ExpressionUtils.h"
#include <stack>
#include <stdexcept>

using namespace std;

queue<string> RPNEvaluator::infixToPostfix(const vector<string>& tokens) const {
    queue<string> postfix;
    stack<string> operators;

    for (const string& token : tokens) {
        if (ExpressionUtils::isNumberToken(token)) {
            postfix.push(token);
        }
        else if (token == "(") {
            operators.push(token);
        }
        else if (token == ")") {
            while (!operators.empty() && operators.top() != "(") {
                postfix.push(operators.top());
                operators.pop();
            }
            if (operators.empty()) throw runtime_error("Mismatched parentheses");
            operators.pop();
        }
        else {
            while (!operators.empty() && operators.top() != "(") {
                string topOp = operators.top();
                if (ExpressionUtils::shouldPopOperator(topOp, token)) {
                    postfix.push(topOp);
                    operators.pop();
                }
                else {
                    break;
                }
            }
            operators.push(token);
        }
    }

    while (!operators.empty()) {
        if (operators.top() == "(") throw runtime_error("Mismatched parentheses");
        postfix.push(operators.top());
        operators.pop();
    }
    return postfix;
}

BigInt RPNEvaluator::calculatePostfix(queue<string>& postfix) const {
    if (postfix.empty()) throw runtime_error("Empty expression");
    stack<BigInt> calculateStack;

    while (!postfix.empty()) {
        string token = postfix.front();
        postfix.pop();

        if (ExpressionUtils::isNumberToken(token)) {
            calculateStack.push(BigInt(token));
        }
        else if (token == "~") {
            if (calculateStack.empty()) throw runtime_error("Insufficient operands");
            BigInt val = calculateStack.top();
            calculateStack.pop();
            calculateStack.push(-val);
        }
        else {
            if (calculateStack.size() < 2) throw runtime_error("Insufficient operands");
            BigInt r = calculateStack.top(); calculateStack.pop();
            BigInt l = calculateStack.top(); calculateStack.pop();
            calculateStack.push(ExpressionUtils::applyBinaryOperator(l, r, token[0]));
        }
    }

    if (calculateStack.size() != 1) throw runtime_error("Invalid expression");
    return calculateStack.top();
}

BigInt RPNEvaluator::calculate(string expression) {
    queue<string> postfix = infixToPostfix(ExpressionUtils::tokenize(expression));
    return calculatePostfix(postfix);
}
