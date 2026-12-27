#include "Parser.h"

#include <cctype>
#include <climits>

#include "Errors.h"

std::unique_ptr<Expression> Parser::Parse(const std::string &text) {
  Parser parser(text);
  auto result = parser.ParseExpression();
  parser.SkipWhitespace();
  if (!parser.AtEnd()) {
    parser.Fail("unexpected trailing characters");
  }
  return result;
}

std::unique_ptr<Expression> Parser::ParseExpression() {
  auto left = ParseTerm();
  for (;;) {
    SkipWhitespace();
    if (AtEnd()) {
      break;
    }
    const char op = Peek();
    if (op != '+' && op != '-') {
      break;
    }
    Next();
    auto right = ParseTerm();
    if (op == '+') {
      left = std::make_unique<Add>(std::move(left), std::move(right));
    } else {
      left = std::make_unique<Subtract>(std::move(left), std::move(right));
    }
  }
  return left;
}

std::unique_ptr<Expression> Parser::ParseTerm() {
  auto left = ParseFactor();
  for (;;) {
    SkipWhitespace();
    if (AtEnd()) {
      break;
    }
    const char op = Peek();
    if (op != '*' && op != '/') {
      break;
    }
    Next();
    auto right = ParseFactor();
    if (op == '*') {
      left = std::make_unique<Multiply>(std::move(left), std::move(right));
    } else {
      left = std::make_unique<Divide>(std::move(left), std::move(right));
    }
  }
  return left;
}

std::unique_ptr<Expression> Parser::ParseFactor() {
  SkipWhitespace();
  if (!AtEnd() && Peek() == '-') {
    Next();
    return std::make_unique<UnaryMinus>(ParseFactor());
  }
  return ParsePrimary();
}

std::unique_ptr<Expression> Parser::ParsePrimary() {
  SkipWhitespace();
  if (AtEnd()) {
    Fail("unexpected end of expression");
  }

  const char c = Peek();
  if (c == '(') {
    Next();
    auto inner = ParseExpression();
    SkipWhitespace();
    Expect(')');
    return inner;
  }
  if (c == 'x') {
    Next();
    return std::make_unique<Variable>();
  }
  if (std::isdigit(static_cast<unsigned char>(c))) {
    return ParseNumber();
  }
  Fail(std::string("unexpected character '") + c + "'");
}

std::unique_ptr<Expression> Parser::ParseNumber() {
  const size_t start = pos_;
  while (!AtEnd() && std::isdigit(static_cast<unsigned char>(Peek()))) {
    Next();
  }
  const std::string digits = text_.substr(start, pos_ - start);

  long long value = 0;
  for (const char digit : digits) {
    value = value * 10 + (digit - '0');
    if (value > static_cast<long long>(INT_MAX)) {
      Fail("constant does not fit into int32: " + digits);
    }
  }
  return std::make_unique<Const>(static_cast<int>(value));
}

void Parser::SkipWhitespace() {
  while (!AtEnd() && std::isspace(static_cast<unsigned char>(Peek()))) {
    ++pos_;
  }
}

char Parser::Peek() const { return text_[pos_]; }

char Parser::Next() { return text_[pos_++]; }

bool Parser::AtEnd() const { return pos_ >= text_.size(); }

void Parser::Expect(const char expected) {
  if (AtEnd() || Peek() != expected) {
    Fail(std::string("expected '") + expected + "'");
  }
  Next();
}

void Parser::Fail(const std::string &message) const {
  throw ParsingError(message + " (at position " + std::to_string(pos_) + ")");
}
