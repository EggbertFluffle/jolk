#pragma once

#include "lexer.h"

#include <stdlib.h>
#include <stdbool.h>

typedef struct jo_expression jo_expression;

typedef enum jo_expression_literal_type {
	JO_EXPRESSION_LITERAL_STRING,
	JO_EXPRESSION_LITERAL_NUMBER,
	JO_EXPRESSION_LITERAL_BOOLEAN,
	JO_EXPRESSION_LITERAL_NIL
} jo_expression_literal_type;

typedef struct jo_expression_literal {
	jo_expression_literal_type type;
	union {
		double number;
		char* string;
		bool boolean;
	};
} jo_expression_literal;

typedef enum jo_expression_unary_operator {
	JO_EXPRESSION_UNARY_OPERATOR_NEGATE,
	JO_EXPRESSION_UNARY_OPERATOR_BANG
} jo_expression_unary_operator;

typedef struct jo_expression_unary {
	jo_expression* expr;
	jo_expression_unary_operator operator;
} jo_expression_unary;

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
	jo_expression_binary_operator operator;
} jo_expression_binary;

typedef struct jo_expression_grouping {
	jo_expression* expr;
} jo_expression_grouping;

typedef struct jo_expression_statement {
	jo_expression* expr;
} jo_expression_statement;

typedef struct jo_expression_function {
	jo_expression* parameters;
	uint8_t arity;

	// non-statement terminated list of expressions
	jo_expression* body;
} jo_expression_function;

typedef struct jo_expression_conditional {
	jo_expression* condition;

	jo_expression* then;
	jo_expression* otherwise; // Can't call it else cuz keyword
} jo_expression_conditional;

typedef struct jo_expression_for {
	jo_expression* iterators;
	uint8_t arity;

	jo_expression* body;
} jo_expression_for;

typedef struct jo_expression_while {
	jo_expression* condition;

	jo_expression* body;
} jo_expression_while;

typedef struct jo_expression_list {
	uint32_t length;

	jo_expression* elements;
} jo_expression_list;

typedef enum jo_expression_type {
	JO_EXPRESSION_LITERAL,
	JO_EXPRESSION_UNARY,
	JO_EXPRESSION_BINARY,
	JO_EXPRESSION_GROUPING,
	JO_EXPRESSION_STATEMENT,
	JO_EXPRESSION_FUNCTION,
	JO_EXPRESSION_CONDITIONAL,
	JO_EXPRESSION_FOR,
	JO_EXPRESSION_WHILE,
	JO_EXPRESSION_LIST,
	JO_EXPRESSION_TABLE
} jo_expression_type;

typedef struct jo_expression_table {
	uint32_t entries;

	jo_expression* keys; // May switch this to identifiers later
	jo_expression* values;
} jo_expression_table;

typedef struct jo_expression {
	jo_expression_type type;

	union {
		jo_expression_literal* literal;
		jo_expression_unary* unary;
		jo_expression_binary* binary;
		jo_expression_grouping* grouping;
		jo_expression_statement* statement;
		jo_expression_function* function;
		jo_expression_conditional* conditional;
		jo_expression_for* for_loop;
		jo_expression_while* while_loop;
		jo_expression_list* list;
		jo_expression_table* table;
	};
} jo_expression;
