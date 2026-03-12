#include "Interpreter.h"

void Interpreter::interpret(const std::vector<std::unique_ptr<Stmt>>& statements)
{
    try {
        for (const auto& stmt : statements)
            _execute(stmt.get());
    }
    catch (std::exception& e) {
        printf("Runtime error: %s\n", e.what());
    }
}

Environment Interpreter::getGlobals()
{
    return _globals;
}

void Interpreter::_execute(const Stmt* stmt)
{
    if (auto expr = dynamic_cast<const ExpressionStmt*>(stmt)) {
        _evaluate(expr->expression.get());
        return;
    }

    if (auto var = dynamic_cast<const VarStmt*>(stmt)) {
        Value value = std::monostate{};
        if (var->initializer)
            value = _evaluate(var->initializer.get());

        _environment->define(var->name, value);
        return;
    }

    if (auto block = dynamic_cast<const BlockStmt*>(stmt)) {
        Environment environment(_environment);
        _executeBlock(block->statements, &environment);
        return;
    }

    if (auto ifStmt = dynamic_cast<const IfStmt*>(stmt)) {
        if (std::get<bool>(_evaluate(ifStmt->condition.get())))
            _execute(ifStmt->thenBranch.get());
        else if (ifStmt->elseBranch)
            _execute(ifStmt->elseBranch.get());
        return;
    }

    if (auto whileStmt = dynamic_cast<const WhileStmt*>(stmt)) {
        while (std::get<bool>(_evaluate(whileStmt->condition.get())))
            _execute(whileStmt->body.get());
        return;
    }

    if (auto ret = dynamic_cast<const ReturnStmt*>(stmt)) {
        Value value = std::monostate{};
        if (ret->value)
            value = _evaluate(ret->value.get());
        throw ReturnException(value);
    }

    if (auto function = dynamic_cast<const FunctionStmt*>(stmt)) {
        auto fn = std::make_shared<Function>(function, _environment);
        _environment->define(function->name, fn);
        return;
    }
}

Value Interpreter::_evaluate(const Expr* expr)
{
    if (auto unary = dynamic_cast<const UnaryExpr*>(expr))
        return _visitUnaryExpr(unary);

    if (auto call = dynamic_cast<const CallExpr*>(expr))
        return _visitCallExpr(call);

	if (auto binary = dynamic_cast<const BinaryExpr*>(expr))
		return _visitBinaryExpr(binary);

	if (auto literal = dynamic_cast<const LiteralExpr*>(expr))
		return literal->value;

    if (auto var = dynamic_cast<const VariableExpr*>(expr))
        return _environment->get(var->name);

    if (auto assign = dynamic_cast<const AssignExpr*>(expr)) {
        Value value = _evaluate(assign->value.get());
        _environment->assign(assign->name, value);
        return value;
    }

	//throw std::runtime_error("Unknown expression");
	printf("Unknown expression\n");
	return Value();
}

Value Interpreter::_visitBinaryExpr(const BinaryExpr* expr)
{
    Value left = _evaluate(expr->left.get());
    Value right = _evaluate(expr->right.get());

    switch (expr->op.type)
    {
    case TokenType::PLUS:
        return std::get<double>(left) + std::get<double>(right);
    case TokenType::MINUS:
        return std::get<double>(left) - std::get<double>(right);
    case TokenType::STAR:
        return std::get<double>(left) * std::get<double>(right);
    case TokenType::SLASH:
        return std::get<double>(left) / std::get<double>(right);

    case TokenType::GREATER:
        return std::get<double>(left) > std::get<double>(right);
    case TokenType::LESS:
        return std::get<double>(left) < std::get<double>(right);
    case TokenType::EQUAL_EQUAL:
        return left == right;
    case TokenType::BANG_EQUAL:
        return left != right;

    default:
        throw std::runtime_error("Invalid operator");
    }
}

void Interpreter::_executeBlock(const std::vector<std::unique_ptr<Stmt>>& statements, Environment* environment)
{
    Environment* previous = _environment;

    try {
        _environment = environment;

        for (const auto& stmt : statements)
            _execute(stmt.get());
    }
    catch (...) {
        _environment = previous;
        throw;
    }

    _environment = previous;
}

Value Interpreter::_visitUnaryExpr(const UnaryExpr* expr)
{
    Value right = _evaluate(expr->right.get());

    switch (expr->op.type)
    {
    case TokenType::MINUS:
        return -std::get<double>(right);
    case TokenType::BANG:
        return !std::get<bool>(right);
    default:
        throw std::runtime_error("Invalid unary operator");
    }
}

Value Interpreter::_visitCallExpr(const CallExpr* expr)
{
    Value calleeValue = _evaluate(expr->callee.get());

    if (!std::holds_alternative<std::shared_ptr<Function>>(calleeValue))
        throw std::runtime_error("Can only call functions.");

    auto fn = std::get<std::shared_ptr<Function>>(calleeValue);

    std::vector<Value> arguments;
    for (const auto& arg : expr->arguments)
        arguments.push_back(_evaluate(arg.get()));

    return fn->call(*this, arguments);
}
