#pragma once
#include <vector>
#include "Ast.h"
#include "Environment.h"
#include "Interpreter.h"
#include "Value.h"

class Interpreter;

class Function
{
public:
    Function(const FunctionStmt* declaration, Environment* closure);

    Value call(Interpreter& interpreter, const std::vector<Value>& arguments);

private:
    const FunctionStmt* _declaration;
    Environment* _closure;
};