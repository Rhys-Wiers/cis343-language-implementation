#pragma once
#include <memory>
#include <string>
#include <variant>

class Callable;

using Value = std::variant<std::monostate, double, std::string, bool, std::shared_ptr<Callable>>;

bool is_truthy(const Value &val);
bool is_equal(const Value &a, const Value &b);
std::string to_string(const Value &val);
