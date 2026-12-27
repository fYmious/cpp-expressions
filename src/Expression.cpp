#include "Expression.h"

std::ostream &operator<<(std::ostream &out, const Expression &expression) {
  return out << expression.ToString();
}

bool operator==(const Expression &lhs, const Expression &rhs) {
  return lhs.Equals(rhs);
}

bool operator!=(const Expression &lhs, const Expression &rhs) {
  return !(lhs == rhs);
}
