#pragma once

#include "types.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

class Expr {
  private:
  std::optional<int> m_line_number;

  public:
  std::variant<std::monostate, int, double, std::string, std::vector<Expr>, Symbol, LeftParen, RightParen, NewLine> data;

  template<typename T>
	explicit Expr(T value);

  Expr();

  void append(const Expr& toAppend);

  void addLineNum(const int line_number);
};

#include "expr.tpp"


