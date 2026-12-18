#pragma once

#include "lexer.h"

#include <stdlib.h>
#include <stdbool.h>

typedef struct jo_expression jo_expression;

// Parser
typedef enum jo_parser_error {
	JO_PARSER_OK = 0,
} jo_parser_error;

typedef struct jo_parser { 
	const jo_lexer _lexer;
	const jo_token* _tokens;
	uint32_t _tokens_size;

	jo_expression* _root;

	uint32_t _start;
	uint32_t _current;

	jo_parser_error _error;
	uint32_t _error_token;
} jo_parser;

void jo_parser_print_error(const jo_parser* parser);
jo_parser* jo_parser_create(const jo_token* tokens, uint32_t tokens_size);
jo_parser* jo_parser_from_lexer(jo_lexer* lexer);
int jo_parser_parse(jo_parser* parser);
jo_expression* jo_parser_get_root(jo_parser* parser);
void jo_parser_free(jo_parser* parser);

// Identifier
typedef struct jo_expression_identifier {
	char* identifier;
	size_t len;
} jo_expression_identifier;

char* jo_expression_identifier_string(jo_expression_identifier* expr);
jo_expression_identifier* jo_expression_identifier_create(char* identifier, size_t len);
jo_expression_identifier* jo_expression_identifier_parse(jo_parser* parser);
void jo_expression_identifier_free(jo_expression_identifier* expr);

// Literal
typedef enum jo_expression_literal_type {
	JO_EXPRESSION_LITERAL_NIL = 0,
	JO_EXPRESSION_LITERAL_STRING,
	JO_EXPRESSION_LITERAL_NUMBER,
	JO_EXPRESSION_LITERAL_BOOLEAN
} jo_expression_literal_type;

// Naming conflict, this matters less to me :)
typedef struct jo_expression_literal_string_literal {
	char* str;
	size_t len;
} jo_expression_literal_string_literal;

typedef struct jo_expression_literal {
	jo_expression_literal_type type;
	union {
		double number;
		jo_expression_literal_string_literal string;
		bool boolean;
	};
} jo_expression_literal;

char* jo_expression_literal_string(jo_expression_literal* expr);
jo_expression_literal* jo_expression_literal_create(jo_expression_literal_type type, const void* value);
jo_expression_literal* jo_expression_literal_parse(jo_parser* parser);
void jo_expression_literal_free(jo_expression_literal* expr);

// Unary
typedef enum jo_expression_unary_operator {
	JO_EXPRESSION_UNARY_OPERATOR_NEGATE,
	JO_EXPRESSION_UNARY_OPERATOR_BANG
} jo_expression_unary_operator;

typedef struct jo_expression_unary {
	jo_expression* expr;
	jo_expression_unary_operator op;
} jo_expression_unary;

char* jo_expression_unary_string(jo_expression_unary* expr);
jo_expression_unary* jo_expression_unary_parse(jo_parser* parser);
jo_expression_unary* jo_expression_unary_create(jo_expression_unary_operator op, jo_expression* expr);
void jo_expression_unary_free(jo_expression_unary* expr);

// Binary
typedef enum jo_expression_binary_operator {
	JO_EXPRESSION_BINARY_OPERATOR_PLUS,
	JO_EXPRESSION_BINARY_OPERATOR_MINUS,
	JO_EXPRESSION_BINARY_OPERATOR_SLASH,
	JO_EXPRESSION_BINARY_OPERATOR_STAR,
	JO_EXPRESSION_BINARY_OPERATOR_DOUBLE_STAR,
	JO_EXPRESSION_BINARY_OPERATOR_CONCAT,
	JO_EXPRESSION_BINARY_OPERATOR_EQUAL,
	JO_EXPRESSION_BINARY_OPERATOR_DOUBLE_EQUAL,
	JO_EXPRESSION_BINARY_OPERATOR_BANG_EQUAL,
	JO_EXPRESSION_BINARY_OPERATOR_GREATER,
	JO_EXPRESSION_BINARY_OPERATOR_GREATER_EQUAL,
	JO_EXPRESSION_BINARY_OPERATOR_LESS,
	JO_EXPRESSION_BINARY_OPERATOR_LESS_EQUAL,
	JO_EXPRESSION_BINARY_OPERATOR_COLON,
	JO_EXPRESSION_BINARY_OPERATOR_DOT,
} jo_expression_binary_operator;

typedef struct jo_expression_binary {
	jo_expression* left;
	jo_expression* right;
	jo_expression_binary_operator op;
} jo_expression_binary;

char* jo_expression_binary_string(jo_expression_binary* expr);
jo_expression_binary* jo_expression_binary_parse(jo_parser* parser);
jo_expression_binary* jo_expression_binary_create(jo_expression_binary_operator op, jo_expression* left, jo_expression* right);
void jo_expression_binary_free(jo_expression_binary* expr);

// Statement
typedef struct jo_expression_statement {
	jo_expression* expr;
} jo_expression_statement;

char* jo_expression_statement_string(jo_expression_statement* expr);
jo_expression_statement* jo_expression_statement_parse(jo_parser* parser);
jo_expression_statement* jo_expression_statement_create(jo_expression* expr);
void jo_expression_statement_free(jo_expression_statement* expr);

// Function
typedef struct jo_expression_function {
	jo_expression_identifier* parameters;
	uint8_t arity;

	// non-statement terminated list of expressions
	jo_expression* body;
} jo_expression_function;

char* jo_expression_function_string(jo_expression_function* expr);
jo_expression_function* jo_expression_function_parse(jo_parser* parser);
jo_expression_function* jo_expression_function_create(jo_expression_identifier* parameters, uint8_t arity, jo_expression* body);
void jo_expression_function_free(jo_expression_function* expr);

