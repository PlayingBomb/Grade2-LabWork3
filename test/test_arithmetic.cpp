// тесты для вычисления арифметических выражений

#include <gtest.h>
#include <cmath>
#include <string>
#include "arithmetic.h"

namespace {
    const double zero = 1e-9;
    const double func_zero = 1e-3;
}

//Валидные выражения: форматы чисел и лексер

TEST(ArithmeticValidExpressions, single_integer) {
    TPostfix exp("42");
    EXPECT_EQ(exp.getInfix(), "42");
    EXPECT_NEAR(exp.calculate(), 42.0, zero);
}

TEST(ArithmeticValidExpressions, zero_and_leading_zeros) {
    TPostfix expZero("0");
    EXPECT_NEAR(expZero.calculate(), 0.0, zero);

    TPostfix expLeadingZeros("007");
    EXPECT_NEAR(expLeadingZeros.calculate(), 7.0, zero);
}

TEST(ArithmeticValidExpressions, floating_point_number) {
    TPostfix exp("3.1415");
    EXPECT_NEAR(exp.calculate(), 3.1415, zero);
}

TEST(ArithmeticValidExpressions, exponent_without_sign) {
    TPostfix expLower("1e3");
    EXPECT_NEAR(expLower.calculate(), 1000.0, zero);

    TPostfix expUpper("2E3");
    EXPECT_NEAR(expUpper.calculate(), 2000.0, zero);
}

TEST(ArithmeticValidExpressions, exponent_with_sign) {
    TPostfix expPlus("1e+3");
    EXPECT_NEAR(expPlus.calculate(), 1000.0, zero);

    TPostfix expMinus("1e-3");
    EXPECT_NEAR(expMinus.calculate(), 0.001, zero);
}

TEST(ArithmeticValidExpressions, mixed_float_and_exponent) {
    TPostfix exp1("2.5e-2");
    EXPECT_NEAR(exp1.calculate(), 0.025, zero);

    TPostfix exp2("0.1E+2");
    EXPECT_NEAR(exp2.calculate(), 10.0, zero);
}

TEST(ArithmeticValidExpressions, exponent_adjacent_to_binary_op_without_spaces) {
    TPostfix exp("1e3+2e2");
    EXPECT_NEAR(exp.calculate(), 1200.0, zero);
}

TEST(ArithmeticValidExpressions, whitespace_and_tabs_around_lexemes) {
    TPostfix exp(" \t  12.5 \t  * \t  2 \t ");
    EXPECT_NEAR(exp.calculate(), 25.0, zero);
}

TEST(ArithmeticValidExpressions, double_overflow_throws_expression_error) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("1e309");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );
}

//Валидные выражения: приоритеты, скобки и унарный минус

TEST(ArithmeticValidPriority, multiplication_before_addition) {
    TPostfix exp("2 + 3 * 4");
    EXPECT_NEAR(exp.calculate(), 14.0, zero);
}

TEST(ArithmeticValidPriority, brackets_override_priority) {
    TPostfix exp("(2 + 3) * 4");
    EXPECT_NEAR(exp.calculate(), 20.0, zero);
}

TEST(ArithmeticValidPriority, multiple_subtraction) {
    TPostfix exp("10 - 3 - 2");
    EXPECT_NEAR(exp.calculate(), 5.0, zero);
}

TEST(ArithmeticValidPriority, multiple_division) {
    TPostfix exp("24 / 6 / 2");
    EXPECT_NEAR(exp.calculate(), 2.0, zero);
}

TEST(ArithmeticValidPriority, single_unary_minus_at_start) {
    TPostfix exp("~5");
    EXPECT_NEAR(exp.calculate(), -5.0, zero);
}

TEST(ArithmeticValidPriority, chain_of_unary_minuses) {
    TPostfix expEven("~~5");
    EXPECT_NEAR(expEven.calculate(), 5.0, zero);

    TPostfix expOdd("~~~5");
    EXPECT_NEAR(expOdd.calculate(), -5.0, zero);
}

TEST(ArithmeticValidPriority, unary_minus_priority_over_multiply_and_add) {
    TPostfix exp("10 + ~3 * 2");
    EXPECT_NEAR(exp.calculate(), 4.0, zero);
}

TEST(ArithmeticValidPriority, unary_minus_before_brackets_and_after_binary_op) {
    TPostfix exp("~(2 + 3) * ~4");
    EXPECT_NEAR(exp.calculate(), 20.0, zero);
}

