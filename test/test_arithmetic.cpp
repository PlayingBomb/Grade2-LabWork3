// тесты для вычисления арифметических выражений

#include <gtest.h>
#include <cmath>
#include <string>
#include "arithmetic.h"

namespace {
    const double zero = 1e-9;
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
                TPostfix exp("2 + a");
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