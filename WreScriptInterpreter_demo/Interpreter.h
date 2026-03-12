#pragma once
#include "Ast.h"
#include "Environment.h"
#include <tuple>
#include <exception>
#include <stdexcept>
#include "Function.h"


class Interpreter
{
public:
	friend class Function;
	void interpret(const std::vector<std::unique_ptr<Stmt>>& statements);
	Environment getGlobals();

private:
	Environment _globals;
	Environment* _environment = &_globals;

	void _execute(const Stmt* stmt);
	Value _evaluate(const Expr* expr);

	Value _visitBinaryExpr(const BinaryExpr* expr);

    void _executeBlock(const std::vector<std::unique_ptr<Stmt>>& statements, Environment* environment);

    Value _visitUnaryExpr(const UnaryExpr* expr);
    Value _visitCallExpr(const CallExpr* expr);
};

