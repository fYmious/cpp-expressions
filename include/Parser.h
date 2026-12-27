#pragma once

#include <memory>
#include <string>

#include "Expression.h"

class Parser {
public:
  static std::unique_ptr<Expression> Parse(const std::string &text);

private:
  explicit Parser(const std::string &text) : text_(text), pos_(0) {}

  std::unique_ptr<Expression> ParseExpression();
  std::unique_ptr<Expression> ParseTerm();
  std::unique_ptr<Expression> ParseFactor();
  std::unique_ptr<Expression> ParsePrimary();
  std::unique_ptr<Expression> ParseNumber();

  void SkipWhitespace();
  [[nodiscard]] char Peek() const;
  char Next();
  [[nodiscard]] bool AtEnd() const;
  void Expect(char expected);
  [[noreturn]] void Fail(const std::string &message) const;

  const std::string &text_;
  size_t pos_;
};
