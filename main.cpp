#include <cctype>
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

using std::istreambuf_iterator;

enum class Type : std::uint8_t {
    Integer,
    String,
    Symbol,
    LeftParen,
    RightParen,
    List,
};

class Expr {
  private:
    std::optional<Type> type;

    std::optional<std::variant<int, std::string, std::vector<Expr>>> data;

  public:
    Expr(Type type) { this->type = type; }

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

    void append(char toAppend) {
        if (!data) {
            data = toAppend;
        } else {
            if (std::holds_alternative<std::string>(data.value())) {
                data = std::get<std::string>(data.value()) + toAppend;
            }
        }
    }

    void append(int toAppend) {
        if (!data) {
            data = toAppend;
        } else {
            if (std::holds_alternative<int>(data.value())) {
                data = (10 * std::get<int>(data.value())) + toAppend;
            }
        }
    }
};

std::vector<Expr> tokenize(const std::string &code) {

    std::vector<Expr> tokens = {Expr(Type::LeftParen)};

    bool stringActive = false;
    bool symbolActive = false;
    bool integerActive = false;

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
        } else if ((std::isalpha(piece) != 0) && !stringActive &&
                   !symbolActive) {
            symbolActive = true;
            current.setType(Type::Symbol);
        } else if ((std::isdigit(piece) != 0) && !stringActive &&
                   !integerActive) {
            integerActive = true;
            current.setType(Type::Integer);

        } else if ((piece == ' ' || piece == ')') && !stringActive) {
            symbolActive = false;
            integerActive = false;
            tokens.push_back(std::move(current));
            current = Expr();
        }

        std::println("string: {} symbol: {} integer: {}", stringActive,
                     symbolActive, integerActive);

        if (stringActive || symbolActive || integerActive) {
            current.append(piece);
        }

        if (piece == '(') {
            tokens.emplace_back(Type::LeftParen);
        }

        if (piece == ')') {
            tokens.emplace_back(Type::RightParen);
        }
    }
    tokens.emplace_back(Type::RightParen);

    return tokens;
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

    auto value = tokenize(code);
}