TEST(ArithmeticValidPriority, deep_brackets) {
    TPostfix exp("(((((1 + 2)))))");
    EXPECT_NEAR(exp.calculate(), 3.0, zero);
}

TEST(ArithmeticValidPriority, multiple_independent_brackets) {
    TPostfix exp("(1 + 2) * (3 + 4) / (5 - 3)");
    EXPECT_NEAR(exp.calculate(), 10.5, zero);
}

TEST(ArithmeticValidPriority, complex_mixed_expression) {
    TPostfix exp("1.5e2 / ~3 + (4.5 - 1.5) * 2");
    EXPECT_NEAR(exp.calculate(), -44.0, zero);
}

//Невалидные выражения: ошибки лексера (toLexemes)

TEST(ArithmeticLexerErrors, empty_or_space_only_expression) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("    ");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, operand_starting_with_dot) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp(".5 + 1");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, dot_at_end_of_string) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("5.");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, dot_without_floating_part_before_operator) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("5. + 1");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, second_dot_in_number) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("1.2.3");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 3);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, exponent_without_exp_digits_at_end) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("1e");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("1E+");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 3);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("1e-");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 3);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, invalid_symbol_after_exponent) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("1e*5");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("1e+ 5");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 3);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, floating_exponent_is_invalid) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("1e2.5");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 3);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticLexerErrors, unrecognized_symbols_and_leading_minus) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("2,5");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 1);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("-5");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );
}

//Невалидные выражения: синтаксис и баланс скобок (syntaxCheck)

TEST(ArithmeticSyntaxErrors, starts_with_binary_op_or_close_bracket) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("+ 5");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("* 2");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp(") 1 + 2");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, unfinished_expression_at_operator) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("5 +");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("2 *");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("5 ~");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, empty_brackets) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("()");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("2 + ()");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 4);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, unclosed_open_bracket) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("(1 + 2");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("((1 + 2)");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, excess_close_bracket) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("1 + 2)");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 5);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("(1 + 2))");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 7);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, two_binary_ops_in_row) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("2 + * 3");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 4);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("2 / + 3");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 4);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, two_operands_without_operator) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("2 3");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("1.5 2.5");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 4);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, missing_operator_around_brackets) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("2 (3 + 4)");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("(1 + 2) 3");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 8);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("(1 + 2)(3 + 4)");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 7);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, unary_op_after_operand_or_close_bracket) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("5 ~ 3");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("(1 + 2) ~ 3");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 8);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticSyntaxErrors, invalid_operator_placement_inside_brackets) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("(~)");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("(+3)");
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 1);
                throw;
            }
        },
        ExpressionError
            );
}

//Граничные случаи (calculate)

TEST(ArithmeticEdgeCases, division_by_zero) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("5 / 0");
                exp.calculate();
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );

    EXPECT_THROW(
        {
            try {
                TPostfix exp("10 / (3 - 3)");
                exp.calculate();
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 3);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticEdgeCases, division_by_zero_due_to_zero_double) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("1 / (1e-300 * 1e-300)");
                exp.calculate();
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 2);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticEdgeCases, reuse_set_expression_clears_previous_state) {
    TPostfix exp("2 + 2");
    ASSERT_NEAR(exp.calculate(), 4.0, zero);

    exp.setExpression("3 * 3");
    EXPECT_EQ(exp.getInfix(), "3 * 3");
    EXPECT_NEAR(exp.calculate(), 9.0, zero);
}

TEST(ArithmeticEdgeCases, default_constructor_throws_on_empty_expression) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp;
                exp.calculate();
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 0);
                throw;
            }
        },
        ExpressionError
            );
}

//Функции

TEST(ArithmeticFunctions, sin_basic_values) {
    EXPECT_NEAR(TPostfix("sin(0)").calculate(), 0.0, zero);
    EXPECT_NEAR(TPostfix("sin(1)").calculate(), std::sin(1.0), zero);
    EXPECT_NEAR(TPostfix("sin(1.5707)").calculate(), 1.0, func_zero);
    EXPECT_NEAR(TPostfix("sin(3.1415)").calculate(), 0.0, func_zero);
    EXPECT_NEAR(TPostfix("sin(~1)").calculate(), -std::sin(1.0), zero);
}

