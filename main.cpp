#include <cassert>
#include <cctype>
#include <cmath>
#include <concepts>
#include <expected>
#include <fstream>
#include <iostream>
#include <print>
#include <sstream>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include <algorithm>

#define TRY(expr)                                                              \
    ({                                                                         \
        auto tmp = (expr);                                                     \
        if (!tmp)                                                              \
            return std::unexpected(tmp.error());                               \
        *tmp;                                                                  \
    })

std::optional<int> toIntIfWhole(double x) {
    if (std::trunc(x) == x) {
        return static_cast<int>(x);
    }

    return std::nullopt;
}

template <typename T>
concept IntOrDouble = std::same_as<T, int> || std::same_as<T, double>;

using std::istreambuf_iterator;

enum class Type : std::uint8_t {
    Integer,
    Double,
    String,
    Symbol,
    LeftParen,
    RightParen,
    List,
};

namespace Mode {

struct Check {};

struct Run {};

} // namespace Mode

class Expr {
  private:
    std::optional<Type> type;

    std::optional<int> floatingNum;

  public:
    std::optional<std::variant<int, double, std::string, std::vector<Expr>>>
        data;

    template <typename T> Expr(Type type, T valueForData) {
        this->type = type;
        if (type == Type::List) {
            data = std::vector<Expr>{};
        }
        if (type == Type::Double) {
            data = double(valueForData);
        }
        if (type == Type::Integer) {
            data = int(valueForData);
        }
        data = valueForData;
    }

    Expr(Type type) {
        this->type = type;
        if (type == Type::List) {
            data = std::vector<Expr>{};
        }
    }

    Expr() = default;

    void setType(Type type) {

        if (!this->type) {
            this->type = type;
        } else {
            std::println(stderr, "Error: tried to edit type of existing Expr");
            std::exit(1);
        }
    }

    [[nodiscard]]
    Type getType() const {
        if (!type) {
            std::println(stderr,
                         "Error: \"getType\" called when there was no type");
            std::exit(1);
        }

        return type.value();
    }

    [[nodiscard]]
    std::optional<Type> getTypeNoError() const {
        return type;
    }

    void append(char toAppend) {
        if (!data) {
            data = toAppend;
        } else {
            if (std::holds_alternative<std::string>(data.value())) {
                data = std::get<std::string>(data.value()) + toAppend;
            }
        }
    }

    void append(int toAppend, bool floating = false) {
        if (floating) {
            if (!floatingNum) {
                floatingNum = toAppend;

            } else {
                floatingNum = (10 * floatingNum.value()) + toAppend;
            }
        }
        if (!data) {
            data = static_cast<int>(toAppend);
        } else {
            if (std::holds_alternative<int>(data.value())) {
                data = (10 * std::get<int>(data.value())) + toAppend;
            }
        }
    }

    void floatingDone() {
        assert(floatingNum);
        while (floatingNum > 1) {
            floatingNum = floatingNum.value() * 0.1;
        }
        assert(type);
        assert(type.value() == Type::Integer);
        data = static_cast<double>(std::get<int>(data.value()) +
                                   floatingNum.value());
        type = Type::Double;
    }

    void append(const Expr &toAppend) {
        if (!data) {
            data = std::vector<Expr>{};
        } else {
            if (std::holds_alternative<std::vector<Expr>>(data.value())) {
                std::get<std::vector<Expr>>(data.value()).push_back(toAppend);
            }
        }
    }

    // auto getValue(Type type) {
    //     assert(type != Type::LeftParen || type != Type::RightParen || type !=
    //     Type::List);

    //     switch (type) {
    //     case Type::Symbol:
    //         return std::get<std::string>(data.value());
    //         exit;
    //     case Type::String:
    //         return std::get<std::string>(data.value());
    //         exit;
    //     case Type::Integer:
    //         return std::get<int>(data.value());
    //     }
    // }
};

using Arguments = std::vector<Expr>;

template <typename T> using Expected = std::expected<T, std::string>;

