#pragma once

#include <stdexcept>
#include <string>

class ParsingError : public std::runtime_error {
public:
  explicit ParsingError(const std::string &message)
      : std::runtime_error(message) {}
};

class EvaluationError : public std::runtime_error {
public:
  explicit EvaluationError(const std::string &message)
      : std::runtime_error(message) {}
};
