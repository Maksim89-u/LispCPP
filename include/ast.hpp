#pragma once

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
                                             const std::vector<Expr> &exprVec);

Expr turnIntoAST(const std::vector<Expr> &exprVec, int& line_number);

bool ifStopRunning(const Expr &expr);

Expected<Expr> executeAST(Expr &AST);
