// реализация функций и классов для вычисления арифметических выражений

#include "arithmetic.h"
#include <cctype>
#include <cstdlib>
#include <sstream>

namespace {
	enum class LexerState {
		Start,
		Digit,
		Dot,
		FloatPart,
		ExpSign,
		ExpDigit
	};
}

void TPostfix::setExpression(const string& exp) {
	infix_exp = exp;
	lexemes.clear();
	postfix_lexemes.clear();

	syntaxCheck();
	toLexemes();
	toPostfix();
}

TPostfix::TPostfix(const string& exp) {
	if (!exp.empty())
		setExpression(exp);
}

const string& TPostfix::getInfix() const noexcept {
	return infix_exp;
}

const vector<TPostfix::Lexeme>& TPostfix::getLexemePostfix() const noexcept {
	return postfix_lexemes;
}

int TPostfix::getPriority(const string& op) {
	if (op == "~")
		return 3;
	if (op == "*" || op == "/")
		return 2;
	if (op == "+" || op == "-")
		return 1;
	return 0;
}

bool TPostfix::isUnaryOp(const string& op) {
	return op == "~";
}

bool TPostfix::isBinaryOp(char op) {
	return (op == '+') || (op == '-') || (op == '*') || (op == '/');
}

void TPostfix::toLexemes() {
	size_t startLexemePos = 0;
	LexerState state = LexerState::Start;
	string temp;

	//лямбда на сброс операнда
	auto dropNumber = [&](size_t currPos) {
		if (state == LexerState::Dot || state == LexerState::ExpSign)
			throw ExpressionError("Uncompleted operand " + temp, currPos);
		double value = 0.0;
		try {
			value = std::stod(temp);
		}
		catch (const std::exception&) {
			throw ExpressionError("Uncorrect operand " + temp, startLexemePos);
		}

		Lexeme lexeme;
		lexeme.type = LexemeType::Operand;
		lexeme.lexeme = temp;
		lexeme.vaule = value;
		lexeme.position = startLexemePos;

		lexemes.push_back(lexeme);
		state = LexerState::Start;
	};

	//перебор
	for (size_t i = 0;i < infix_exp.size(); i++) {
		//для функций моих
		char c = infix_exp[i];
		//для библиотечных проверок типов содержания
		unsigned char u_c = static_cast<unsigned char> (infix_exp[i]);

		//символ внутри операнда
		if (state != LexerState::Start) {

			//предыдущее: цифра
			if (state == LexerState::Digit) {
				if (isdigit(u_c)) {
					temp.push_back(c);
					continue;
				}
				if (c == '.') {
					state = LexerState::Dot;
					temp.push_back(c);
					continue;
				}
				if (c == 'e' || c == 'E') {
					state = LexerState::ExpSign;
					temp.push_back(c);
					continue;
				}
				dropNumber(i);

			}
			//предыдущее: точка
			else if (state == LexerState::Dot) {
				if (isdigit(u_c)) {
					state = LexerState::FloatPart;
					temp.push_back(c);
					continue;
				}
				throw ExpressionError("Expected number after dot", i);
			}
			//предыдущее: цифра после запятой
			else if (state == LexerState::FloatPart) {
				if (isdigit(u_c)) {
					temp.push_back(c);
					continue;
				}
				if (c == 'e' || c == 'E') {
					state = LexerState::ExpSign;
					temp.push_back(c);
					continue;
				}
				dropNumber(i);
			}
			//предыдущее: экспонента
			else if (state == LexerState::ExpSign) {
				if (c == '+' || c == '-') {
					state = LexerState::ExpDigit;
					temp.push_back(c);
					continue;
				}
				if (isdigit(u_c)) {
					state = LexerState::ExpDigit;
					temp.push_back(c);
					continue;
				}
				throw ExpressionError("Expected + or - or digit after e", i);
			}
			else if (state == LexerState::ExpDigit) {
				if (isdigit(u_c)) {
					temp.push_back(c);
					continue;
				}
				dropNumber(i);
			}	
		}

		//символ не внутри операнда

		//пробел
		if (isspace(u_c))
			continue;

		//начало операнда
		if (isdigit(u_c)) {
			state == LexerState::Digit;
			startLexemePos = i;
			temp.push_back(c);
			continue;
		}

		//точка
		if (c == '.')
			throw ExpressionError("Operand shouldn't start from a dot", i);

		//скобки
		if (c == '(') {
			Lexeme lexeme;
			lexeme.type = LexemeType::OpenBracket;
			lexeme.lexeme = "(";
			lexeme.position = i;
			lexemes.push_back(lexeme);
			continue;
		}
		if (c == ')') {
			Lexeme lexeme;
			lexeme.type = LexemeType::CloseBracket;
			lexeme.lexeme = ")";
			lexeme.position = i;
			lexemes.push_back(lexeme);
			continue;
		}

		//унарный минус
		if (c == '~') {
			Lexeme lexeme;
			lexeme.type = LexemeType::UnaryOp;
			lexeme.lexeme = "~";
			lexeme.priority = getPriority("~");
			lexeme.isUnary = isUnaryOp("~");
			lexeme.position = i;
			lexemes.push_back(lexeme);
			continue;
		}

		//бинарные операторы
		if (isBinaryOp(c)) {
			Lexeme lexeme;
			lexeme.type = LexemeType::BinaryOp;
			lexeme.lexeme = string(1,c);
			lexeme.priority = getPriority(lexeme.lexeme);
			lexeme.isUnary = isUnaryOp(lexeme.lexeme);
			lexeme.position = i;
			lexemes.push_back(lexeme);
			continue;
		}

		//не распознан символ
		throw ExpressionError("Unrecognized symbol " + c, i);
	}

	if (state != LexerState::Start)
		dropNumber(infix_exp.size());

	if (lexemes.empty())
		throw ExpressionError("Empty expression", 0);
}

