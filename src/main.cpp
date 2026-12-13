#include <fstream>
#include <iostream>
#include <print>
#include <string>

#include "ast.hpp"
#include "expr.hpp"
#include "function.hpp"
#include "tokenizer.hpp"
#include "error.hpp"


#define TRY(expr)                                                              \
    ({                                                                         \
        auto tmp = (expr);                                                     \
        if (!tmp)                                                              \
            return std::unexpected(tmp.error());                               \
        *tmp;                                                                  \
    })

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

    using std::istreambuf_iterator;

    std::string code = std::string(istreambuf_iterator<char>(file),
                                   std::istreambuf_iterator<char>());
		Error::addCode(code);

    std::cout << code << '\n';

    int line_number = 1;

    Expr AST = turnIntoAST(tokenize(code), line_number);
    Expected<Expr> execResult = executeAST(AST);
    if (!execResult) {
        std::println(stderr, "{}", execResult.error());
        return 1;
    }
}
