#pragma once

#include "types.hpp"

#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

class Expr {
  private:
    std::optional<int> floatingNum;

  public:
  std::variant<std::monostate, int, double, std::string, std::vector<Expr>, Symbol, LeftParen, RightParen> data;

  template<typename T>
	explicit Expr(T value);

  Expr();

  void append(char toAppend);
	
  void append(int toAppend, bool floating);

  void append(const Expr &toAppend);
};

#include "expr.tpp"


