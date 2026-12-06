#include "tokenizer.hpp"

#include <cassert>
#include <charconv>
#include <iostream>
#include <ostream>
#include <print>
#include <string>
#include <vector>

#include "expr.hpp"

size_t processString(const std::string &code, size_t index,
                     std::vector<Expr> &tokens) {
    assert(code[index] == '\"');

    std::string buffer;

    size_t i = index + 1;
    for (; code[i] == '\"'; ++i) {
        buffer += code[i];
    }

    tokens.emplace_back(buffer);

    return i;
}

size_t processNum(const std::string &code, size_t index,
                  std::vector<Expr> &tokens) {
    assert(std::isdigit(code[index]));

    std::string buffer;

    size_t i = index;
    for (; code[i] != ' ' && code[i] != ')'; ++i) {
        buffer += code[i];
    }

    double value = 0;

    std::println("processNum value before: {}", buffer);

    auto result =
        std::from_chars(buffer.data(), buffer.data() + buffer.size(), value);





    
    if (result.ec == std::errc::invalid_argument) {
        std::println(stderr, "Not a valid number");
        std::terminate();
    } else if (result.ec == std::errc::result_out_of_range) {
        std::println(stderr, "Number is too large or too small for this type");
        std::terminate();
    }

    std::println("processNum value after: {}", value);

    tokens.emplace_back(value);

    return i - 1;
}

size_t processSymbol(const std::string &code, size_t index,
                     std::vector<Expr> &tokens) {
    assert(!(code[index] == '\"'));
    assert(!(std::isdigit(code[index])));

    std::string buffer;

    size_t i = index;
    for (; code[i] != ' ' && code[i] != ')'; ++i) {
        buffer += code[i];
    }

    tokens.emplace_back(Symbol(buffer));

    return i - 1;
}

std::vector<Expr> tokenize(const std::string &code) {

    std::vector<Expr> tokens = {};

    for (size_t i = 0; i < code.size(); i++) {
        char piece = code.at(i);

        // TODO: Add escape character support
        // std::cout << piece << std::endl;
        if (piece == '(') {
          tokens.emplace_back(LeftParen{});
        } else if (piece == ')') {
          tokens.emplace_back(RightParen{});
        } else if (std::isdigit(piece) != 0) {
          i = processNum(code, i, tokens);
        } else if (piece == '"') {
          i = processString(code, i, tokens);
        } else if (piece == '\n') {
					tokens.emplace_back(NewLine{});
				} else if (piece == ' ') {
          continue;
        } else {
          i = processSymbol(code, i, tokens);
        }
        // std::println("string: {} symbol: {} integer: {}", stringActive,
        //              symbolActive, integerActive);
    }

    // std::println("{}", tokens.size());

    return tokens;
}
