#include "lexer.h"

#define _GNU_SOURCE
#define _USE_GNU

#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <sys/stat.h>

const jo_reserved_word JO_RESERVED_WORDS[] = {
	{ .word = "for", .type = JO_FOR },
	{ .word = "while", .type = JO_WHILE },
	{ .word = "if", .type = JO_IF },
	{ .word = "else", .type = JO_ELSE },
	{ .word = "do", .type = JO_DO },
	{ .word = "let", .type = JO_LET },
	{ .word = "const", .type = JO_CONST },
	{ .word = "true", .type = JO_TRUE },
	{ .word = "false", .type = JO_FALSE },
	{ .word = "nil", .type = JO_NIL }
};
#define JO_RESERVED_WORDS_COUNT (sizeof(JO_RESERVED_WORDS) / sizeof(JO_RESERVED_WORDS[0]))

void jo_debug_token(jo_token* token) {
	printf("[%s]\t\"%.*s\"\t:%d\n", 
			JO_TOKEN_STRING[token->type],
			(int32_t)token->lexeme_len,
			token->lexeme,
			token->line);
}

void jo_debug_token_list(jo_lexer* lexer) {
	printf("source [%p] has %d tokens\n", lexer->_source, lexer->_tokens_size);
	for (uint32_t i = 0; i < lexer->_tokens_size; i++) {
		printf("\t%d | ", i);
		jo_debug_token(&lexer->_tokens[i]);
	}
}

void jo_lexer_print_error(jo_lexer* lexer) {
	fprintf(stderr, "Lexing error: ");

	switch (lexer->_error) {
		case JO_LEXER_UNEXPECTED_SYMBOL:
			fprintf(stderr, "Unexpected symbol \"%.*s\"",
					lexer->_current - lexer->_start,
					lexer->_source + lexer->_start);
			break;
		case JO_LEXER_UNTERMINATED_STRING:
			fprintf(stderr, "Unterminated string \"%.*s\"",
					lexer->_current - lexer->_start,
					lexer->_source + lexer->_start);
			break;
		case JO_LEXER_OK: 
			fprintf(stderr, "Ok");
			break;
	}

	fprintf(stderr, " on line %d", lexer->_line);
}

[[nodiscard]]
bool jo_lexer_at_end(const jo_lexer* lexer) {
	return lexer->_current >= lexer->_source_len;
}

[[nodiscard]]
char jo_lexer_advance(jo_lexer* lexer) {
	return lexer->_source[lexer->_current++];
}

void jo_lexer_discard(jo_lexer* lexer) {
	lexer->_current++;
}

[[nodiscard]]
char jo_lexer_current(jo_lexer* lexer) {
	if (jo_lexer_at_end(lexer)) return '\0';
	return lexer->_source[lexer->_current];
}

[[nodiscard]]
char jo_lexer_peek(const jo_lexer* lexer) {
	if (jo_lexer_at_end(lexer)) return '\0';
	return lexer->_source[lexer->_current + 1];
}

[[nodiscard]]
char jo_lexer_double_peek(const jo_lexer* lexer) {
	return lexer->_source[lexer->_current + 2];
}

[[nodiscard]]
bool jo_lexer_match(jo_lexer* lexer, char test) {
	if (jo_lexer_at_end(lexer)) return false;
	if (lexer->_source[lexer->_current] != test) return false;

	lexer->_current++;
	return true;
}

bool jo_lexer_match_by(jo_lexer* lexer, int (*test)(int)) {
	if (jo_lexer_at_end(lexer)) return false;
	if (!test(lexer->_source[lexer->_current])) return false;

	lexer->_current++;
	return true;
}

void jo_lexer_add_token(jo_lexer* lexer, const jo_token_type type, const jo_literal* literal) {
	if (lexer->_tokens_size == lexer->_tokens_capacity) {
		lexer->_tokens_capacity <<= 1;
		lexer->_tokens = realloc(lexer->_tokens, sizeof(jo_token) * lexer->_tokens_capacity);
	}

	jo_token* new_token = &lexer->_tokens[lexer->_tokens_size];
	new_token->type = type;
	new_token->lexeme = &lexer->_source[lexer->_start];
	new_token->lexeme_len = lexer->_current - lexer->_start;
	new_token->line = lexer->_line;

	if (literal != NULL) {
		memcpy(&new_token->literal, literal, sizeof(jo_literal));
	} else {
		memset(&new_token->literal, 0, sizeof(jo_literal));
	}

	lexer->_tokens_size++;
}

int32_t string(jo_lexer* lexer) {
	// Check for empty string
	// TODO: There's probably a more elegant solution to this
	if (jo_lexer_match(lexer, '"')) {
		jo_literal lit = { .type = JO_LITERAL_STRING };
		lit.string.len = 0;
		lit.string.ptr = lexer->_source + (lexer->_start + 1);

		jo_lexer_add_token(lexer, JO_STRING, &lit);
		return 0;
	}

	while (jo_lexer_peek(lexer) != '"') {
		if (jo_lexer_peek(lexer) == '\n') lexer->_line++;
		jo_lexer_discard(lexer);
	}

	if (jo_lexer_at_end(lexer)) {
		lexer->_error = JO_LEXER_UNTERMINATED_STRING;
		return -1;
	}

	jo_lexer_discard(lexer);
	jo_lexer_discard(lexer);

	jo_literal lit = { .type = JO_LITERAL_STRING };
	lit.string.len = lexer->_current - lexer->_start - 2;
	lit.string.ptr = lexer->_source + (lexer->_start + 1);

	jo_lexer_add_token(lexer, JO_STRING, &lit);

	return 0;
}

