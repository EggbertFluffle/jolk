#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "lexer.h"

// Parser
void jo_parser_print_error(const jo_parser* parser) {
	fprintf(stderr, "Parsing error: ");

	switch (parser->_error) {
		case JO_PARSER_OK: 
			fprintf(stderr, "Ok");
			break;
	}

	fprintf(stderr, " on %s\n", JO_TOKEN_STRING[parser->_tokens[parser->_error_token].type]);
}

[[nodiscard]]
jo_parser* jo_parser_create(const jo_token* tokens, uint32_t tokens_size) {
	jo_parser* out = (jo_parser*)malloc(sizeof(jo_parser));
	if (!out) return NULL;

	out->_current = 0;
	out->_start = 0;

	out->_tokens = tokens;
	out->_tokens_size = tokens_size;

	out->_root = NULL;
	out->_error = JO_PARSER_OK;

	return out;
}

[[nodiscard]]
jo_parser* jo_parser_from_lexer(jo_lexer* lexer) {
	jo_parser* out = jo_parser_create(lexer->_tokens, lexer->_tokens_size);

	lexer->_tokens = NULL;

	return out;
}

[[nodiscard]]
int jo_parser_parse(jo_parser* parser) {
	parser->_root = jo_expression_parse(parser);

	return parser->_root == NULL;
}

[[nodiscard]]
jo_expression* jo_parser_get_root(jo_parser* parser) {
	return parser->_root;
}

void jo_parser_free(jo_parser* parser) {
	jo_expression_free(parser->_root);
	free(parser);
}

// Identifier
[[nodiscard]]
char* jo_expression_identifier_string(jo_expression_identifier* expr) {
	char* out;

	asprintf(&out, "%.*s", (int)expr->len, expr->identifier);

	return out;
}

[[nodiscard]]
jo_expression_identifier* jo_expression_identifier_create(char* identifier, size_t len) { 
	jo_expression_identifier* out = (jo_expression_identifier*)malloc(sizeof(jo_expression_identifier));
	if (!out) return NULL;

	out->identifier = identifier;
	out->len = len;

	return out;
}

[[nodiscard]]
jo_expression_identifier* jo_expression_identifier_parse(jo_parser* parser) { return NULL; }
void jo_expression_identifier_free(jo_expression_identifier* expr) { /* no op */ }

// Literal
[[nodiscard]]
char* jo_expression_literal_string(jo_expression_literal* expr) {
	char* out;

	switch (expr->type) {
		case JO_EXPRESSION_LITERAL_NIL:
			asprintf(&out, "nil");
			break;
		case JO_EXPRESSION_LITERAL_BOOLEAN:
			asprintf(&out, "%s", expr->boolean ? "true" : "false");
			break;
		case JO_EXPRESSION_LITERAL_NUMBER:
			asprintf(&out, "%lf", expr->number);
			break;
		case JO_EXPRESSION_LITERAL_STRING:
			asprintf(&out, "\"%.*s\"", (int)expr->string.len, expr->string.str);
			break;
	}

	return out;
}

