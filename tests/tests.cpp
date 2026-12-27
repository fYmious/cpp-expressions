#include <iostream>
#include <memory>
#include <sstream>

#include "Errors.h"
#include "Expression.h"
#include "Parser.h"

namespace {

int failures = 0;

void Check(const bool condition, const std::string &description) {
  if (!condition) {
    std::cerr << "FAILED: " << description << '\n';
    ++failures;
  } else {
    std::cout << "ok: " << description << '\n';
  }
}

std::unique_ptr<Expression> MakeSampleExpression() {
  return std::make_unique<Subtract>(
      std::make_unique<Multiply>(std::make_unique<Const>(2),
                                 std::make_unique<Variable>()),
      std::make_unique<Const>(3));
}

void TestEvaluateAndToString() {
  const auto expr = MakeSampleExpression();
  Check(expr->Evaluate(5) == 7, "(2*x - 3) at x=5 equals 7");
  Check(expr->ToString() == "((2 * x) - 3)",
        "ToString produces fully-parenthesized form");

  std::ostringstream out;
  out << *expr;
  Check(out.str() == expr->ToString(), "operator<< matches ToString");
}

void TestEquals() {
  const Expression &a = *MakeSampleExpression();
  const auto aOwner = MakeSampleExpression();
  const auto bOwner = MakeSampleExpression();
  Check(*aOwner == *bOwner, "identical trees compare equal");

  const auto swapped = std::make_unique<Subtract>(
      std::make_unique<Multiply>(std::make_unique<Variable>(),
                                 std::make_unique<Const>(2)),
      std::make_unique<Const>(3));
  Check(*aOwner != *swapped, "operand order matters for equality");
  (void)a;
}

void TestParser() {
  const auto expr = Parser::Parse("x * (x - 2) * x + 1");
  Check(expr->Evaluate(3) == 10, "parsed expression evaluates correctly");

  const auto unary = Parser::Parse("-x + 5");
  Check(unary->Evaluate(2) == 3, "unary minus parses and evaluates correctly");

  bool threw = false;
  try {
    Parser::Parse("1 + (2 * 3");
  } catch (const ParsingError &) {
    threw = true;
  }
  Check(threw, "unbalanced parentheses raise ParsingError");
}

void TestErrors() {
  const auto divByZero = Parser::Parse("1 / (x - x)");
  bool threw = false;
  try {
    divByZero->Evaluate(0);
  } catch (const EvaluationError &e) {
    threw = std::string(e.what()).find("division by zero") != std::string::npos;
  }
  Check(threw, "division by zero raises EvaluationError");

  const auto overflowing = Parser::Parse("1000000*x*x*x*x*x/(x-1)");
  bool overflowed = false;
  try {
    overflowing->Evaluate(5);
  } catch (const EvaluationError &e) {
    overflowed = std::string(e.what()).find("overflow") != std::string::npos;
  }
  Check(overflowed, "large products raise overflow EvaluationError");
}

} // namespace

int main() {
  TestEvaluateAndToString();
  TestEquals();
  TestParser();
  TestErrors();

  if (failures > 0) {
    std::cerr << failures << " check(s) failed\n";
    return 1;
  }
  std::cout << "All checks passed\n";
  return 0;
}