// Declaration
typedef enum jo_expression_declaration_type  {
	JO_EXPRESSION_DECLARATION_LET,
	JO_EXPRESSION_DECLARATION_CONST
} jo_expression_declaration_type;

typedef struct jo_expression_declaration {
	jo_expression_declaration_type type;

	jo_expression_identifier* identifier;
	jo_expression* initializer;
} jo_expression_declaration;

char* jo_expression_declaration_string(jo_expression_declaration* expr);
jo_expression_declaration* jo_expression_declaration_parse(jo_parser* parser);
jo_expression_declaration* jo_expression_declaration_create(jo_expression_declaration_type type, jo_expression_identifier* identifier, jo_expression* initializer);
void jo_expression_declaration_free(jo_expression_declaration* expr);

// Function call
typedef struct jo_expression_function_call {
	// Should be a function or identifier to a function
	jo_expression* function;

	jo_expression* parameters;
	uint8_t arity;
} jo_expression_function_call;

char* jo_expression_function_call_string(jo_expression_function_call* expr);
jo_expression_function_call* jo_expression_function_call_parse(jo_parser* parser);
jo_expression_function_call* jo_expression_function_call_create(jo_expression* function, jo_expression* parameters, uint8_t arity);
void jo_expression_function_call_free(jo_expression_function_call* expr);

// Conditional
typedef struct jo_expression_conditional {
	jo_expression* condition;

	jo_expression* then;
	jo_expression* otherwise; // Can't call it else cuz keyword
} jo_expression_conditional;

char* jo_expression_conditional_string(jo_expression_conditional* expr);
jo_expression_conditional* jo_expression_conditional_parse(jo_parser* parser);
jo_expression_conditional* jo_expression_conditional_create(jo_expression* condition, jo_expression* then, jo_expression* otherwise);
void jo_expression_conditional_free(jo_expression_conditional* expr);

// For loop
typedef struct jo_expression_for {
	jo_expression* iterators;
	uint8_t arity;

	jo_expression* body;
} jo_expression_for;

char* jo_expression_for_string(jo_expression_for* expr);
jo_expression_for* jo_expression_for_parse(jo_parser* parser);
jo_expression_for* jo_expression_for_create(jo_expression* iterators, uint8_t arity, jo_expression* body);
void jo_expression_for_free(jo_expression_for* expr);

// While loop
typedef struct jo_expression_while {
	jo_expression* condition;

	jo_expression* body;
} jo_expression_while;

char* jo_expression_while_string(jo_expression_while* expr);
jo_expression_while* jo_expression_while_parse(jo_parser* parser);
jo_expression_while* jo_expression_while_create(jo_expression* condition, jo_expression* body);
void jo_expression_while_free(jo_expression_while* expr);

// List literal
typedef struct jo_expression_list {
	uint32_t len;

	jo_expression* elements;
} jo_expression_list;

char* jo_expression_list_string(jo_expression_list* expr);
jo_expression_list* jo_expression_list_parse(jo_parser* parser);
jo_expression_list* jo_expression_list_create(jo_expression* elements, uint32_t length);
void jo_expression_list_free(jo_expression_list* expr);

// Table literal
typedef struct jo_expression_table {
	uint32_t entries;

	jo_expression* keys; // May switch this to identifiers later
	jo_expression* values;
} jo_expression_table;

char* jo_expression_table_string(jo_expression_table* expr);
jo_expression_table* jo_expression_table_parse(jo_parser* parser);
jo_expression_table* jo_expression_table_create(jo_expression* keys, jo_expression* values, uint32_t entries);
void jo_expression_table_free(jo_expression_table* expr);

// Root
typedef struct jo_expression_root {
	// non-statement terminated list of expressions
	jo_expression* body;
} jo_expression_root;

char* jo_expression_root_string(jo_expression_root* expr);
jo_expression_root* jo_expression_root_parse(jo_parser* parser);
jo_expression_root* jo_expression_root_create(jo_expression* body);
void jo_expression_root_free(jo_expression_root* expr);

// Expression
typedef enum jo_expression_type {
	JO_EXPRESSION_IDENTIFIER,
	JO_EXPRESSION_LITERAL,
	JO_EXPRESSION_UNARY,
	JO_EXPRESSION_BINARY,
	JO_EXPRESSION_STATEMENT,
	JO_EXPRESSION_DECLARATION,
	JO_EXPRESSION_FUNCTION,
	JO_EXPRESSION_FUNCTION_CALL,
	JO_EXPRESSION_CONDITIONAL,
	JO_EXPRESSION_FOR,
	JO_EXPRESSION_WHILE,
	JO_EXPRESSION_LIST,
	JO_EXPRESSION_TABLE,
	JO_EXPRESSION_ROOT
} jo_expression_type;

typedef struct jo_expression {
	jo_expression_type type;

	union {
		void* pointer;
		jo_expression_identifier* identifier;
		jo_expression_literal* literal;
		jo_expression_unary* unary;
		jo_expression_binary* binary;
		jo_expression_statement* statement;
		jo_expression_declaration* declaration;
		jo_expression_function* function;
		jo_expression_function_call* function_call;
		jo_expression_conditional* conditional;
		jo_expression_for* for_loop;
		jo_expression_while* while_loop;
		jo_expression_list* list;
		jo_expression_table* table;
		jo_expression_root* root;
	};
} jo_expression;

char* jo_expression_string(jo_expression* expr);
jo_expression* jo_expression_parse(jo_parser* parser);
jo_expression* jo_expression_create(jo_expression_type type, void* expr);
void jo_expression_free(jo_expression* expr);
