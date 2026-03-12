#pragma once
#include <variant>
#include <string>

class Function;

using Value = std::variant <
    std::monostate,
    double,
    bool,
    std::shared_ptr<Function>
>;

class ReturnException
{
public:
    Value value;

    ReturnException(Value value)
        : value(std::move(value)) {
    }
};