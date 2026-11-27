#include "ast.hpp"

#include <cassert>
#include <iostream>
#include <print>
#include <utility>
#include <vector>

#include "expr.hpp"
#include "function.hpp"

#define TRY(expr)                                                              \
    ({                                                                         \
        auto tmp = (expr);                                                     \
        if (!tmp)                                                              \
            return std::unexpected(tmp.error());                               \
        *tmp;                                                                  \
    })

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
    // std::println("{}", exprVec.size());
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

    if (ifStopRunning(funcArgsExpr)) {

        return funcArgsExpr;
    }

    return executeFunction(funcArgs);
}
