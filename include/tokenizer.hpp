#pragma once

#include <string>
#include <vector>

#include "expr.hpp"

size_t processString(const std::string &code, size_t index,
                     std::vector<Expr> &tokens);

size_t processNum(const std::string &code, size_t index,
                  std::vector<Expr> &tokens);

size_t processSymbol(const std::string &code, size_t index,
                     std::vector<Expr> &tokens);

std::vector<Expr> tokenize(const std::string &code);
