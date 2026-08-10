#pragma once

#include <expected>
#include <optional>
#include <string>
#include <vector>

#include "expr.hpp"

template <typename T> using Expected = std::expected<T, std::string>;

std::optional<int> toIntIfWhole(double x);

template <typename T>
concept IntOrDouble = std::same_as<T, int> || std::same_as<T, double>;

namespace Mode {

struct Check {};

struct Run {};

} // namespace Mode

using Arguments = std::vector<Expr>;

template <typename T> using Expected = std::expected<T, std::string>;

namespace Function {

auto plus([[maybe_unused]] Mode::Check mode, const Arguments &args)
    -> Expected<void>;

auto plus([[maybe_unused]] Mode::Run mode, const Arguments &args) -> Expr;

auto plus(const Arguments &args) -> Expected<Expr>;

auto print([[maybe_unused]] Mode::Check mode, const Arguments &args)
    -> Expected<void>;

auto print([[maybe_unused]] Mode::Run mode, const Arguments &args) -> void;

auto print(const Arguments &args) -> Expected<Expr>;

} // namespace Function

Expected<Expr> executeFunction(Arguments &args);
