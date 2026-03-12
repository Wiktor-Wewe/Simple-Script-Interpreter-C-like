#pragma once
#include <string>

enum class TokenType {
	LEFT_PAREN, RIGHT_PAREN,
	LEFT_BRACE, RIGHT_BRACE,
	COMMA, SEMICOLON,

	PLUS, MINUS, STAR, SLASH,
	EQUAL, EQUAL_EQUAL,
	BANG, BANG_EQUAL,
	LESS, LESS_EQUAL,
	GREATER, GREATER_EQUAL,

    IDENTIFIER,
    NUMBER,

    VAR,
    FUNCTION,
    IF,
    ELSE,
    WHILE,
    RETURN,
    TRUE,
    FALSE,

    END_OF_FILE
};

struct Token {
    TokenType type = (TokenType)-1;
    std::string lexeme;
    int line = 0;
};