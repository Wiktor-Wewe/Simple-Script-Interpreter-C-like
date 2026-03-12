#include "Parser.h"

Parser::Parser(const std::vector<Token>& tokens) 
	: _tokens(tokens)
{
}

std::vector<std::unique_ptr<Stmt>> Parser::parse()
{
	std::vector<std::unique_ptr<Stmt>> statements;

	while (!_isAtEnd()) {
		statements.push_back(_declaration());
	}

	return statements;
}

bool Parser::_isAtEnd() const
{
	return _peek().type == TokenType::END_OF_FILE;
}

const Token& Parser::_peek() const
{
	return _tokens[_current];
}

const Token& Parser::_previous() const
{
	return _tokens[_current - 1];
}

bool Parser::_check(TokenType type) const
{
	if (_isAtEnd()) return false;
	return _peek().type == type;
}

const Token& Parser::_advance()
{
	if (!_isAtEnd()) _current++;
	return _previous();
}

bool Parser::_match(std::initializer_list<TokenType> types)
{
	for (auto type : types)
	{
		if (_check(type))
		{
			_advance();
			return true;
		}
	}
	return false;
}

const Token& Parser::_consume(TokenType type, const std::string& msg)
{
	if (_check(type)) return _advance();
	throw std::runtime_error(msg);
}

std::unique_ptr<Stmt> Parser::_declaration()
{
	if (_match({ TokenType::FUNCTION }))
		return _functionDeclaration();

	if (_match({ TokenType::VAR }))
		return _varDeclaration();

	return _statement();
}

std::unique_ptr<Stmt> Parser::_statement()
{
	if (_match({ TokenType::IF }))
		return _ifStatement();

	if (_match({ TokenType::WHILE }))
		return _whileStatement();

	if (_match({ TokenType::RETURN }))
		return _returnStatement();

	if (_match({ TokenType::LEFT_BRACE }))
		return _block();

	return _expressionStatement();
}

std::unique_ptr<Stmt> Parser::_varDeclaration()
{
	Token name = _consume(TokenType::IDENTIFIER, "Expected variable name.");

	std::unique_ptr<Expr> initializer = nullptr;

	if (_match({ TokenType::EQUAL }))
		initializer = _expression();

	_consume(TokenType::SEMICOLON, "Expected ';' after variable declaration.");
	
	auto stmt = std::make_unique<VarStmt>();
	stmt->name = name.lexeme;
	stmt->initializer = std::move(initializer);
	return stmt;
}

std::unique_ptr<Stmt> Parser::_functionDeclaration()
{
	Token name = _consume(TokenType::IDENTIFIER, "Expected function name.");

	_consume(TokenType::LEFT_PAREN, "Expected '(' after function name.");

	std::vector<std::string> parameters;

	if (!_check(TokenType::RIGHT_PAREN))
	{
		do
		{
			Token param = _consume(TokenType::IDENTIFIER, "Expected parameter name.");
			parameters.push_back(param.lexeme);
		} while (_match({ TokenType::COMMA }));
	}

	_consume(TokenType::RIGHT_PAREN, "Expected ')' after parameters.");
	_consume(TokenType::LEFT_BRACE, "Expected '{' before function body.");

	// parse body manually
	std::vector<std::unique_ptr<Stmt>> body;

	while (!_check(TokenType::RIGHT_BRACE) && !_isAtEnd())
	{
		body.push_back(_declaration());
	}

	_consume(TokenType::RIGHT_BRACE, "Expected '}' after function body.");

	auto stmt = std::make_unique<FunctionStmt>();
	stmt->name = name.lexeme;
	stmt->params = std::move(parameters);
	stmt->body = std::move(body);

	return stmt;
}

std::unique_ptr<Stmt> Parser::_ifStatement()
{
	_consume(TokenType::LEFT_PAREN, "Expected '(' after 'if'.");
	auto condition = _expression();
	_consume(TokenType::RIGHT_PAREN, "Expected ')' after condition.");

	auto thenBranch = _statement();
	std::unique_ptr<Stmt> elseBranch = nullptr;

	if (_match({ TokenType::ELSE }))
		elseBranch = _statement();

	auto stmt = std::make_unique<IfStmt>();
	stmt->condition = std::move(condition);
	stmt->thenBranch = std::move(thenBranch);
	stmt->elseBranch = std::move(elseBranch);

	return stmt;
}

std::unique_ptr<Stmt> Parser::_whileStatement()
{
	_consume(TokenType::LEFT_PAREN, "Expected '(' after 'while'.");
	auto condition = _expression();
	_consume(TokenType::RIGHT_PAREN, "Expected ')' after condition.");

	auto body = _statement();

	auto stmt = std::make_unique<WhileStmt>();
	stmt->condition = std::move(condition);
	stmt->body = std::move(body);

	return stmt;
}

