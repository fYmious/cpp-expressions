#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

#include "Errors.h"
#include "Expression.h"
#include "Parser.h"

namespace {

void PrintUsage(const char *programName) {
  std::cerr << "Usage: " << programName << " \"expression\" [x1 x2]\n"
            << "  expression -- e.g. \"1000000*x*x*x*x*x/(x-1)\"\n"
            << "  x1, x2     -- inclusive range for x (default: -5 5)\n";
}

} // namespace

int main(const int argc, char **argv) {
  if (argc < 2) {
    PrintUsage(argv[0]);
    return 1;
  }

  const std::string exprText = argv[1];
  int x1 = -5;
  int x2 = 5;

  try {
    if (argc > 2)
      x1 = std::stoi(argv[2]);
    if (argc > 3)
      x2 = std::stoi(argv[3]);
  } catch (const std::exception &) {
    std::cerr << "x1/x2 must be integers\n";
    return 1;
  }

  if (x1 > x2) {
    std::cerr << "x1 must not be greater than x2\n";
    return 1;
  }

  std::unique_ptr<Expression> expression;
  try {
    expression = Parser::Parse(exprText);
  } catch (const ParsingError &error) {
    std::cerr << "Parsing error: " << error.what() << '\n';
    return 1;
  }

  std::cout << "Expression: " << *expression << "\n\n";
  std::cout << "x\tf\n";
  for (int x = x1; x <= x2; ++x) {
    std::cout << x << '\t';
    try {
      std::cout << expression->Evaluate(x);
    } catch (const EvaluationError &error) {
      std::cout << error.what();
    }
    std::cout << '\n';
  }

  return 0;
}
