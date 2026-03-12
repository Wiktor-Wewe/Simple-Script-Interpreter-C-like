#pragma once
#include "Ast.h"
#include <stdexcept>

class Parser
{
public:
    Parser(const std::vector<Token>& tokens);
    std::vector<std::unique_ptr<Stmt>> parse();

private:
    const std::vector<Token>& _tokens;
    int _current = 0;

    // ======= Helpers =======
    bool _isAtEnd() const;
    const Token& _peek() const;
    const Token& _previous() const;
    bool _check(TokenType type) const;
    const Token& _advance();
    bool _match(std::initializer_list<TokenType> types);
    const Token& _consume(TokenType type, const std::string& msg);

    // ======= Grammar =======
    std::unique_ptr<Stmt> _declaration();
    std::unique_ptr<Stmt> _statement();
    std::unique_ptr<Stmt> _varDeclaration();
    std::unique_ptr<Stmt> _functionDeclaration();

    std::unique_ptr<Stmt> _ifStatement();
    std::unique_ptr<Stmt> _whileStatement();
    std::unique_ptr<Stmt> _returnStatement();
    std::unique_ptr<Stmt> _block();

    std::unique_ptr<Stmt> _expressionStatement();

    // ======= Expressions =======
    std::unique_ptr<Expr> _expression();
    std::unique_ptr<Expr> _assignment();
    std::unique_ptr<Expr> _equality();
    std::unique_ptr<Expr> _comparison();
    std::unique_ptr<Expr> _term();
    std::unique_ptr<Expr> _factor();
    std::unique_ptr<Expr> _unary();
    std::unique_ptr<Expr> _call();
    std::unique_ptr<Expr> _primary();
};

