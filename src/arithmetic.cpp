// реализация функций и классов для вычисления арифметических выражений

#include "arithmetic.h"
#include <cctype>
#include <cstdlib>
#include <cmath>
#include <sstream>

namespace {
	enum class LexerState {
		Start,
		Digit,
		Dot,
		FloatPart,
		ExpSign,
		ExpDigit,
		ExpPlusMinus
	};
}

void TPostfix::setExpression(const string& exp) {
	infix_exp = exp;
	lexemes.clear();
	postfix_lexemes.clear();

	toLexemes();
	syntaxCheck();
	toPostfix();
}

TPostfix::TPostfix(const string& exp) {
		setExpression(exp);
}

const string& TPostfix::getInfix() const noexcept {
	return infix_exp;
}

const vector<TPostfix::Lexeme>& TPostfix::getLexemePostfix() const noexcept {
	return postfix_lexemes;
}

int TPostfix::findVariable(const string& name) const noexcept {
	for (size_t i = 0; i < variable_names.size(); i++)
		if (variable_names[i] == name)
			return static_cast<int>(i);
	return -1;
}

bool TPostfix::hasVariable(const string& name) const noexcept {
	return findVariable(name) >= 0;
}

void TPostfix::setVariable(const string& name, double value) {
	int pos = findVariable(name);

	if (pos >= 0) {
		variable_values[static_cast<size_t>(pos)] = value;
		return;
	}

	variable_names.push_back(name);
	variable_values.push_back(value);
}

double TPostfix::getVariable(const string& name) const {
	int pos = findVariable(name);
	if (pos < 0)
		throw runtime_error("variable isn't set: " + name);
	return variable_values[static_cast<size_t>(pos)];
}

void TPostfix::clearVariables() noexcept {
	variable_names.clear();
	variable_values.clear();
}

vector<string> TPostfix::getVariables() const {
	vector<string> names;

	for (size_t i = 0; i < lexemes.size(); i++) {

		if (lexemes[i].type != LexemeType::Variable)
			continue;

		bool alreadyAdded = false;
		for (size_t j = 0; j < names.size(); j++) {
			if (names[j] == lexemes[i].lexeme) {
				alreadyAdded = true;
				break;
			}
		}
		if (!alreadyAdded)
			names.push_back(lexemes[i].lexeme);
	}
	return names;
}

bool TPostfix::isVariableStart(unsigned char c) {
	return isalpha(c) != 0;
}

bool TPostfix::isVariableChar(unsigned char c) {
	return isalpha(c) != 0 || isdigit(c) != 0 || c == '_';
}

int TPostfix::getPriority(const string& op) {
	if (isFunction(op))
		return 4;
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

bool TPostfix::isFunction(const string& name) {
	return name == "sin" || name == "cos" || name == "tg" || name == "ctg" || name == "ln";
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
		if (state == LexerState::Dot || state == LexerState::ExpSign || state == LexerState::ExpPlusMinus)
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
		lexeme.value = value;
		lexeme.position = startLexemePos;

		lexemes.push_back(lexeme);
		temp.clear();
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
					state = LexerState::ExpPlusMinus;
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
			//предыдущее: знак экспоненты
			else if (state == LexerState::ExpPlusMinus) {
				if (isdigit(u_c)) {
					state = LexerState::ExpDigit;
					temp.push_back(c);
					continue;
				}
				throw ExpressionError("Expected number after sign after e", i);
			}
			//предыдущее: цифра экспоненты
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

		//название функции (sin, cos, tg, ctg, ln) или переменной
		if (isVariableStart(u_c)) {
			size_t namePos = i;

			string originalName;
			string lowerName;

			//пока есть буквы пишем название функции или переменной
			while (i < infix_exp.size() && isVariableChar(static_cast<unsigned char>(infix_exp[i]))) {

				unsigned char nameChar = static_cast<unsigned char>(infix_exp[i]);

				originalName.push_back(static_cast<char>(nameChar));

				lowerName.push_back(static_cast<char>(tolower(nameChar)));
				i++;
			}
			i--;

			Lexeme lexeme;
			lexeme.position = namePos;

			if (isFunction(lowerName)) {
				lexeme.type = LexemeType::Function;
				lexeme.lexeme = lowerName;
				lexeme.priority = getPriority(lowerName);
			}
			else {
				lexeme.type = LexemeType::Variable;
				lexeme.lexeme = originalName;
			}

			lexemes.push_back(lexeme);
			continue;
		}

		//начало операнда
		if (isdigit(u_c)) {
			state = LexerState::Digit;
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
		throw ExpressionError(string("Unrecognized symbol ") + c, i);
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

			//после операнда ) переменной не операнд ( унарный функция переменная
			if (curr.type == LexemeType::Operand  || curr.type == LexemeType::CloseBracket || curr.type == LexemeType::Variable)
				if (next.type == LexemeType::Operand || next.type == LexemeType::OpenBracket || next.type == LexemeType::UnaryOp || next.type == LexemeType::Function || next.type == LexemeType::Variable)
					throw ExpressionError("Expected Binary Op, Close Bracket after " + curr.lexeme, next.position);

			//после бинарного унарного ( функции не бинарный )
			if (curr.type == LexemeType::BinaryOp || curr.type == LexemeType::UnaryOp || curr.type == LexemeType::OpenBracket || curr.type == LexemeType::Function)
				if (next.type == LexemeType::BinaryOp || next.type == LexemeType::CloseBracket)
					throw ExpressionError("Expected Operand, Open Bracket after " + curr.lexeme, next.position);

		}
	}

	const Lexeme& last = lexemes.back();
	if (last.type == LexemeType::BinaryOp || last.type == LexemeType::UnaryOp || last.type == LexemeType::OpenBracket || last.type == LexemeType::Function)
		throw ExpressionError("Unfinished expression at " + last.lexeme, last.position);

	if (!bracketsPos.isEmpty()) {
		size_t bracket_error = bracketsPos.top();
		throw ExpressionError("Unclosed bracket", bracket_error);
	}
}