[[nodiscard]]
jo_expression_literal* jo_expression_literal_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_literal* jo_expression_literal_create(jo_expression_literal_type type, const void* value) {
	jo_expression_literal* out = (jo_expression_literal*)malloc(sizeof(jo_expression_literal));
	if (!out) return NULL;

	switch (type) {
		case JO_EXPRESSION_LITERAL_NIL:
			memset(out, 0, sizeof(jo_expression_literal));
			break;
		case JO_EXPRESSION_LITERAL_STRING:
			out->string = *((jo_expression_literal_string_literal*)value);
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
[[nodiscard]]
char* jo_expression_unary_string(jo_expression_unary* expr) {
	char* out;

	char* expr_string = jo_expression_string(expr->expr);

	asprintf(&out, "(%c %s)", expr->op == JO_EXPRESSION_UNARY_OPERATOR_NEGATE ? '-' : '!', expr_string);
	free(expr_string);
	return out;
}

[[nodiscard]]
jo_expression_unary* jo_expression_unary_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_unary* jo_expression_unary_create(jo_expression_unary_operator op, jo_expression* expr) { 
	jo_expression_unary* out = (jo_expression_unary*)malloc(sizeof(jo_expression_unary));
	if (!out) return NULL;

	out->op = op;
	out->expr = expr;

	return out;
}

void jo_expression_unary_free(jo_expression_unary* expr) {
	jo_expression_free(expr->expr);
	free(expr);
}

// Binary
[[nodiscard]]
char* jo_expression_binary_string(jo_expression_binary* expr) {
	char* out;

	char* left_string = jo_expression_string(expr->left);
	char* right_string = jo_expression_string(expr->right);
	char* op_string;
	switch (expr->op) {
		case JO_EXPRESSION_BINARY_OPERATOR_PLUS: op_string = "+"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_MINUS: op_string = "-"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_SLASH: op_string = "/"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_STAR: op_string = "*"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_DOUBLE_STAR: op_string = "**"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_CONCAT: op_string = ".."; break;
		case JO_EXPRESSION_BINARY_OPERATOR_EQUAL: op_string = "="; break;
		case JO_EXPRESSION_BINARY_OPERATOR_DOUBLE_EQUAL: op_string = "=="; break;
		case JO_EXPRESSION_BINARY_OPERATOR_BANG_EQUAL: op_string = "!="; break;
		case JO_EXPRESSION_BINARY_OPERATOR_GREATER: op_string = ">"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_GREATER_EQUAL: op_string = ">="; break;
		case JO_EXPRESSION_BINARY_OPERATOR_LESS: op_string = "<"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_LESS_EQUAL: op_string = "<="; break;
		case JO_EXPRESSION_BINARY_OPERATOR_COLON: op_string = ":"; break;
		case JO_EXPRESSION_BINARY_OPERATOR_DOT: op_string = "."; break;
	}

	asprintf(&out, "(%s %s %s)", left_string, op_string, right_string); 
	free(left_string);
	free(right_string);
	return out;
}

[[nodiscard]]
jo_expression_binary* jo_expression_binary_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_binary* jo_expression_binary_create(jo_expression_binary_operator op, jo_expression* left, jo_expression* right) { 
	jo_expression_binary* out = (jo_expression_binary*)malloc(sizeof(jo_expression_binary));
	if (!out) return NULL;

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
[[nodiscard]]
char* jo_expression_statement_string(jo_expression_statement* expr) {
	char* out;

	char* expr_string = jo_expression_string(expr->expr);

	asprintf(&out, "(%s ;)", expr_string);
	free(expr_string);
	return out;
}

[[nodiscard]]
jo_expression_statement* jo_expression_statement_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_statement* jo_expression_statement_create(jo_expression* expr) { 
	jo_expression_statement* out = (jo_expression_statement*)malloc(sizeof(jo_expression_statement));
	if (!out) return NULL;

	out->expr = expr;

	return out;
}

void jo_expression_statement_free(jo_expression_statement* expr) { 
	jo_expression_free(expr->expr);
	free(expr);
}

// Function
[[nodiscard]]
char* jo_expression_function_string(jo_expression_function* expr) {
	char* out;

	char* body_string = jo_expression_string(expr->body);
	char parameter_buffer[1024] = "";
	for (uint8_t i = 0; i < expr->arity; i++) {
		char* param_string = jo_expression_identifier_string(&expr->parameters[i]);
		strcat(param_string, parameter_buffer);
		free(param_string);
	}

	asprintf(&out, "(FUNC (%s) %s)", parameter_buffer, body_string);
	free(body_string);
	return out;
}

[[nodiscard]]
jo_expression_function* jo_expression_function_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_function* jo_expression_function_create(jo_expression_identifier* parameters, uint8_t arity, jo_expression* body) { 
	jo_expression_function* out = (jo_expression_function*)malloc(sizeof(jo_expression_function));
	if (!out) return NULL;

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
[[nodiscard]]
char* jo_expression_declaration_string(jo_expression_declaration* expr) {
	char* out;

	char* type_string = expr->type == JO_EXPRESSION_DECLARATION_CONST ? "const" : "let";
	char* identifier_string = jo_expression_identifier_string(expr->identifier);
	char* initializer_string = jo_expression_string(expr->initializer);
	asprintf(&out, "(%s %s = %s)", type_string, identifier_string, initializer_string);

	free(identifier_string);
	free(initializer_string);
	return out;
}

[[nodiscard]]
jo_expression_declaration* jo_expression_declaration_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_declaration* jo_expression_declaration_create(jo_expression_declaration_type type, jo_expression_identifier* identifier, jo_expression* initializer) { 
	jo_expression_declaration* out = (jo_expression_declaration*)malloc(sizeof(jo_expression_declaration));
	if (!out) return NULL;
	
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
[[nodiscard]]
char* jo_expression_function_call_string(jo_expression_function_call* expr) {
	char* out;

	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// THIS SHOULD BE DYNAMICALLY ALLOCATED AS FUCK
	char parameter_buffer[2048] = ""; 
	for (uint8_t i = 0; i < expr->arity; i++) {
		char* param_string = jo_expression_string(&expr->parameters[i]);
		strcat(param_string, parameter_buffer);
		strcat(", ", parameter_buffer);
		free(param_string);
	}
	char* function_string = jo_expression_string(expr->function);

	asprintf(&out, "%s(%s)", function_string, parameter_buffer);
	// free(parameter_buffer);
	free(function_string);
	return out;
}

[[nodiscard]]
jo_expression_function_call* jo_expression_function_call_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_function_call* jo_expression_function_call_create(jo_expression* function, jo_expression* parameters, uint8_t arity) { 
	jo_expression_function_call* out = (jo_expression_function_call*)malloc(sizeof(jo_expression_function_call));
	if (!out) return NULL;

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
[[nodiscard]]
char* jo_expression_conditional_string(jo_expression_conditional* expr) {
	char* out;

	char* condition_string = jo_expression_string(expr->condition);
	char* then_string = jo_expression_string(expr->then);
	if (expr->otherwise) {
		char* otherwise_string = jo_expression_string(expr->otherwise);
		asprintf(&out, "(IF %s THEN %s OTHERWISE %s)", condition_string, then_string, otherwise_string);
		free(otherwise_string);
	} else {
		asprintf(&out, "(IF %s THEN %s)", condition_string, then_string);
	}

	free(condition_string);
	free(then_string);
	return out;
}

[[nodiscard]]
jo_expression_conditional* jo_expression_conditional_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_conditional* jo_expression_conditional_create(jo_expression* condition, jo_expression* then, jo_expression* otherwise) { 
	jo_expression_conditional* out = (jo_expression_conditional*)malloc(sizeof(jo_expression_conditional));
	if (!out) return NULL;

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
[[nodiscard]]
char* jo_expression_for_string(jo_expression_for* expr) {
	char* out;

	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// THIS SHOULD BE DYNAMICALLY ALLOCATED AS FUCK
	char iterator_buffer[2048] = ""; 
	for (uint8_t i = 0; i < expr->arity; i++) {
		char* iter_string = jo_expression_string(&expr->iterators[i]);
		strcat(iter_string, iterator_buffer);
		strcat(", ", iterator_buffer);
		free(iter_string);
	}
	char* body_string = jo_expression_string(expr->body);

	asprintf(&out, "(FOR (%s) DO %s)", iterator_buffer, body_string);
	// free(iterator_buffer);
	free(body_string);
	return out;
}

[[nodiscard]]
jo_expression_for* jo_expression_for_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_for* jo_expression_for_create(jo_expression* iterators, uint8_t arity, jo_expression* body) { 
	jo_expression_for* out = (jo_expression_for*)malloc(sizeof(jo_expression_for));
	if (!out) return NULL;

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
[[nodiscard]]
char* jo_expression_while_string(jo_expression_while* expr) {
	char* out;

	char* condition_string = jo_expression_string(expr->condition);
	char* body_string = jo_expression_string(expr->body);
	asprintf(&out, "(WHILE %s DO %s)", condition_string, body_string);

	free(condition_string);
	free(body_string);
	return out;
}

[[nodiscard]]
jo_expression_while* jo_expression_while_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_while* jo_expression_while_create(jo_expression* condition, jo_expression* body) { 
	jo_expression_while* out = (jo_expression_while*)malloc(sizeof(jo_expression_while));
	if (!out) return NULL;
	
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
[[nodiscard]]
char* jo_expression_list_string(jo_expression_list* expr) {
	char* out;

	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// THIS SHOULD BE DYNAMICALLY ALLOCATED AS FUCK
	char element_buffer[2048] = ""; 
	for (uint8_t i = 0; i < expr->len; i++) {
		char* el_string = jo_expression_string(&expr->elements[i]);
		strcat(el_string, element_buffer);
		strcat(", ", element_buffer);
		free(el_string);
	}

	asprintf(&out, "[%s]", element_buffer);
	// free(element_buffer);
	return out;
}

[[nodiscard]]
jo_expression_list* jo_expression_list_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_list* jo_expression_list_create(jo_expression* elements, uint32_t len) {
	jo_expression_list* out = (jo_expression_list*)malloc(sizeof(jo_expression_list));
	if (!out) return NULL;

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
[[nodiscard]]
char* jo_expression_table_string(jo_expression_table* expr) {
	char* out;

	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// THIS SHOULD BE DYNAMICALLY ALLOCATED AS FUCK
	char entry_buffer[2048] = ""; 
	for (uint8_t i = 0; i < expr->entries; i++) {
		char* key_string = jo_expression_string(&expr->keys[i]);
		char* value_string = jo_expression_string(&expr->values[i]);

		strcat(key_string, entry_buffer);
		strcat(" = ", entry_buffer);
		strcat(value_string, entry_buffer);
		strcat(", ", entry_buffer);

		free(key_string);
		free(value_string);
	}

	asprintf(&out, "{ %s }", entry_buffer);
	// free(entry_buffer);
	return out;
}

[[nodiscard]]
jo_expression_table* jo_expression_table_parse(jo_parser* parser) { return NULL; }

[[nodiscard]]
jo_expression_table* jo_expression_table_create(jo_expression* keys, jo_expression* values, uint32_t entries) {
	jo_expression_table* out = (jo_expression_table*)malloc(sizeof(jo_expression_table));
	if (!out) return NULL;

	out->entries = entries;
	out->keys = keys;
	out->values = values;

	return out;
}
void jo_expression_table_free(jo_expression_table* expr) {}

// Root
[[nodiscard]]
char* jo_expression_root_string(jo_expression_root* expr) {
	char* out;

	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// TODO
	// THIS SHOULD BE DYNAMICALLY ALLOCATED AS FUCK
	char expression_buffer[2048] = ""; 
	for (uint8_t i = 0;; i++) {
		char* expr_string = jo_expression_string(&expr->body[i]);
		strcat(expr_string, expression_buffer);
		free(expr_string);
		if (expr->body[i].type != JO_EXPRESSION_STATEMENT) { break; }
		strcat("; ", expression_buffer);
	}

	asprintf(&out, "%s", expression_buffer);
	// free(expression_buffer);
	return out;
}

jo_expression_root* jo_expression_root_parse(jo_parser* parser) { return NULL; }
jo_expression_root* jo_expression_root_create(jo_expression* body) {
	jo_expression_root* out = (jo_expression_root*)malloc(sizeof(jo_expression_root));
	if (!out) return NULL;

	out->body = body;
	
	return out;
}

void jo_expression_root_free(jo_expression_root* expr) {
	for (size_t i = 0;; i++) {
		if (expr->body[i].type != JO_EXPRESSION_STATEMENT) {
			jo_expression_free(&expr->body[i]);
			break;
		}

		jo_expression_free(&expr->body[i]);
	}

	free(expr);
}

// Expression
char* jo_expression_string(jo_expression* expr) {
	switch (expr->type) {
		case JO_EXPRESSION_IDENTIFIER: return jo_expression_identifier_string(expr->identifier); break;
		case JO_EXPRESSION_LITERAL: return jo_expression_literal_string(expr->literal); break;
		case JO_EXPRESSION_UNARY: return jo_expression_unary_string(expr->unary); break;
		case JO_EXPRESSION_BINARY: return jo_expression_binary_string(expr->binary); break;
		case JO_EXPRESSION_STATEMENT: return jo_expression_statement_string(expr->statement); break;
		case JO_EXPRESSION_DECLARATION: return jo_expression_declaration_string(expr->declaration); break;
		case JO_EXPRESSION_FUNCTION: return jo_expression_function_string(expr->function); break;
		case JO_EXPRESSION_FUNCTION_CALL: return jo_expression_function_call_string(expr->function_call); break;
		case JO_EXPRESSION_CONDITIONAL: return jo_expression_conditional_string(expr->conditional); break;
		case JO_EXPRESSION_FOR: return jo_expression_for_string(expr->for_loop); break;
		case JO_EXPRESSION_WHILE: return jo_expression_while_string(expr->while_loop); break;
		case JO_EXPRESSION_LIST: return jo_expression_list_string(expr->list); break;
		case JO_EXPRESSION_TABLE: return jo_expression_table_string(expr->table); break;
		case JO_EXPRESSION_ROOT: return jo_expression_root_string(expr->root); break;
	}
}

jo_expression* jo_expression_parse(jo_parser* parser) { return NULL; }

jo_expression* jo_expression_create(jo_expression_type type, void* expr) {
	jo_expression* out = (jo_expression*)malloc(sizeof(jo_expression));
	if (!out) return NULL;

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
		case JO_EXPRESSION_ROOT: jo_expression_root_free(expr->root); break;
	}

	free(expr);
}
