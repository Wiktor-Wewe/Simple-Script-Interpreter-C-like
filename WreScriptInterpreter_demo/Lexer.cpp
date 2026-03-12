#include "Lexer.h"

Lexer::Lexer(const std::string& source) 
	: _source(source)
{
}

std::vector<Token> Lexer::scanTokens()
{
	while (!_isAtEnd()) {
		_start = _current;
		_scanToken();
	}

	_tokens.push_back({ TokenType::END_OF_FILE, "", _line });
	return _tokens;
}

bool Lexer::_isAtEnd() const
{
	return _current >= _source.length();
}

void Lexer::_scanToken()
{
    char c = _advance();

    switch (c)
    {
    case '(': _addToken(TokenType::LEFT_PAREN); break;
    case ')': _addToken(TokenType::RIGHT_PAREN); break;
    case '{': _addToken(TokenType::LEFT_BRACE); break;
    case '}': _addToken(TokenType::RIGHT_BRACE); break;
    case ',': _addToken(TokenType::COMMA); break;
    case ';': _addToken(TokenType::SEMICOLON); break;

    case '+': _addToken(TokenType::PLUS); break;
    case '-': _addToken(TokenType::MINUS); break;
    case '*': _addToken(TokenType::STAR); break;
    case '/': _addToken(TokenType::SLASH); break;

    case '=':
        _addToken(_match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
        break;

    case '!':
        _addToken(_match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
        break;

    case '<':
        _addToken(_match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
        break;

    case '>':
        _addToken(_match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
        break;

    case ' ':
    case '\r':
    case '\t':
        break; // ignorujemy whitespace

    case '\n':
        _line++;
        break;

    default:
        if (std::isdigit(c))
        {
            _number();
        }
        else if (std::isalpha(c) || c == '_')
        {
            _identifier();
        }
        else
        {
            // tutaj mo¿esz dodaæ system b³êdów
        }
        break;
    }
}

char Lexer::_advance()
{
	return _source[_current++];
}

bool Lexer::_match(char expected)
{
	if (_isAtEnd()) return false;
	if (_source[_current] != expected) return false;

	_current++;
	return true;
}

char Lexer::_peek() const
{
	if (_isAtEnd()) return '\0';
	return _source[_current];
}

char Lexer::_peekNext() const
{
	if (_current + 1 >= _source.length()) return '\0';
	return _source[_current + 1];
}

void Lexer::_addToken(TokenType type)
{
	std::string text = _source.substr(_start, _current - _start);
	_tokens.push_back({ type, text, _line });
}

void Lexer::_number()
{
    while (std::isdigit(_peek()))
        _advance();

    if (_peek() == '.' && std::isdigit(_peekNext())) {
        _advance(); // .
        while (std::isdigit(_peek()))
            _advance();
    }

    _addToken(TokenType::NUMBER);
}

void Lexer::_identifier()
{
    while (std::isalnum(_peek()) || _peek() == '_')
        _advance();

    std::string text = _source.substr(_start, _current - _start);

    if (text == "var")
        _tokens.push_back({ TokenType::VAR, text, _line });
    else if (text == "fun")
        _tokens.push_back({ TokenType::FUNCTION, text, _line });
    else if (text == "if")
        _tokens.push_back({ TokenType::IF, text, _line });
    else if (text == "else")
        _tokens.push_back({ TokenType::ELSE, text, _line });
    else if (text == "while")
        _tokens.push_back({ TokenType::WHILE, text, _line });
    else if (text == "return")
        _tokens.push_back({ TokenType::RETURN, text, _line });
    else if (text == "true")
        _tokens.push_back({ TokenType::TRUE, text, _line });
    else if (text == "false")
        _tokens.push_back({ TokenType::FALSE, text, _line });
    else
        _tokens.push_back({ TokenType::IDENTIFIER, text, _line });
}
