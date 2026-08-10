#include "expr.hpp"

#include <optional>
#include <print>
#include <string>
#include <variant>
#include <vector>

#define STRINGIFY(x) #x

Expr::Expr() = default;

Expr::Expr(Type type) {
    this->type = type;
    if (type == Type::List) {
        data = std::vector<Expr>{};
    }
    if (type == Type::Void) {
        data = std::monostate{};
    }
}

Expr::Expr(std::vector<Expr> &vec) {
    this->type = Type::List;
    data = vec;
}

Expr::Expr(std::string &str, Type type) {
    if (type == Type::String || type == Type::Symbol) {
        data = str;
        this->type = type;
    } else {
        std::println(
            stderr,
            "If you pass a string to the \"{}\" class constructor, the "
            "type has to be either \"{}\" or \"{}\"",
            STRINGIFY(Expr), STRINGIFY(Type::Symbol), STRINGIFY(Type::String));
        std::terminate();
    }
}

Expr::Expr(double num) {
    data = num;
    this->type = Type::Double;
}

Expr::Expr(int num) {
    data = num;
    this->type = Type::Integer;
}

Type Expr::getType() const {
    if (!type) {
        std::println(stderr,
                     "Error: \"getType\" called when there was no type");
        std::exit(1);
    }

    return type.value();
}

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
