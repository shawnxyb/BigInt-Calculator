#include "ExpressionUtils.h"
#include <cctype>
#include <stdexcept>

using namespace std;

namespace ExpressionUtils {

bool isNumberToken(const string& token) {
    return !token.empty() && isdigit((unsigned char)token[0]);
}

vector<string> tokenize(const string& expr) {
    vector<string> tokens;
    int n = (int)expr.length();
    if (n == 0) throw runtime_error("Expression cannot be empty");

    for (int i = 0; i < n; i++) {
        char c = expr[i];
        if (isspace((unsigned char)c)) continue;

        if (isdigit((unsigned char)c)) {
            int start = i;
            while (i < n && isdigit((unsigned char)expr[i])) {
                i++;
            }
            tokens.push_back(expr.substr(start, i - start));
            i--;
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')') {
            if (c == '-') {
                bool isUnary = tokens.empty() ||
                    tokens.back() == "(" ||
                    tokens.back() == "+" ||
                    tokens.back() == "-" ||
                    tokens.back() == "*" ||
                    tokens.back() == "/" ||
                    tokens.back() == "~";

                if (isUnary) {
                    tokens.push_back("~");
                    continue;
                }
            }
            tokens.push_back(string(1, c));
        }
        else {
            throw runtime_error("Invalid character: " + string(1, c));
        }
    }
    return tokens;
}

int getPrecedence(const string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "~") return 3; // unary minus
    return 0;
}

bool shouldPopOperator(const string& topOp, const string& currentOp) {
    int p1 = getPrecedence(topOp);
    int p2 = getPrecedence(currentOp);
    return p1 > p2 || (p1 == p2 && currentOp != "~");
}

BigInt applyBinaryOperator(const BigInt& a, const BigInt& b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') return a / b;
    throw runtime_error("Unknown operator");
}

} // namespace ExpressionUtils
