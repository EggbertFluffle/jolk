#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "lexer.h"

// Parser
jo_parser* jo_parser_create(jo_token* tokens, uint32_t tokens_size) {
	jo_parser* out = (jo_parser*)malloc(sizeof(jo_parser));

	out->_current = 0;
	out->_start = 0;

	out->_tokens = tokens;
	out->_tokens_size = tokens_size;

	out->_root = NULL;
	out->_error = JO_PARSER_OK;

	return out;
}

int jo_parser_parse(jo_parser* parser) {
	return 0;
}

void jo_parser_free(jo_parser* parser) {
	jo_expression_free(parser->_root);
	free(parser);
}

// Identifier
void jo_expression_identifier_print(jo_expression_identifier* expr) {}
jo_expression_identifier* jo_expression_identifier_create(char* identifier, size_t len) { 
	jo_expression_identifier* out = (jo_expression_identifier*)malloc(sizeof(jo_expression_identifier));

	out->identifier = identifier;
	out->len = len;

	return out;
}
jo_expression_identifier* jo_expression_identifier_parse(jo_parser* parser) { return NULL; }
void jo_expression_identifier_free(jo_expression_identifier* expr) {}

// Literal
void jo_expression_literal_print(jo_expression_literal* expr) {}
jo_expression_literal* jo_expression_literal_parse(jo_parser* parser) { return NULL; }
jo_expression_literal* jo_expression_literal_create(jo_expression_literal_type type, const void* value) {
	jo_expression_literal* out = (jo_expression_literal*)malloc(sizeof(jo_expression_literal));

	switch (type) {
		case JO_EXPRESSION_LITERAL_NIL:
			memset(out, 0, sizeof(jo_expression_literal));
			break;
		case JO_EXPRESSION_LITERAL_STRING:
			out->string = *((jo_expression_literal_string*)value);
			break;
		case JO_EXPRESSION_LITERAL_NUMBER:
			out->number = *((double*)value);
			break;
		case JO_EXPRESSION_LITERAL_BOOLEAN:
			out->boolean = *((bool*)value);
			break;
	}

	return out;
}
void jo_expression_literal_free(jo_expression_literal* expr) { free(expr); }

// Unary
void jo_expression_unary_print(jo_expression_unary* expr) {}
jo_expression_unary* jo_expression_unary_parse(jo_parser* parser) { return NULL; }
jo_expression_unary* jo_expression_unary_create(jo_expression_unary_operator op, jo_expression* expr) { 
	jo_expression_unary* out = (jo_expression_unary*)malloc(sizeof(jo_expression_unary));

	out->op = op;
	out->expr = expr;

	return out;
}
void jo_expression_unary_free(jo_expression_unary* expr) {
	jo_expression_free(expr->expr);
	free(expr);
}

// Binary
void jo_expression_binary_print(jo_expression_binary* expr) {}
jo_expression_binary* jo_expression_binary_parse(jo_parser* parser) { return NULL; }
jo_expression_binary* jo_expression_binary_create(jo_expression_binary_operator op, jo_expression* left, jo_expression* right) { 
	jo_expression_binary* out = (jo_expression_binary*)malloc(sizeof(jo_expression_binary));

	out->op = op;
	out->left = left;
	out->right = right;

	return out;
}
void jo_expression_binary_free(jo_expression_binary* expr) {
	jo_expression_free(expr->left);
	jo_expression_free(expr->right);
	free(expr);
}

// Statement
void jo_expression_statement_print(jo_expression_statement* expr) {}
jo_expression_statement* jo_expression_statement_parse(jo_parser* parser) { return NULL; }
jo_expression_statement* jo_expression_statement_create(jo_expression* expr) { 
	jo_expression_statement* out = (jo_expression_statement*)malloc(sizeof(jo_expression_statement));

	out->expr = expr;

	return out;
}
void jo_expression_statement_free(jo_expression_statement* expr) { 
	jo_expression_free(expr->expr);
	free(expr);
}

// Function
void jo_expression_function_print(jo_expression_function* expr) {}
jo_expression_function* jo_expression_function_parse(jo_parser* parser) { return NULL; }
jo_expression_function* jo_expression_function_create(jo_expression_identifier* parameters, uint8_t arity, jo_expression* body) { 
	jo_expression_function* out = (jo_expression_function*)malloc(sizeof(jo_expression_function));

	out->parameters = parameters;
	out->arity = arity;
	out->body = body;

	return out;
}

void jo_expression_function_free(jo_expression_function* expr) {
	for (uint8_t i = 0; i < expr->arity; i++) {
		jo_expression_identifier_free(&expr->parameters[i]);
	}

	// Assumes expr->body is a non-statement terminated list
	for (size_t i = 0;; i++) {
		if (expr->body[i].type != JO_EXPRESSION_STATEMENT) {
			jo_expression_free(&expr->body[i]);
			break;
		}

		jo_expression_free(&expr->body[i]);
	}

	free(expr);
}

// Declaration
void jo_expression_declaration_print(jo_expression_declaration* expr) {}
jo_expression_declaration* jo_expression_declaration_parse(jo_parser* parser) { return NULL; }
jo_expression_declaration* jo_expression_declaration_create(jo_expression_declaration_type type, jo_expression_identifier* identifier, jo_expression* initializer) { 
	jo_expression_declaration* out = (jo_expression_declaration*)malloc(sizeof(jo_expression_declaration));
	
	out->type = type;
	out->identifier = identifier;
	out->initializer = initializer;

	return out;
}

void jo_expression_declaration_free(jo_expression_declaration* expr) {
	jo_expression_identifier_free(expr->identifier);
	jo_expression_free(expr->initializer);

	free(expr);
}

