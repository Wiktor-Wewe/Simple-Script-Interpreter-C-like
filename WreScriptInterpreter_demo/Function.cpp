#include "Function.h"

Function::Function(const FunctionStmt* declaration, Environment* closure)
    : _declaration(declaration), _closure(closure)
{
}

Value Function::call(Interpreter& interpreter, const std::vector<Value>& arguments)
{
    Environment environment(_closure);

    for (size_t i = 0; i < _declaration->params.size(); i++)
        environment.define(_declaration->params[i], arguments[i]);

    try {
        interpreter._executeBlock(_declaration->body, &environment);
    }
    catch (ReturnException& ret) {
        return ret.value;
    }

    return std::monostate{};
}