// реализация пользовательского приложения

#include <iostream>
#include <string>
#include "arithmetic.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    string input;
    cout << "Type arithmetic expression" << endl;
    cout << u8"\u2588 + - * / binary op \u2588 ~ unary op \u2588 ( ) brackets \u2588" << endl;
    cout << u8"\u2588 sin cos tg ctg ln functions \u2588" << endl;
    getline(cin, input);

    try {
        TPostfix exp(input);
        cout << "Infix original form:" << exp.getInfix() << '\n';
        cout << "Postfix form:       " << exp.getStringPostfix() << '\n';
        cout << "Result:             " << exp.calculate() << '\n';
    }
    catch (const ExpressionError& err) {
        cout << "Error: " << err.what() << endl;
        if (err.error_position <= input.size()) {
            cout << input << endl;
            cout << string(err.error_position, ' ') << "^" << endl;
        }
        return 1;
    }
    catch (const exception& err) {
        cout << "System error: " << err.what() << endl;
        return 2;
    }

    return 0;
}
