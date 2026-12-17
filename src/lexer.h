#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <sys/cdefs.h>

// Thank you to Terrence M for this monstrosity
// https://stackoverflow.com/questions/9907160/how-to-convert-enum-names-to-string-in-c
#define GENERATE_ENUM(ENUM) ENUM,
#define GENERATE_STRING(STRING) #STRING,

#define FOREACH_JO_TOKEN(GENERATOR) \
	GENERATOR(JO_LEFT_PAREN) 		\
	GENERATOR(JO_RIGHT_PAREN) 		\
	GENERATOR(JO_LEFT_BRACE) 		\
	GENERATOR(JO_RIGHT_BRACE) 		\
	GENERATOR(JO_LEFT_BRACKET) 		\
	GENERATOR(JO_RIGHT_BRACKET) 	\
	GENERATOR(JO_COMMA) 			\
	GENERATOR(JO_DOT) 				\
	GENERATOR(JO_COLON) 			\
	GENERATOR(JO_SEMI_COLON) 		\
	GENERATOR(JO_PIPE) 				\
	GENERATOR(JO_MINUS) 			\
	GENERATOR(JO_PLUS) 				\
	GENERATOR(JO_SLASH) 			\
	GENERATOR(JO_MODULO) 			\
	GENERATOR(JO_STAR)				\
	GENERATOR(JO_DOUBLE_STAR)		\
	GENERATOR(JO_CONCAT) 			\
	GENERATOR(JO_EQUAL) 			\
	GENERATOR(JO_DOUBLE_EQUAL) 		\
	GENERATOR(JO_BANG) 				\
	GENERATOR(JO_BANG_EQUAL) 		\
	GENERATOR(JO_GREATER) 			\
	GENERATOR(JO_GREATER_EQUAL)		\
	GENERATOR(JO_LESS) 				\
	GENERATOR(JO_LESS_EQUAL) 		\
	GENERATOR(JO_IDENTIFIER) 		\
	GENERATOR(JO_STRING) 			\
	GENERATOR(JO_NUMBER) 			\
	GENERATOR(JO_LET) 				\
	GENERATOR(JO_CONST) 			\
	GENERATOR(JO_DO) 				\
	GENERATOR(JO_IF) 				\
	GENERATOR(JO_ELSE) 				\
	GENERATOR(JO_FOR) 				\
	GENERATOR(JO_WHILE) 			\
	GENERATOR(JO_NIL) 				\
	GENERATOR(JO_TRUE) 				\
	GENERATOR(JO_FALSE) 			\

typedef enum {
	FOREACH_JO_TOKEN(GENERATE_ENUM)
} jo_token_type;

[[maybe_unused]]
static const char *JO_TOKEN_STRING[] = {
    FOREACH_JO_TOKEN(GENERATE_STRING)
};

typedef struct jo_reserved_word {
	const char* word;
	jo_token_type type;
} jo_reserved_word;

typedef enum {
	JO_LITERAL_STRING,
	JO_LITERAL_NUMBER
} jo_literal_type;

typedef struct jo_literal {
	jo_literal_type type;
	union {
		struct {
			const char* ptr;
			size_t len;
		} string;
		double number;
	};
} jo_literal;

typedef struct jo_token {
	jo_token_type type;
	const char* lexeme;
	size_t lexeme_len;
	jo_literal literal;
	uint32_t line;
} jo_token;

/*
 * Returned string is allocated, user must call free
 */
char* jo_token_to_string(jo_token* token);

typedef enum {
	JO_LEXER_OK = 0,
	JO_LEXER_UNEXPECTED_SYMBOL,
	JO_LEXER_UNTERMINATED_STRING
} jo_lexer_error;

typedef struct jo_lexer {
	const char* _source;
	size_t _source_len;

	jo_token* _tokens;
	uint32_t _tokens_capacity;
	uint32_t _tokens_size;

	uint32_t _start;
	uint32_t _current;

	jo_lexer_error _error;
	uint32_t _line;
} jo_lexer;

void jo_debug_token(jo_token* token);
void jo_debug_token_list(jo_lexer* lexer);

jo_lexer* jo_lexer_create(const char* source);
int jo_lexer_scan_tokens(jo_lexer* lexer);
const jo_token* jo_lexer_get_tokens(const jo_lexer* lexer, size_t* tokens_len);
void jo_lexer_free(jo_lexer* lexer);
void jo_lexer_print_error(jo_lexer* lexer);