//конвертинг в постфиксную форму
void TPostfix::toPostfix() {
	TStack<Lexeme> opStack(lexemes.size());

	for (size_t i = 0; i < lexemes.size();i++) {
		const Lexeme& curr = lexemes[i];

		//операнды и переменные сразу в запись
		if (curr.type == LexemeType::Operand || curr.type == LexemeType::Variable) {
			postfix_lexemes.push_back(curr);
		}

		//унарный минус и функции ложим поверх всегда тк наивысший приоритет и нужно получить сначала аргумент функций
		else if (curr.type == LexemeType::UnaryOp || curr.type == LexemeType::Function) {
			opStack.push(curr);
		}

		//бинарная операция с чеком приоритетов 
		else if (curr.type == LexemeType::BinaryOp) {
			while (!opStack.isEmpty()) {
				Lexeme top = opStack.top();
				//скобки имеют мин приоритет
				if (top.type == LexemeType::OpenBracket)
					break;

				bool pop = (top.priority >= curr.priority);
				if (!pop)
					break;

				postfix_lexemes.push_back(opStack.pop());
			}
			opStack.push(curr);
		}

		//открывающие скобки ложатся всегда
		else if (curr.type == LexemeType::OpenBracket) {
			opStack.push(curr);
		}

		//закрывающие скобки вытесняют всё до первой открывающей
		else if (curr.type == LexemeType::CloseBracket) {
			while (!opStack.isEmpty() && opStack.top().type != LexemeType::OpenBracket)
				postfix_lexemes.push_back(opStack.pop());
			if (opStack.isEmpty())
				throw ExpressionError("Excess closing bracket", curr.position);
			opStack.pop(); //чистим скобку открывающую
		}
	}

	while (!opStack.isEmpty()) {
		Lexeme unload = opStack.pop();
		if (unload.type == LexemeType::OpenBracket || unload.type == LexemeType::CloseBracket)
			throw ExpressionError("Brackets error", unload.position);

		postfix_lexemes.push_back(unload);
	}
}

//вывод постфикса
string TPostfix::getStringPostfix() const {
	ostringstream sout;
	for (size_t i = 0; i < postfix_lexemes.size(); i++)
		sout << postfix_lexemes[i].lexeme << " ";

	return sout.str();
}

//калькулэйтинг
double TPostfix::calculate() const {
	if (postfix_lexemes.empty())
		throw ExpressionError("Postfix expression is empty", 0);

	TStack<double> valueStack(postfix_lexemes.size());

	for (size_t i = 0; i < postfix_lexemes.size();i++) {
		const Lexeme& curr = postfix_lexemes[i];

		if (curr.type == LexemeType::Operand) {
			valueStack.push(curr.value);
		}
		else if (curr.type == LexemeType::Variable) {
			int pos = findVariable(curr.lexeme);

			if (pos < 0)
				throw ExpressionError("Unknown variable " + curr.lexeme, curr.position);

			valueStack.push(variable_values[static_cast<size_t>(pos)]);
		}
		else if (curr.type == LexemeType::UnaryOp) {
			if (valueStack.getAmount() < 1)
				throw ExpressionError("Cannot find operand for " + curr.lexeme, curr.position);
			valueStack.push(-valueStack.pop());
		}
		else if (curr.type == LexemeType::Function) {
			if (valueStack.getAmount() < 1)
				throw ExpressionError("Cannot find operand for " + curr.lexeme, curr.position);

			double arg = valueStack.pop();
			double result = 0.0;

			if (curr.lexeme == "sin") {
				result = sin(arg);
			}

			else if (curr.lexeme == "cos") {
				result = cos(arg);
			}

			else if (curr.lexeme == "tg") {
				double cos_check = cos(arg);
				if (abs(cos_check) < 1e-12)
					throw ExpressionError("tg is undefined for cos ~= 0", curr.position);
				result = sin(arg) / cos_check;
			}

			else if (curr.lexeme == "ctg") {
				double sin_check = sin(arg);
				if (abs(sin_check) < 1e-12)
					throw ExpressionError("ctg is undefined for sin ~= 0", curr.position);
				result = cos(arg) / sin_check;
			}

			else if (curr.lexeme == "ln") {
				if (arg <= 0.0)
					throw ExpressionError("ln is undefined for non-positive argument", curr.position);
				result = log(arg);
			}

			valueStack.push(result);
		}
		else if (curr.type == LexemeType::BinaryOp) {
			if (valueStack.getAmount() < 2)
				throw ExpressionError("Cannot find operands for " + curr.lexeme, curr.position);

			double right = valueStack.pop();
			double left = valueStack.pop();

			if (curr.lexeme == "+") {
				valueStack.push(left + right);
			}
			else if (curr.lexeme == "-") {
				valueStack.push(left - right);
			}
			else if (curr.lexeme == "*") {
				valueStack.push(left * right);
			}
			else if (curr.lexeme == "/") {
				if (std::abs(right) <= 1e-12)
					throw ExpressionError("Cannot divide by zero", curr.position);
				valueStack.push(left / right);
			}
		}
	}
	
	if (valueStack.getAmount() != 1)
		throw ExpressionError("Incorrect stack state after calculating", 0);

	return valueStack.top();
}








