#pragma once
#include <memory>
#include <vector>
#include <string>
#include "Value.h"
#include "Token.h"

////
// Syntax Abstract Tree
////

// base class for all expresions -> generate some value
class Expr { 
public:
	virtual ~Expr() = default;
};

// operation e.g. + (12 + 23) 
class BinaryExpr : public Expr {
public:
	std::unique_ptr<Expr> left;
	Token op;
	std::unique_ptr<Expr> right;

	BinaryExpr(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> right)
		: left(std::move(left)), op(op), right(std::move(right)) { }
};

// variables e.g. 13
class LiteralExpr : public Expr {
public:
	Value value;

	LiteralExpr(Value value) : value(std::move(value)) { }
};

// usage of variable e.g. i (int i = 12;)
class VariableExpr : public Expr {
public:
	std::string name;

	VariableExpr(const std::string& name) : name(name) {}
};

// assign value to name
class AssignExpr : public Expr {
public:
	std::string name;
	std::unique_ptr<Expr> value;

	AssignExpr(const std::string& name, std::unique_ptr<Expr> value)
		: name(name), value(std::move(value)) { }
};

// what are we calling and with what params
class CallExpr : public Expr {
public:
	std::unique_ptr<Expr> callee;
	std::vector<std::unique_ptr<Expr>> arguments;

	CallExpr(std::unique_ptr<Expr> callee, std::vector<std::unique_ptr<Expr>> arguments)
		: callee(std::move(callee)), arguments(std::move(arguments)) { }
};

// unary operation e.g. -x  or !x
class UnaryExpr : public Expr {
public:
	Token op;
	std::unique_ptr<Expr> right;

	UnaryExpr(Token op, std::unique_ptr<Expr> right)
		: op(op), right(std::move(right)) {
	}
};


// base class for all statements 
class Stmt {
public:
	virtual ~Stmt() = default;
};

// expression
class ExpressionStmt : public Stmt {
public:
	std::unique_ptr<Expr> expression;
};

// init of variable
class VarStmt : public Stmt {
public:
	std::string name;
	std::unique_ptr<Expr> initializer;
};

// make new scope - for local variables
class BlockStmt : public Stmt {
public:
	std::vector<std::unique_ptr<Stmt>> statements;
};

// if
class IfStmt : public Stmt {
public:
	std::unique_ptr<Expr> condition;
	std::unique_ptr<Stmt> thenBranch;
	std::unique_ptr<Stmt> elseBranch;
};

// while
class WhileStmt : public Stmt {
public:
	std::unique_ptr<Expr> condition;
	std::unique_ptr<Stmt> body;
};

// return 
class ReturnStmt : public Stmt {
public:
	std::unique_ptr<Expr> value;
};

// def of function
class FunctionStmt : public Stmt {
public:
	std::string name;
	std::vector<std::string> params;
	std::vector<std::unique_ptr<Stmt>> body;
};