std::unique_ptr<Stmt> Parser::_returnStatement()
{
	std::unique_ptr<Expr> value = nullptr;

	if (!_check(TokenType::SEMICOLON))
		value = _expression();

	_consume(TokenType::SEMICOLON, "Expected ';' after return value.");

	auto stmt = std::make_unique<ReturnStmt>();
	stmt->value = std::move(value);

	return stmt;
}

std::unique_ptr<Stmt> Parser::_block()
{
	std::vector<std::unique_ptr<Stmt>> statements;

	while (!_check(TokenType::RIGHT_BRACE) && !_isAtEnd())
	{
		statements.push_back(_declaration());
	}

	_consume(TokenType::RIGHT_BRACE, "Expected '}' after block.");

	auto stmt = std::make_unique<BlockStmt>();
	stmt->statements = std::move(statements);
	return stmt;
}

std::unique_ptr<Stmt> Parser::_expressionStatement()
{
	auto expr = _expression();
	_consume(TokenType::SEMICOLON, "Expected ';' after expression.");

	auto stmt = std::make_unique<ExpressionStmt>();
	stmt->expression = std::move(expr);
	return stmt;
}

std::unique_ptr<Expr> Parser::_expression()
{
	return _assignment();
}

std::unique_ptr<Expr> Parser::_assignment()
{
	auto expr = _equality();

	if (_match({ TokenType::EQUAL })) {
		Token equals = _previous();
		auto value = _assignment();

		if (auto var = dynamic_cast<VariableExpr*>(expr.get())) {
			return std::make_unique<AssignExpr>(var->name, std::move(value));
		}

		//throw std::runtime_error("Invalid assignment target.");
		printf("ERROR: Invalid assignment target.\n");
		return nullptr;
	}

	return expr;
}

std::unique_ptr<Expr> Parser::_equality()
{
	auto expr = _comparison();

	while (_match({ TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL })) {
		Token op = _previous();
		auto right = _comparison();
		expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
	}

	return expr;
}

std::unique_ptr<Expr> Parser::_comparison()
{
	auto expr = _term();

	while (_match({
		TokenType::GREATER,
		TokenType::GREATER_EQUAL,
		TokenType::LESS,
		TokenType::LESS_EQUAL }))
	{
		Token op = _previous();
		auto right = _term();
		expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
	}

	return expr;
}

std::unique_ptr<Expr> Parser::_term()
{
	auto expr = _factor();

	while (_match({ TokenType::PLUS, TokenType::MINUS }))
	{
		Token op = _previous();
		auto right = _factor();
		expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
	}

	return expr;
}

std::unique_ptr<Expr> Parser::_factor()
{
	auto expr = _unary();

	while (_match({ TokenType::STAR, TokenType::SLASH }))
	{
		Token op = _previous();
		auto right = _unary();
		expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
	}

	return expr;
}

std::unique_ptr<Expr> Parser::_unary()
{
	if (_match({ TokenType::BANG, TokenType::MINUS }))
	{
		Token op = _previous();
		auto right = _unary();
		return std::make_unique<UnaryExpr>(op, std::move(right));
	}

	return _call();
}

std::unique_ptr<Expr> Parser::_call()
{
	auto expr = _primary();

	while (true)
	{
		if (_match({ TokenType::LEFT_PAREN }))
		{
			std::vector<std::unique_ptr<Expr>> arguments;

			if (!_check(TokenType::RIGHT_PAREN))
			{
				do
				{
					arguments.push_back(_expression());
				} while (_match({ TokenType::COMMA }));
			}

			Token paren = _consume(TokenType::RIGHT_PAREN, "Expected ')' after arguments.");

			expr = std::make_unique<CallExpr>(
				std::move(expr),
				std::move(arguments)
			);
		}
		else
		{
			break;
		}
	}

	return expr;
}

std::unique_ptr<Expr> Parser::_primary()
{
	if (_match({ TokenType::FALSE }))
		return std::make_unique<LiteralExpr>(false);

	if (_match({ TokenType::TRUE }))
		return std::make_unique<LiteralExpr>(true);

	if (_match({ TokenType::NUMBER }))
		return std::make_unique<LiteralExpr>(
			std::stod(_previous().lexeme));

	if (_match({ TokenType::IDENTIFIER }))
		return std::make_unique<VariableExpr>(
			_previous().lexeme);

	if (_match({ TokenType::LEFT_PAREN }))
	{
		auto expr = _expression();
		_consume(TokenType::RIGHT_PAREN, "Expect ')' after expression.");
		return expr;
	}

	//throw std::runtime_error("Expected expression.");
	printf("ERROR: Expected expression.\n");
	return nullptr;
}
