#pragma once
#include "Token.h"
#include <vector>

class Lexer
{
public:
	Lexer(const std::string& source);
	std::vector<Token> scanTokens();

private:
	std::string _source;
	std::vector<Token> _tokens;
	int _start = 0;
	int _current = 0;
	int _line = 1;

	void _scanToken();
	char _advance();
	bool _match(char expected);
	char _peek() const;
	char _peekNext() const;
	void _addToken(TokenType type);
	void _number();
	void _identifier();

	bool _isAtEnd() const;
};

