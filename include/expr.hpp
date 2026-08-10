#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

enum class Type : std::uint8_t {
    Integer,
    Double,
    String,
    Symbol,
    LeftParen,
    RightParen,
    List,
    Void,
};

class Expr {
  private:
    std::optional<Type> type;

    std::optional<int> floatingNum;

  public:
    std::variant<std::monostate, int, double, std::string, std::vector<Expr>>
        data;

    template <typename T> Expr(Type type, T valueForData);

    explicit Expr(int num);

    explicit Expr(Type type);

    explicit Expr(std::vector<Expr> &vec);

    explicit Expr(std::string &str, Type type);

    explicit Expr(double num);

    Expr();

    [[nodiscard]]
    Type getType() const;

    void append(char toAppend);

    void append(int toAppend, bool floating);

    void append(const Expr &toAppend);
};

#include "expr.tpp"
