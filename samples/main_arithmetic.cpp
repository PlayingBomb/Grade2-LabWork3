// реализация пользовательского приложения

#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "arithmetic.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    cout << "Type arithmetic expression" << endl;
    cout << u8"\u2588 + - * / binary op \u2588 ~ unary op \u2588 ( ) brackets \u2588" << endl;
    cout << u8"\u2588 sin() cos() tg() ctg() ln() functions \u2588" << endl;
    cout << u8"\u2588 example: a a1 a12_b variables \u2588" << endl;

    string input;
    while (true) {
        cout << "\nExpression: ";
        if (!getline(cin, input))
            return 0;

        try {
            TPostfix exp(input);

            vector<string> variables = exp.getVariables();

            for (size_t i = 0; i < variables.size(); i++) {
                double value = 0.0;

                while (true) {
                    cout << "Enter value for " << variables[i] << ": ";

                    if (cin >> value)
                        break;

                    cout << "Incorrect value for variable " << variables[i] << ". Try again." << endl;
                    cin.clear();
                    //чтобы при вводе букв в переменные ошибками не спамил, а очищал буфер cin
                    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
                }

                exp.setVariable(variables[i], value);
            }

            if (!variables.empty())
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');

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
            cout << "Enter the expression again." << endl;
        }
        catch (const exception& err) {
            cout << "System error: " << err.what() << endl;
            cout << "Enter the expression again." << endl;
        }
    }

    return 0;
}