TEST(ArithmeticFunctions, cos_basic_values) {
    EXPECT_NEAR(TPostfix("cos(0)").calculate(), 1.0, zero);
    EXPECT_NEAR(TPostfix("cos(1)").calculate(), std::cos(1.0), zero);
    EXPECT_NEAR(TPostfix("cos(3.1415)").calculate(), -1.0, func_zero);
    EXPECT_NEAR(TPostfix("cos(~1)").calculate(), std::cos(-1.0), zero);
}

TEST(ArithmeticFunctions, tg_basic_values) {
    EXPECT_NEAR(TPostfix("tg(0)").calculate(), 0.0, zero);
    EXPECT_NEAR(TPostfix("tg(1)").calculate(), std::tan(1.0), zero);
    EXPECT_NEAR(TPostfix("tg(0.7853)").calculate(), 1.0, func_zero);
    EXPECT_NEAR(TPostfix("tg(~1)").calculate(), std::tan(-1.0), zero);
    EXPECT_NEAR(TPostfix("sin(1) / cos(1)").calculate(), std::tan(1.0), zero);
}

TEST(ArithmeticFunctions, ctg_basic_values) {
    EXPECT_NEAR(TPostfix("ctg(1)").calculate(), 1.0 / std::tan(1.0), zero);
    EXPECT_NEAR(TPostfix("ctg(0.7853)").calculate(), 1.0, func_zero);
    EXPECT_NEAR(TPostfix("ctg(1.5707)").calculate(), 0.0, func_zero);
    EXPECT_NEAR(TPostfix("ctg(~1)").calculate(), 1.0 / std::tan(-1.0), zero);
    EXPECT_NEAR(TPostfix("ctg(1) * tg(1)").calculate(), 1.0, zero);
}

TEST(ArithmeticFunctions, ln_basic_values) {
    EXPECT_NEAR(TPostfix("ln(1)").calculate(), 0.0, zero);
    EXPECT_NEAR(TPostfix("ln(2.7182)").calculate(), 1.0, func_zero);
    EXPECT_NEAR(TPostfix("ln(10)").calculate(), std::log(10.0), zero);
    EXPECT_NEAR(TPostfix("ln(1e-3)").calculate(), std::log(0.001), zero);
    EXPECT_NEAR(TPostfix("ln(10) / ln(2)").calculate(), std::log(10.0) / std::log(2.0), zero);
}

TEST(ArithmeticFunctions, function_results_in_arithmetic_expressions) {
    EXPECT_NEAR(TPostfix("10 / (2 * ctg(1) * tg(1))").calculate(), 5.0, zero);
}

TEST(ArithmeticFunctions, functions_without_brackets) {
    EXPECT_NEAR(TPostfix("sin 0 + 2 * 3").calculate(), 6.0, zero);
}

TEST(ArithmeticFunctions, function_names_register_sensitive) {
    EXPECT_NEAR(TPostfix("SiN(0) + CoS(0)").calculate(), 1.0, zero);
    EXPECT_NEAR(TPostfix("TG(0) + CTG(1)").calculate(), 1.0 / std::tan(1.0), zero);
    EXPECT_NEAR(TPostfix("LN(1)").calculate(), 0.0, zero);
}

TEST(ArithmeticFunctions, in_brackets_function_calls) {
    EXPECT_NEAR(TPostfix("ln(cos(0) + 1)").calculate(), std::log(2.0), zero);
}

TEST(ArithmeticFunctions, functions_with_expression_arguments) {
    EXPECT_NEAR(TPostfix("sin((1 + 2) * 2)").calculate(), std::sin(6.0), zero);
    EXPECT_NEAR(TPostfix("ln((1 + 1) * (1 + 1))").calculate(), std::log(4.0), zero);
}

TEST(ArithmeticFunctions, functions_with_unary_minus_arguments) {
    EXPECT_NEAR(TPostfix("sin(~1)").calculate(), -std::sin(1.0), zero);
    EXPECT_NEAR(TPostfix("ln(~(~2))").calculate(), std::log(2.0), zero);
}

TEST(ArithmeticFunctions, function_priority_with_multiplication_and_division) {
    EXPECT_NEAR(TPostfix("sin(1) / (~cos(1))").calculate(), -std::tan(1.0), zero);
}

TEST(ArithmeticFunctions, spaces_around_function_names_and_arguments) {
    EXPECT_NEAR(TPostfix(" \t sin ( 0 ) \t + \t cos ( 0 ) ").calculate(), 1.0, zero);
    EXPECT_NEAR(TPostfix(" ln ( 1 ) ").calculate(), 0.0, zero);
}

