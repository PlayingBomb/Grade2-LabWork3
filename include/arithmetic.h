// объ€вление функций и классов дл€ вычислени€ арифметических выражений

#ifndef Arithmetic_H
#define Arithmetic_H

#include <string>
#include <vector>
#include <stdexcept>
#include "stack.h"

using namespace std;

class ExpressionError : public runtime_error {
public:
	size_t error_position;
	ExpressionError(const string& msg, size_t pos) : error_position(pos), runtime_error(msg + " at position " + std::to_string(pos)) {}
};

class TPostfix {
public:

	enum class LexemeType {
		Operand,
		BinaryOp,
		UnaryOp,
		Function,
		OpenBracket,
		CloseBracket
	};

	struct Lexeme {
		string lexeme;
		LexemeType type;
		double value = 0.0;
		int priority = 0;
		bool isUnary = false;
		size_t position = 0;
	};

private:
	string infix_exp;
	vector<Lexeme> lexemes;
	vector<Lexeme> postfix_lexemes;

	static int getPriority(const string& op);
	static bool isUnaryOp(const string& op);
	static bool isFunction(const string& name);
	static bool isBinaryOp(char op_c);

	void toLexemes();
	void syntaxCheck() const;
	void toPostfix();

public:
	TPostfix(const string& exp = "");
	void setExpression(const string& exp);


	const string& getInfix() const noexcept;
	string getStringPostfix() const;
	const vector<Lexeme>& getLexemePostfix() const noexcept;

	double calculate() const;

};
#endif