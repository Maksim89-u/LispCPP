#include "expr.hpp"

#include <optional>
#include <print>
#include <string>
#include <variant>
#include <vector>

#define STRINGIFY(x) #x

Expr::Expr() = default;


void Expr::append(char toAppend) {
    std::string toAppendString;
    toAppendString += toAppend;
    if (std::holds_alternative<std::monostate>(data)) {
        data = toAppendString;
    } else {
        if (std::holds_alternative<std::string>(data)) {
            data = std::string(std::get<std::string>(data) + toAppendString);
        }
    }
}

void Expr::append(int toAppend, bool floating) {
    if (floating) {
        if (!floatingNum) {
            floatingNum = toAppend;

        } else {
            floatingNum = (10 * floatingNum.value()) + toAppend;
        }
    } else if (std::holds_alternative<std::monostate>(data)) {
        data = static_cast<int>(toAppend);
    } else {
        if (std::holds_alternative<int>(data)) {
            data = (10 * std::get<int>(data)) + toAppend;
        }
    }
}

void Expr::append(const Expr &toAppend) {
    if (std::holds_alternative<std::monostate>(data)) {
        data = std::vector<Expr>{};
    } else {
        if (std::holds_alternative<std::vector<Expr>>(data)) {
            std::get<std::vector<Expr>>(data).push_back(toAppend);
        }
    }
}