TEST(ArithmeticFunctions, functions_with_exponential_notation_arguments) {
    EXPECT_NEAR(TPostfix("sin(1e-3)").calculate(), std::sin(0.001), zero);
    EXPECT_NEAR(TPostfix("cos(0E0)").calculate(), 1.0, zero);
}

TEST(ArithmeticFunctions, reuse_set_expression_with_functions) {
    TPostfix exp("sin(0)");
    ASSERT_NEAR(exp.calculate(), 0.0, zero);

    exp.setExpression("cos(0)");
    EXPECT_NEAR(exp.calculate(), 1.0, zero);

    exp.setExpression("ln(1)");
    EXPECT_NEAR(exp.calculate(), 0.0, zero);
}

TEST(ArithmeticFunctions, functions_inside_extra_brackets) {
    EXPECT_NEAR(TPostfix("((sin(0)))").calculate(), 0.0, zero);
    EXPECT_NEAR(TPostfix("(sin(0)) + (cos(0))").calculate(), 1.0, zero);
}

TEST(ArithmeticFunctions, deep_brackets_functions) {
    EXPECT_NEAR(
        TPostfix("sin(cos(sin(cos(0))))").calculate(),
        std::sin(std::cos(std::sin(std::cos(0.0)))),
        zero
    );
    EXPECT_NEAR(
        TPostfix("ln(cos(sin(0)) + 1)").calculate(),
        std::log(2.0),
        zero
    );
    EXPECT_NEAR(
        TPostfix("tg(ctg(1) * tg(1))").calculate(),
        std::tan(1.0),
        zero
    );
}

//Переменные

TEST(ArithmeticVariables, variable_value_is_substituted) {
    TPostfix exp("x + 2 * y");
    exp.setVariable("x", 3);
    exp.setVariable("y", 4);
    EXPECT_NEAR(exp.calculate(), 11.0, zero);
}

TEST(ArithmeticVariables, variable_can_be_changed) {
    TPostfix exp("x * x");
    exp.setVariable("x", 3);
    EXPECT_NEAR(exp.calculate(), 9.0, zero);

    exp.setVariable("x", -2);
    EXPECT_NEAR(exp.calculate(), 4.0, zero);
}

TEST(ArithmeticVariables, variables_inside_functions_and_brackets) {
    TPostfix exp("sin(x) + ln(y)");
    exp.setVariable("x", 0);
    exp.setVariable("y", 1);
    EXPECT_NEAR(exp.calculate(), 0.0, zero);
}

TEST(ArithmeticVariables, unknown_variable_throws_on_calculate) {
    EXPECT_THROW(
        {
            try {
                TPostfix exp("2 + a");
                exp.calculate();
            }
            catch (const ExpressionError& err) {
                EXPECT_EQ(err.error_position, 4);
                throw;
            }
        },
        ExpressionError
            );
}

TEST(ArithmeticVariables, get_variables_returns_unique_names_in_order) {
    TPostfix exp("a + b * a + c");
    vector<string> names = exp.getVariables();
    ASSERT_EQ(names.size(), 3);
    EXPECT_EQ(names[0], "a");
    EXPECT_EQ(names[1], "b");
    EXPECT_EQ(names[2], "c");
}

TEST(ArithmeticVariables, variable_names_are_case_sensitive) {
    TPostfix exp("x + X");
    exp.setVariable("x", 1);
    exp.setVariable("X", 2);
    EXPECT_NEAR(exp.calculate(), 3.0, zero);
}

TEST(ArithmeticVariables, variables_are_kept_after_set_expression) {
    TPostfix exp("x + 1");
    exp.setVariable("x", 5);
    EXPECT_NEAR(exp.calculate(), 6.0, zero);

    exp.setExpression("x * 2");
    EXPECT_NEAR(exp.calculate(), 10.0, zero);
}

TEST(ArithmeticVariables, clear_variables_makes_them_unknown) {
    TPostfix exp("x + 1");
    exp.setVariable("x", 5);
    EXPECT_TRUE(exp.hasVariable("x"));

    exp.clearVariables();
    EXPECT_FALSE(exp.hasVariable("x"));
    EXPECT_THROW(exp.calculate(), ExpressionError);
}

TEST(ArithmeticVariables, variable_with_digits_and_underscore) {
    TPostfix exp("x_1 + abc2");
    exp.setVariable("x_1", 2);
    exp.setVariable("abc2", 3);
    EXPECT_NEAR(exp.calculate(), 5.0, zero);
}