namespace Function {

auto plus([[maybe_unused]] Mode::Check mode, const Arguments &args)
    -> Expected<void> {
    assert(args.size() != 0);
    assert(args[0].getType() == Type::Symbol);
    assert(args[1].data && args[2].data);

    if (!(args.size() == 3)) {
        return std::unexpected(std::format(
            "ArgumentError: Function \"{}\" requires 2 parameters, "
            "but {} were provided",
            std::get<std::string>(args[0].data.value()), args.size() - 1));
    }

    if (args[1].getType() != Type::Integer) {
        return std::unexpected(
            std::format("TypeError: Function parameter 1 of \"{}\" requires "
                        "type \"Integer\", but another type was provided",
                        std::get<std::string>(args[0].data.value())));
    }

    if (args[2].getType() != Type::Integer) {
        return std::unexpected(
            std::format("TypeError: Function parameter 2 of \"{}\" requires "
                        "type \"Integer\", but another type was provided",
                        std::get<std::string>(args[0].data.value())));
    }

    return {};
}

auto plus([[maybe_unused]] Mode::Run mode, const Arguments &args) -> Expr {

    double result;
    std::visit(
        [&result](const auto &x, const auto &y) {
            using T = std::remove_cvref_t<decltype(x)>;
            using U = std::remove_cvref_t<decltype(y)>;

            if constexpr (IntOrDouble<T> && IntOrDouble<U>) {

                result = x + y;
            }
        },
        args[1].data.value(), args[2].data.value());
    auto ifResultInt = toIntIfWhole(result);
    if (ifResultInt) {
        return Expr(Type::Integer, ifResultInt.value());
    }
    return Expr(Type::Double, result);
}

auto plus(const Arguments &args) -> Expected<Expr> {
    TRY(plus(Mode::Check{}, args));
    return plus(Mode::Run{}, args);
}

} // namespace Function

std::vector<Expr> tokenize(const std::string &code) {

    std::vector<Expr> tokens = {};

    bool stringActive = false;
    bool symbolActive = false;
    bool integerActive = false;
    bool doubleActive = false;

    Expr current;

    for (size_t i = 0; i < code.size(); i++) {
        char piece = code.at(i);

        // TODO: Add escape character support
        if (piece == '"') {
            if (stringActive) {
                stringActive = false;
                tokens.push_back(std::move(current));
                current = Expr();
            } else {
                stringActive = true;
                current.setType(Type::String);
            }
        } else if ((std::isdigit(piece) != 0) && !stringActive &&
                   !integerActive && !doubleActive) {
            integerActive = true;
            current.setType(Type::Integer);
        } else if (piece == '.' && integerActive) {
            integerActive = false;
            doubleActive = true;

        } else if ((piece == ' ' || piece == ')') && !stringActive) {
            symbolActive = false;
            integerActive = false;
            if (doubleActive) {
                current.floatingDone();
            }
            doubleActive = false;
            if (current.getTypeNoError()) {
                tokens.push_back(std::move(current));
            }
            current = Expr();
        } else if (!stringActive && !symbolActive && !integerActive &&
                   !doubleActive) {
            symbolActive = true;
            current.setType(Type::Symbol);
        }
        std::println("string: {} symbol: {} integer: {}", stringActive,
                     symbolActive, integerActive);

        if (stringActive || symbolActive || integerActive) {
            current.append(piece);
        }
        if (doubleActive && piece != '.') {
            current.append(piece, true);
        }

        if (piece == '(') {
            tokens.emplace_back(Type::LeftParen);
        }

        if (piece == ')') {
            tokens.emplace_back(Type::RightParen);
        }
    }

    return tokens;
}

std::pair<std::vector<Expr>, size_t> getList(size_t startIndex,
                                             const std::vector<Expr> &exprVec) {

    int startParens = 0;
    int endParens = 0;

    std::vector<Expr> list;

    if (exprVec.at(startIndex).getType() != Type::LeftParen) {
        std::println(stderr, "Error from function \"getList\": \"startIndex\" "
                             "isnt the index of a \"LeftParen\" type");
        std::exit(1);
    }

    for (size_t i = startIndex; i < exprVec.size(); i++) {
        const Expr &expr = exprVec.at(i);

        switch (expr.getType()) {
        case Type::LeftParen:
            startParens++;
            break;

        case Type::RightParen:
            endParens++;
            break;
        }

        if (startParens == endParens && (startParens + endParens) != 0) {
            return std::make_pair(list, i);
        }
        if (i != startIndex) {
            list.push_back(expr);
        }
    }

    std::println(stderr, "Error from function \"getList\": Number of \"(\" "
                         "isn't equivelent to the number of \")\"");
    std::exit(1);
}

Expr turnIntoAST(const std::vector<Expr> &exprVec) {
    Expr exprList = Expr(Type::List);

    for (size_t i = 0; i < exprVec.size(); i++) {
        const Expr &expr = exprVec.at(i);

        if (expr.getType() == Type::LeftParen) {
            auto [list, index] = getList(i, exprVec);
            exprList.append(turnIntoAST(list));
            i = index;
        }

        exprList.append(expr);
    }

    return exprList;
}

int main(int argc, char *argv[]) {

    if (argc == 1) {

        std::println("Not enough arguments");
        return 1;
    }

    if (argc > 2) {
        std::println("Too many arguments");
        return 1;
    }

    std::ifstream file(argv[1]);

    std::string code = std::string(istreambuf_iterator<char>(file),
                                   std::istreambuf_iterator<char>());

    std::erase(code, '\n');

    std::cout << code << '\n';

    Expr AST = turnIntoAST(tokenize(code));
}
