#include "expr.hpp"

#include <cassert>
#include <optional>
#include <print>
#include <string>
#include <variant>
#include <vector>

#define STRINGIFY(x) #x

Expr::Expr() = default;

void Expr::append(const Expr &toAppend) {
    if (std::holds_alternative<std::monostate>(data)) {
        data = std::vector<Expr>{};
    } else {
        if (std::holds_alternative<std::vector<Expr>>(data)) {
            std::get<std::vector<Expr>>(data).push_back(toAppend);
        }
    }
}

void Expr::addLineNum(const int line_number) {
  assert(!m_line_number);
  m_line_number = line_number;
}
