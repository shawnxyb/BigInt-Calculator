#include <iostream>
#include <string>
#include <exception>
#include "BigInt.h"
#include "DoubleStackEvaluator.h"
#include "RPNEvaluator.h"

using namespace std;

void testCalculator(const string& expr) {
    cout << "Expression: " << expr << endl;

    try {
        BigInt resRPN = RPNEvaluator().calculate(expr);
        cout << "RPN method:" << resRPN << endl;
    }
    catch (const exception& e) {
        cout << "RPN method error:" << e.what() << endl;
    }

    try {
        BigInt resDS = DoubleStackEvaluator().calculate(expr);
        cout << "Double stack method:" << resDS << endl;
    }
    catch (const exception& e) {
        cout << "Double stack error:" << e.what() << endl;
    }
        cout << "\n";
}

void runTests() {
    testCalculator("123 + 456");
    testCalculator("1000 - 999");
    testCalculator("-5 * 5");
    testCalculator("1 + 2 * 3");
    testCalculator("(1 + 2) * 3");
    testCalculator("1--2");
    testCalculator("100 / -3");
    testCalculator("12345678901234567890 * 98765432109876543210");
    testCalculator("1000000000000000000000000000000 / 123456789");
    testCalculator("1 + * 2");
    testCalculator("100 / 0");
}

int main() {
    cout << "BigInt Expression Calculator" << endl;
    cout << "Input expression to calculate, 'test' to run tests, 'q' to quit." << endl;

    string expr;
    DoubleStackEvaluator calculator;

    while (true) {
        cout << ">>> ";
        getline(cin, expr);

        if (expr == "q" || expr == "quit" || expr == "exit") {
            break;
        }
        if (expr == "test") {
            runTests();
            continue;
        }
        if (expr.empty()) {
            continue;
        }

        try {
            BigInt ans = calculator.calculate(expr);
            cout << ans << endl;
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}
