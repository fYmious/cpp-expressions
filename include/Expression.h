#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <typeinfo>

#include "Checked.h"

class Expression {
public:
  [[nodiscard]] virtual int Evaluate(int x) const = 0;

  [[nodiscard]] virtual double EvaluateDouble(double x) const = 0;

  [[nodiscard]] virtual std::string ToString() const = 0;
  [[nodiscard]] virtual bool Equals(const Expression &other) const = 0;
  virtual ~Expression() = default;
};

std::ostream &operator<<(std::ostream &out, const Expression &expression);
bool operator==(const Expression &lhs, const Expression &rhs);
bool operator!=(const Expression &lhs, const Expression &rhs);

class Const final : public Expression {
public:
  explicit Const(const int value) : value_(value) {}

  [[nodiscard]] int Evaluate(int /*x*/) const override { return value_; }
  [[nodiscard]] double EvaluateDouble(double /*x*/) const override {
    return value_;
  }
  [[nodiscard]] std::string ToString() const override { return std::to_string(value_); }

  [[nodiscard]] bool Equals(const Expression &other) const override {
    const auto *casted = dynamic_cast<const Const *>(&other);
    return casted != nullptr && casted->value_ == value_;
  }

private:
  int value_;
};

class Variable final : public Expression {
public:
  Variable() = default;

  [[nodiscard]] int Evaluate(const int x) const override { return x; }
  [[nodiscard]] double EvaluateDouble(const double x) const override { return x; }
  [[nodiscard]] std::string ToString() const override { return "x"; }

  [[nodiscard]] bool Equals(const Expression &other) const override {
    return dynamic_cast<const Variable *>(&other) != nullptr;
  }
};

class UnaryMinus final : public Expression {
public:
  explicit UnaryMinus(std::unique_ptr<Expression> operand)
      : operand_(std::move(operand)) {}

  [[nodiscard]] int Evaluate(const int x) const override {
    return CheckedNegate(operand_->Evaluate(x));
  }
  [[nodiscard]] double EvaluateDouble(const double x) const override {
    return -operand_->EvaluateDouble(x);
  }
  [[nodiscard]] std::string ToString() const override {
    return "(-" + operand_->ToString() + ")";
  }

  [[nodiscard]] bool Equals(const Expression &other) const override {
    const auto *casted = dynamic_cast<const UnaryMinus *>(&other);
    return casted != nullptr && operand_->Equals(*casted->operand_);
  }

private:
  std::unique_ptr<Expression> operand_;
};

class BinaryOperation : public Expression {
public:
  BinaryOperation(std::unique_ptr<Expression> left,
                  std::unique_ptr<Expression> right, const char symbol)
      : left_(std::move(left)), right_(std::move(right)), symbol_(symbol) {}

  [[nodiscard]] std::string ToString() const override {
    return "(" + left_->ToString() + " " + symbol_ + " " + right_->ToString() +
           ")";
  }

  [[nodiscard]] bool Equals(const Expression &other) const override {
    const auto *casted = dynamic_cast<const BinaryOperation *>(&other);
    return casted != nullptr && typeid(*this) == typeid(*casted) &&
           left_->Equals(*casted->left_) && right_->Equals(*casted->right_);
  }

protected:
  std::unique_ptr<Expression> left_;
  std::unique_ptr<Expression> right_;

private:
  char symbol_;
};

class Add final : public BinaryOperation {
public:
  Add(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
      : BinaryOperation(std::move(left), std::move(right), '+') {}

  [[nodiscard]] int Evaluate(const int x) const override {
    return CheckedAdd(left_->Evaluate(x), right_->Evaluate(x));
  }
  [[nodiscard]] double EvaluateDouble(const double x) const override {
    return left_->EvaluateDouble(x) + right_->EvaluateDouble(x);
  }
};

class Subtract final : public BinaryOperation {
public:
  Subtract(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
      : BinaryOperation(std::move(left), std::move(right), '-') {}

  [[nodiscard]] int Evaluate(const int x) const override {
    return CheckedSubtract(left_->Evaluate(x), right_->Evaluate(x));
  }
  [[nodiscard]] double EvaluateDouble(const double x) const override {
    return left_->EvaluateDouble(x) - right_->EvaluateDouble(x);
  }
};

class Multiply final : public BinaryOperation {
public:
  Multiply(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
      : BinaryOperation(std::move(left), std::move(right), '*') {}

  [[nodiscard]] int Evaluate(const int x) const override {
    return CheckedMultiply(left_->Evaluate(x), right_->Evaluate(x));
  }
  [[nodiscard]] double EvaluateDouble(const double x) const override {
    return left_->EvaluateDouble(x) * right_->EvaluateDouble(x);
  }
};

class Divide final : public BinaryOperation {
public:
  Divide(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
      : BinaryOperation(std::move(left), std::move(right), '/') {}

  [[nodiscard]] int Evaluate(const int x) const override {
    return CheckedDivide(left_->Evaluate(x), right_->Evaluate(x));
  }
  [[nodiscard]] double EvaluateDouble(const double x) const override {
    return left_->EvaluateDouble(x) / right_->EvaluateDouble(x);
  }
};
