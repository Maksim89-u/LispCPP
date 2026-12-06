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

    if (!std::holds_alternative<LeftParen>(exprVec.at(startIndex).data)) {
        std::println(stderr, "Error from function \"getList\": \"startIndex\" "
                             "isnt the index of a \"LeftParen\" type");
        std::exit(1);
    }

    for (size_t i = startIndex; i < exprVec.size(); i++) {
        const Expr &expr = exprVec.at(i);

        if (std::holds_alternative<LeftParen>(expr.data)) {
          startParens++;
        }
        if (std::holds_alternative<RightParen>(expr.data)) {
          startParens++;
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

Expr turnIntoAST(const std::vector<Expr> &exprVec, int& line_number) {
    // std::println("{}", exprVec.size());
    Expr exprList = Expr(std::vector<Expr>{});

    for (size_t i = 0; i < exprVec.size(); i++) {
        Expr expr = exprVec.at(i);

        if (std::holds_alternative<LeftParen>(expr.data)) {
            auto [list, index] = getList(i, exprVec);
            exprList.append(turnIntoAST(list, line_number));
            i = index;
        }
      
        else if (std::holds_alternative<NewLine>(expr.data)) {
          ++line_number;
        }
      
        else if ((!std::holds_alternative<LeftParen>(expr.data)) &&
					(!std::holds_alternative<RightParen>(expr.data))) {
					expr.addLineNum(line_number);
          exprList.append(expr);
        }
    }

    return exprList;
} 

bool ifStopRunning(const Expr &expr) {
    if (std::holds_alternative<Symbol>(expr.data)) {
        return false;
    }
		if (std::holds_alternative<std::vector<Expr>>(expr.data)) {
        return ifStopRunning(std::get<std::vector<Expr>>(expr.data)[0]);
    }
    else {
        return true;
    }
}

Expected<Expr> executeAST(Expr &AST) {
  assert(std::holds_alternative<std::vector<Expr>>(AST.data));

    auto exprList = std::get<std::vector<Expr>>(AST.data);

  if ((!std::holds_alternative<Symbol>(exprList[0].data)) &&
    (!std::holds_alternative<std::vector<Expr>>(exprList[0].data))) {
        std::cout << "First Expr isn't symbol on line: " << __LINE__ << '\n';
        std::exit(1);
    }

    Arguments funcArgs;

    for (Expr &expr : exprList) {
			  if (std::holds_alternative<std::vector<Expr>>(expr.data)) {
            expr = TRY(executeAST(expr));
            funcArgs.push_back(expr);
        }
        else {
            funcArgs.push_back(expr);
        }
    }
    Expr funcArgsExpr = Expr(funcArgs);

    if (ifStopRunning(funcArgsExpr)) {

        return funcArgsExpr;
    }

    return executeFunction(funcArgs);
}
