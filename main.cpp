#include <cassert>
#include <cctype>
#include <cmath>
#include <concepts>
#include <expected>
#include <fstream>
#include <iomanip>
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
    Void,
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
    std::variant<std::monostate, int, double, std::string, std::vector<Expr>>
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

    explicit Expr(Type type) {
        this->type = type;
        if (type == Type::List) {
            data = std::vector<Expr>{};
        }
        if (type == Type::Void) {
            data = std::monostate{};
        }
    }

    // implicit
    Expr(std::vector<Expr> &vec) {
        this->type = Type::List;
        data = vec;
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
        std::string toAppendString;
        toAppendString += toAppend;
        if (std::holds_alternative<std::monostate>(data)) {
            data = toAppendString;
        } else {
            if (std::holds_alternative<std::string>(data)) {
                data =
                    std::string(std::get<std::string>(data) + toAppendString);
            }
        }
    }

    void append(int toAppend, bool floating) {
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

    void floatingDone() {
        assert(floatingNum);
        double floatingNumDouble = floatingNum.value();
        while (floatingNumDouble >= 1) {
            floatingNumDouble = floatingNumDouble * 0.1;
        }
        assert(type);
        assert(type.value() == Type::Integer);
        assert(!std::holds_alternative<std::monostate>(data));

        data = static_cast<double>(std::get<int>(data) + floatingNumDouble);
        type = Type::Double;
    }

    void append(const Expr &toAppend) {
        if (std::holds_alternative<std::monostate>(data)) {
            data = std::vector<Expr>{};
        } else {
            if (std::holds_alternative<std::vector<Expr>>(data)) {
                std::get<std::vector<Expr>>(data).push_back(toAppend);
            }
        }
    }
};

using Arguments = std::vector<Expr>;

template <typename T> using Expected = std::expected<T, std::string>;

namespace Function {

auto plus([[maybe_unused]] Mode::Check mode, const Arguments &args)
    -> Expected<void> {

    const int requiredArgs = 3;
    assert(args.size() != 0);
    assert(args[0].getType() == Type::Symbol);
    assert(std::holds_alternative<std::string>(args[0].data));
    assert(!std::holds_alternative<std::monostate>(args[1].data));
    assert(!std::holds_alternative<std::monostate>(args[2].data));

    if (!(args.size() == requiredArgs)) {
        return std::unexpected(std::format(
            "ArgumentError: Function \"{}\" requires {} parameters, "
            "but {} were provided",
            std::get<std::string>(args[0].data), requiredArgs - 1,
            args.size() - 1));
    }

    if (args[1].getType() != Type::Integer &&
        args[1].getType() != Type::Double) {
        return std::unexpected(
            std::format("TypeError: Function parameter 1 of \"{}\" requires "
                        "type \"Integer\", but another type was provided",
                        std::get<std::string>(args[0].data)));
    }

    if (args[2].getType() != Type::Integer &&
        args[2].getType() != Type::Double) {
        return std::unexpected(
            std::format("TypeError: Function parameter 2 of \"{}\" requires "
                        "type \"Integer\", but another type was provided",
                        std::get<std::string>(args[0].data)));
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
        args[1].data, args[2].data);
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

auto print([[maybe_unused]] Mode::Check mode, const Arguments &args)
    -> Expected<void> {

    assert(args.size() != 0);
    assert(args[0].getType() == Type::Symbol);

    for (const Expr &arg : args) {
        assert(!std::holds_alternative<std::monostate>(arg.data));
    }

    if (args.size() == 1) {

        return std::unexpected(std::format(
            "ArgumentError: Function \"{}\" requires {} parameters, "
            "but {} were provided",
            std::get<std::string>(args[0].data), "infinite", args.size() - 1));
    }

    return {};
}

auto print([[maybe_unused]] Mode::Run mode, const Arguments &args) -> void {
    for (size_t i = 1; i < args.size(); ++i) {
        const Expr &arg = args[i];
        std::visit(
            [](auto &&x) {
                using T = std::decay_t<decltype(x)>;

                if constexpr (std::is_same_v<T, std::monostate>) {
                    std::exit(1);
                } else if constexpr (std::is_same_v<T, std::vector<Expr>>) {
                    std::exit(1);
                } else if constexpr (std::is_same_v<T, double>) {
                    std::cout << std::fixed << std::setprecision(2) << x
                              << '\n';
                } else {
                    std::cout << x << '\n';
                }
            },
            arg.data);
    }
}

auto print(const Arguments &args) -> Expected<Expr> {
    TRY(print(Mode::Check{}, args));
    print(Mode::Run{}, args);
    return Expr(Type::Void);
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
                   !doubleActive && piece != '(') {
            symbolActive = true;
            current.setType(Type::Symbol);
        }
        // std::println("string: {} symbol: {} integer: {}", stringActive,
        //              symbolActive, integerActive);

        if (stringActive || symbolActive) {
            current.append(piece);
        }
        if (integerActive) {
            assert(std::isdigit(static_cast<unsigned char>(piece)));
            current.append(static_cast<int>(piece - '0'), false);
        }

        if (doubleActive && piece != '.') {
            assert(std::isdigit(static_cast<unsigned char>(piece)));
            current.append(static_cast<int>(piece - '0'), true);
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
        if ((expr.getType() != Type::LeftParen) &&
            (expr.getType() != Type::RightParen)) {

            exprList.append(expr);
        }
    }

    return exprList;
}

Expected<Expr> executeFunction(Arguments &args) {

    assert(args[0].getType() == Type::Symbol);
    std::string_view funcName = std::get<std::string>(args[0].data);
    if (funcName == "print") {
        return TRY(Function::print(args));
    } else if (funcName == "+") {
        return TRY(Function::plus(args));
    }
    return std::unexpected(
        std::format("Error: there is no such function \"{}\"", funcName));
}

bool ifStopRunning(const Expr &expr) {
    switch (expr.getType()) {
    case Type::Symbol:
        return false;
        break;

    case Type::List:
        return ifStopRunning(std::get<std::vector<Expr>>(expr.data)[0]);
        break;

    default:
        return true;
        break;
    }
}

Expected<Expr> executeAST(Expr &AST) {
    assert(AST.getType() == Type::List);

    auto exprList = std::get<std::vector<Expr>>(AST.data);

    if ((exprList[0].getType() != Type::Symbol) &&
        (exprList[0].getType() != Type::List)) {
        std::cout << "First Expr isn't symbol on line: " << __LINE__ << '\n';
        std::exit(1);
    }

    Arguments funcArgs;

    for (Expr &expr : exprList) {

        switch (expr.getType()) {

        case Type::List:
            expr = TRY(executeAST(expr));
            funcArgs.push_back(expr);
            break;
        default:
            funcArgs.push_back(expr);
            break;
        }
    }
    Expr funcArgsExpr = Expr(funcArgs);

    if (ifStopRunning(funcArgs)) {

        return funcArgsExpr;
    }

    return executeFunction(funcArgs);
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
    Expected<Expr> execResult = executeAST(AST);
    if (!execResult) {
        std::println(stderr, "{}", execResult.error());
        return 1;
    }
}