//препроверка верности выражения
void TPostfix::syntaxCheck() const {
	TStack<size_t> bracketsPos(lexemes.size());

	const Lexeme& first = lexemes[0];
	if (first.type == LexemeType::BinaryOp || first.type == LexemeType::CloseBracket)
		throw ExpressionError("Expression cannot start with " + first.lexeme, 0);

	for (size_t i = 0; i < lexemes.size();i++) {
		const Lexeme& curr = lexemes[i];

		//скобки
		if (curr.type == LexemeType::OpenBracket) {
			bracketsPos.push(curr.position);
		}
		else if (curr.type == LexemeType::CloseBracket) {
			if (bracketsPos.isEmpty())
				throw ExpressionError("Excess closing bracket", curr.position);
			bracketsPos.pop();
		}

		//не первый или последний элемент
		if (i + 1 < lexemes.size()) {
			const Lexeme& next = lexemes[i + 1];

			//отсеивание ()
			if (curr.type == LexemeType::OpenBracket && next.type == LexemeType::CloseBracket)
				throw ExpressionError("Empty brackets", curr.position);

			//после операнда ) не операнд ( унарный
			if (curr.type == LexemeType::Operand || curr.type == LexemeType::CloseBracket)
				if (next.type == LexemeType::Operand || next.type == LexemeType::OpenBracket || next.type == LexemeType::UnaryOp)
					throw ExpressionError("Expected Binary Op, Close Bracket after " + curr.lexeme, next.position);

			//после бинарного унарного ( не бинарный унарный )
			if (curr.type == LexemeType::BinaryOp || curr.type == LexemeType::UnaryOp || curr.type == LexemeType::OpenBracket)
				if (next.type == LexemeType::BinaryOp || next.type == LexemeType::UnaryOp || next.type == LexemeType::CloseBracket)
					throw ExpressionError("Expected Operand, Open Bracket after " + curr.lexeme, next.position);

		}
	}

	const Lexeme& last = lexemes.back();
	if (last.type == LexemeType::BinaryOp || last.type == LexemeType::UnaryOp || last.type == LexemeType::CloseBracket)
		throw ExpressionError("Unfinished expression at " + last.lexeme, last.position);

	if (!bracketsPos.isEmpty()) {
		size_t bracket_error = bracketsPos.top();
		throw ExpressionError("Unclosed bracket", bracket_error);
	}
}