// Function call
void jo_expression_function_call_print(jo_expression_function_call* expr) {}
jo_expression_function_call* jo_expression_function_call_parse(jo_parser* parser) { return NULL; }
jo_expression_function_call* jo_expression_function_call_create(jo_expression* function, jo_expression* parameters, uint8_t arity) { 
	jo_expression_function_call* out = (jo_expression_function_call*)malloc(sizeof(jo_expression_function_call));

	out->function = function;
	out->parameters = parameters;
	out->arity = arity;

	return out;
}

void jo_expression_function_call_free(jo_expression_function_call* expr) {
	jo_expression_free(expr->function);

	for (uint8_t i = 0; i < expr->arity; i++) {
		jo_expression_free(&expr->parameters[i]);
	}

	free(expr);
}

// Conditional
void jo_expression_conditional_print(jo_expression_conditional* expr) {}
jo_expression_conditional* jo_expression_conditional_parse(jo_parser* parser) { return NULL; }
jo_expression_conditional* jo_expression_conditional_create(jo_expression* condition, jo_expression* then, jo_expression* otherwise) { 
	jo_expression_conditional* out = (jo_expression_conditional*)malloc(sizeof(jo_expression_conditional));

	out->condition = condition;
	out->then = then;
	out->otherwise = otherwise;

	return out;
}

void jo_expression_conditional_free(jo_expression_conditional* expr) {
	jo_expression_free(expr->condition);
	jo_expression_free(expr->then);
	if(expr->otherwise) jo_expression_free(expr->otherwise);

	free(expr);
}

// For loop
void jo_expression_for_print(jo_expression_for* expr) {}
jo_expression_for* jo_expression_for_parse(jo_parser* parser) { return NULL; }
jo_expression_for* jo_expression_for_create(jo_expression* iterators, uint8_t arity, jo_expression* body) { 
	jo_expression_for* out = (jo_expression_for*)malloc(sizeof(jo_expression_for));

	out->iterators = iterators;
	out->arity = arity;
	out->body = body;

	return out;
}

void jo_expression_for_free(jo_expression_for* expr) {
	for (uint8_t i = 0; i < expr->arity; i++) {
		jo_expression_free(&expr->iterators[i]);
	}

	jo_expression_free(expr->body);

	free(expr);
}

// While loop
void jo_expression_while_print(jo_expression_while* expr) {}
jo_expression_while* jo_expression_while_parse(jo_parser* parser) { return NULL; }
jo_expression_while* jo_expression_while_create(jo_expression* condition, jo_expression* body) { 
	jo_expression_while* out = (jo_expression_while*)malloc(sizeof(jo_expression_while));
	
	out->condition = condition;
	out->body = body;

	return out;
}

void jo_expression_while_free(jo_expression_while* expr) {
	jo_expression_free(expr->condition);
	jo_expression_free(expr->body);

	free(expr);
}

// List literal
void jo_expression_list_print(jo_expression_list* expr) {}
jo_expression_list* jo_expression_list_parse(jo_parser* parser) { return NULL; }
jo_expression_list* jo_expression_list_create(jo_expression* elements, uint32_t len) {
	jo_expression_list* out = (jo_expression_list*)malloc(sizeof(jo_expression_list));

	out->elements = elements;
	out->len = len;

	return out;
}

void jo_expression_list_free(jo_expression_list* expr) {
	for (uint32_t i = 0; i < expr->len; i++) {
		jo_expression_free(&expr->elements[i]);
	}

	free(expr);
}

// Table literal
void jo_expression_table_print(jo_expression_table* expr) {}
jo_expression_table* jo_expression_table_parse(jo_parser* parser) { return NULL; }
jo_expression_table* jo_expression_table_create(jo_expression* keys, jo_expression* values, uint32_t entries) {
	jo_expression_table* out = (jo_expression_table*)malloc(sizeof(jo_expression_table));

	out->entries = entries;
	out->keys = keys;
	out->values = values;

	return out;
}
void jo_expression_table_free(jo_expression_table* expr) {}

// Expression
jo_expression* jo_expression_create(jo_expression_type type, void* expr) {
	jo_expression* out = (jo_expression*)malloc(sizeof(jo_expression));

	out->type = type;
	out->pointer = expr;

	return out;
}

void jo_expression_free(jo_expression* expr) {
	switch (expr->type) {
		case JO_EXPRESSION_IDENTIFIER: jo_expression_identifier_free(expr->identifier); break;
		case JO_EXPRESSION_LITERAL: jo_expression_literal_free(expr->literal); break;
		case JO_EXPRESSION_UNARY: jo_expression_unary_free(expr->unary); break;
		case JO_EXPRESSION_BINARY: jo_expression_binary_free(expr->binary); break;
		case JO_EXPRESSION_STATEMENT: jo_expression_statement_free(expr->statement); break;
		case JO_EXPRESSION_DECLARATION: jo_expression_declaration_free(expr->declaration); break;
		case JO_EXPRESSION_FUNCTION: jo_expression_function_free(expr->function); break;
		case JO_EXPRESSION_FUNCTION_CALL: jo_expression_function_call_free(expr->function_call); break;
		case JO_EXPRESSION_CONDITIONAL: jo_expression_conditional_free(expr->conditional); break;
		case JO_EXPRESSION_FOR: jo_expression_for_free(expr->for_loop); break;
		case JO_EXPRESSION_WHILE: jo_expression_while_free(expr->while_loop); break;
		case JO_EXPRESSION_LIST: jo_expression_list_free(expr->list); break;
		case JO_EXPRESSION_TABLE: jo_expression_table_free(expr->table); break;
	}

	free(expr);
}