int32_t number(jo_lexer* lexer) {
	while (jo_lexer_match_by(lexer, isdigit)) { }

	if(jo_lexer_current(lexer) == '.' && isdigit(jo_lexer_peek(lexer))) {
		jo_lexer_discard(lexer);

		while (jo_lexer_match_by(lexer, isdigit)) { }
	}

	jo_literal lit = {
		.type = JO_LITERAL_NUMBER,
		.number = strtod(&lexer->_source[lexer->_start], NULL)
	};
	jo_lexer_add_token(lexer, JO_NUMBER, &lit);

	return 0;
}

int isidentifier(int c) {
	return isalnum(c) || c == '_';
}

int32_t identifier(jo_lexer* lexer) {
	while (jo_lexer_match_by(lexer, isidentifier)) { }
	
	if (!isidentifier(jo_lexer_current(lexer))) {
		for (size_t i = 0; i < JO_RESERVED_WORDS_COUNT; i++) {
			const jo_reserved_word* rw = JO_RESERVED_WORDS + i;

			if (strlen(rw->word) != lexer->_current - lexer->_start) { continue; }
			if(strncmp(rw->word, &lexer->_source[lexer->_start], strlen(rw->word)) == 0) {
				jo_lexer_add_token(lexer, rw->type, NULL);
				return 0;
			}
		}
	}

	jo_lexer_add_token(lexer, JO_IDENTIFIER, NULL);
	return 0;
}

int32_t jo_lexer_scan_token(jo_lexer* lexer) {
	char current_char = jo_lexer_advance(lexer);

	switch (current_char) {
		// Comments
		case '#':
			// Discard chars until a new-line or EOF
			while (jo_lexer_peek(lexer) != '\n' && !jo_lexer_at_end(lexer)) { jo_lexer_discard(lexer); }
			jo_lexer_discard(lexer);
			break;

		// Single-character tokens
		case '(': jo_lexer_add_token(lexer, JO_LEFT_PAREN, NULL); break;
		case ')': jo_lexer_add_token(lexer, JO_RIGHT_PAREN, NULL); break;
		case '{': jo_lexer_add_token(lexer, JO_LEFT_BRACE, NULL); break;
		case '}': jo_lexer_add_token(lexer, JO_RIGHT_BRACE, NULL); break;
		case '[': jo_lexer_add_token(lexer, JO_LEFT_BRACKET, NULL); break;
		case ']': jo_lexer_add_token(lexer, JO_RIGHT_BRACKET, NULL); break;
		case ',': jo_lexer_add_token(lexer, JO_COMMA, NULL); break;
		case ':': jo_lexer_add_token(lexer, JO_COLON, NULL); break;
		case '|': jo_lexer_add_token(lexer, JO_PIPE, NULL); break;

		// Possible multi-character
		case '-': 
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_MINUS_EQUAL : JO_MINUS, NULL);
			  break;
		case '+': 
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_PLUS_EQUAL : JO_PLUS, NULL);
			  break;
		case '/': 
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_SLASH_EQUAL : JO_SLASH, NULL);
			  break;
		case '*': 
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_STAR_EQUAL : JO_STAR, NULL);
			  break;
		case '=':
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_DOUBLE_EQUAL : JO_EQUAL, NULL);
			  break;
		case '!':
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_BANG_EQUAL : JO_BANG, NULL);
			  break;
		case '>':
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_GREATER_EQUAL : JO_GREATER, NULL);
			  break;
		case '<':
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '=') ? JO_LESS_EQUAL : JO_LESS, NULL);
			  break;
		case '.': 
			  jo_lexer_add_token(lexer, jo_lexer_match(lexer, '.') ? JO_CONCAT : JO_DOT, NULL);
			  break;

		case '"':
			  string(lexer);
			  break;
		case ' ':
		case '\r':
		case '\t':
			  break;

		case '\n':
			  lexer->_line++;
			  break;

		default:
			  // number literal
			  if (isdigit(current_char)) {
				  return number(lexer);
			  } else if (isidentifier(current_char)) {
				  return identifier(lexer);
			  }

			  lexer->_error = JO_LEXER_UNEXPECTED_SYMBOL;
			  return -1;
	}

	return 0;
}

jo_lexer* jo_lexer_create(const char* source) {
	jo_lexer* lexer = (jo_lexer*)malloc(sizeof(jo_lexer));
	lexer->_error = JO_LEXER_OK;

	lexer->_source = source;
	lexer->_source_len = strlen(source);

	lexer->_tokens_size = 0;
	lexer->_tokens_capacity = 16;
	lexer->_tokens = (jo_token*)malloc(sizeof(jo_token) * lexer->_tokens_capacity);

	lexer->_start = 0;
	lexer->_current = 0;
	lexer->_line = 1;

	return lexer;
}

int jo_lexer_scan_tokens(jo_lexer* lexer) {
	while (!jo_lexer_at_end(lexer)) {
		lexer->_start = lexer->_current;

		int scan_error = 0;
		if((scan_error = jo_lexer_scan_token(lexer)) != 0)
			return scan_error;
	}

	return 0;
}

const jo_token* jo_lexer_get_tokens(const jo_lexer* lexer, size_t* tokens_len) {
	*tokens_len = lexer->_tokens_size;
	return lexer->_tokens;
}

void jo_lexer_free(jo_lexer* lexer) {
	free(lexer->_tokens);
	free(lexer);
}
