#include "function.hpp"

#include <cassert>
#include <cmath>
#include <expected>
#include <format>
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include <print>

#include "expr.hpp"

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

using Arguments = std::vector<Expr>;

namespace Function {

auto plus([[maybe_unused]] Mode::Check mode, const Arguments &args)
    -> Expected<void> {

    const int requiredArgs = 3;
    assert(!args.empty());
    assert(std::holds_alternative<Symbol>(args[0].data));
    assert(!std::holds_alternative<std::monostate>(args[1].data));
    assert(!std::holds_alternative<std::monostate>(args[2].data));

    if (!(args.size() == requiredArgs)) {
        return std::unexpected(std::format(
            "ArgumentError: Function \"{}\" requires {} parameters, "
            "but {} were provided",
            std::get<Symbol>(args[0].data)._data, requiredArgs - 1,
            args.size() - 1));
    }

    if (std::holds_alternative<int>(args[1].data) &&
      std::holds_alternative<double>(args[1].data)) {
        return std::unexpected(
            std::format("TypeError: Function parameter 1 of \"{}\" requires "
                        "type \"Integer\", but another type was provided",
                        std::get<Symbol>(args[0].data)._data));
    }

    if (std::holds_alternative<int>(args[2].data) &&
      std::holds_alternative<double>(args[2].data)) {
        return std::unexpected(
            std::format("TypeError: Function parameter 2 of \"{}\" requires "
                        "type \"Integer\", but another type was provided",
                        std::get<Symbol>(args[0].data)._data));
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
    std::cout << result << '\n';
    auto ifResultInt = toIntIfWhole(result);
    if (ifResultInt) {
        return Expr(*ifResultInt);
    }
    return Expr(result);
}

auto plus(const Arguments &args) -> Expected<Expr> {
    TRY(plus(Mode::Check{}, args));
    return plus(Mode::Run{}, args);
}

auto print([[maybe_unused]] Mode::Check mode, const Arguments &args)
    -> Expected<void> {

    assert(args.size() != 0);
    assert(std::holds_alternative<Symbol>(args[0].data));

    for (const Expr &arg : args) {
        assert(!std::holds_alternative<std::monostate>(arg.data));
    }

    if (args.size() == 1) {

        return std::unexpected(std::format(
            "ArgumentError: Function \"{}\" requires {} parameters, "
            "but {} were provided",
            std::get<Symbol>(args[0].data)._data, "infinite", args.size() - 1));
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
                }
                else if constexpr (std::is_same_v<T, std::vector<Expr>>) {
                  std::exit(1);
                }
                else if constexpr (std::is_same_v<T, RightParen> || std::is_same_v<T, LeftParen>) {
                  std::exit(1);
                }
                else if constexpr (std::is_same_v<T, NewLine>) {
									std::exit(1);
                }
                else if constexpr (std::is_same_v<T, Symbol>) {
									std::println("{}", x._data);
                }
                else if constexpr (std::is_same_v<T, double>) {
                  std::cout << std::fixed << std::setprecision(2) << x
                    << '\n';
                }
                else if constexpr (std::is_same_v<T, std::string>) {
									std::println("\"{}\"", x);
                }
                else {
									std::println("{}", x);
                }
            },
            arg.data);
    }
}

auto print(const Arguments &args) -> Expected<Expr> {
    TRY(print(Mode::Check{}, args));
    print(Mode::Run{}, args);
    return Expr(std::monostate{});
}

} // namespace Function

Expected<Expr> executeFunction(Arguments &args) {

  assert(std::holds_alternative<Symbol>(args[0].data));
    std::string_view funcName = std::get<Symbol>(args[0].data)._data;
    if (funcName == "print") {
        return TRY(Function::print(args));
    } else if (funcName == "+") {
        return TRY(Function::plus(args));
    }
    return std::unexpected(
        std::format("Error: there is no such function \"{}\"", funcName));
}
