#pragma once
#include "value.h"
#include <string>
#include <variant>

enum class TokenType {
	// single char
	LeftParen,
	RightParen,
	LeftBrace,
	RightBrace,
	Comma,
	Dot,
	Plus,
	Minus,
	Star,
	Slash,
	SemiColon,
	Colon,
	Remainder,

	// one or two char
	Bang,
	Equal,
	Less,
	Greater,
	EqualEqual,
	BangEqual,
	LessEqual,
	GreaterEqual,
	Ampersands,
	Verts,

	// literals
	Number,
	String,
	Identifier,

	// keywords
	Class,
	Else,
	False,
	For,
	If,
	Nil,
	Return,
	True,
	While,
	Print,
	Route,
	Var,

	EoF
};

using Literal = std::variant<std::monostate, double, std::string, bool>;

struct Token {
	TokenType type;
	std::string lexeme;
	Value literal;
	int line;
};

std::string to_string(TokenType type);
