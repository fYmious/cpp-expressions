#pragma once

#include "Errors.h"
#include <climits>

inline int CheckedAdd(const int a, const int b) {
  const long long result = static_cast<long long>(a) + static_cast<long long>(b);
  if (result < INT_MIN || result > INT_MAX) {
    throw EvaluationError("overflow");
  }
  return static_cast<int>(result);
}

inline int CheckedSubtract(const int a, const int b) {
  const long long result = static_cast<long long>(a) - static_cast<long long>(b);
  if (result < INT_MIN || result > INT_MAX) {
    throw EvaluationError("overflow");
  }
  return static_cast<int>(result);
}

inline int CheckedMultiply(const int a, const int b) {
  const long long result = static_cast<long long>(a) * static_cast<long long>(b);
  if (result < INT_MIN || result > INT_MAX) {
    throw EvaluationError("overflow");
  }
  return static_cast<int>(result);
}

inline int CheckedDivide(const int a, const int b) {
  if (b == 0) {
    throw EvaluationError("division by zero");
  }
  if (a == INT_MIN && b == -1) {
    throw EvaluationError("overflow");
  }
  return a / b;
}

inline int CheckedNegate(const int a) {
  if (a == INT_MIN) {
    throw EvaluationError("overflow");
  }
  return -a;
}
