#include "../src/lexer.h"
#include "../src/parser.h"
#include <stdio.h>
#include <string.h>

typedef struct jo_lexer_test {
	const char* source;
	size_t expected_count;
	const jo_token_type* expected_toks;
} jo_lexer_test;

const jo_lexer_test lexer_tests[] = {
	{ "12354", 1, (const jo_token_type[]){ JO_NUMBER } },
	{ "\"Hello world\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "12354,12345", 3, (const jo_token_type[]){ JO_NUMBER, JO_COMMA, JO_NUMBER } },
	{ "123.54,1234.5", 3, (const jo_token_type[]){ JO_NUMBER, JO_COMMA, JO_NUMBER } },
	{ "\"hello\"..\" world\"", 3, (const jo_token_type[]){ JO_STRING, JO_CONCAT, JO_STRING } },
	{ "let string = \"Harrison DiAmbrosio\"", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_STRING } },
	{ "let number = 10", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER } },
	{ "let list = [ 1, 2, 3 ]", 10, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACKET, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_RIGHT_BRACKET } },
	{ "let list = [ 10, 20, 30 ]", 10, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACKET, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_RIGHT_BRACKET } },
	{ "let nothing = nil", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_NIL } },
	{ "const pi = 3.14159", 4, (const jo_token_type[]){ JO_CONST, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER } },
	{ "let pn = { number | print(number) }", 11, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACE, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "let greet_egg = { print(\"Hello Eggbert!\") }", 9, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "const heights = { \"harrison\" = 600, \"adrian\" = 500, \"dexter\" = 400 }", 16, (const jo_token_type[]){ JO_CONST, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACE, JO_STRING, JO_EQUAL, JO_NUMBER, JO_COMMA, JO_STRING, JO_EQUAL, JO_NUMBER, JO_COMMA, JO_STRING, JO_EQUAL, JO_NUMBER, JO_RIGHT_BRACE } },
	{ "print(heights.harrison == (heights[\"adrian\"] + 100))", 15, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_DOUBLE_EQUAL, JO_LEFT_PAREN, JO_IDENTIFIER, JO_LEFT_BRACKET, JO_STRING, JO_RIGHT_BRACKET, JO_PLUS, JO_NUMBER, JO_RIGHT_PAREN, JO_RIGHT_PAREN } },
	{ "if n == 10 do { print(\"n is equal to 10\") } else { print(\"n is NOT equal to 10\") }", 18, (const jo_token_type[]){ JO_IF, JO_IDENTIFIER, JO_DOUBLE_EQUAL, JO_NUMBER, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE, JO_ELSE, JO_LEFT_BRACE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "let equal = if n == 10 do { true } else { false }", 15, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_IF, JO_IDENTIFIER, JO_DOUBLE_EQUAL, JO_NUMBER, JO_DO, JO_LEFT_BRACE, JO_TRUE, JO_RIGHT_BRACE, JO_ELSE, JO_LEFT_BRACE, JO_FALSE, JO_RIGHT_BRACE } },
	{ "if open(\"file.txt\") do { file | const contents = read(file) print(contents) } else { print(\"Could not open file\") }", 28, (const jo_token_type[]){ JO_IF, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_PIPE, JO_CONST, JO_IDENTIFIER, JO_EQUAL, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE, JO_ELSE, JO_LEFT_BRACE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "for keys(heights), vals(heights) do { name, height | print(name, height) }", 24, (const jo_token_type[]){ JO_FOR, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_COMMA, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_COMMA, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_COMMA, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "person.greet(\"adrian\")", 6, (const jo_token_type[]){ JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN } },
	{ "person:introduce()", 5, (const jo_token_type[]){ JO_IDENTIFIER, JO_COLON, JO_IDENTIFIER, JO_LEFT_PAREN, JO_RIGHT_PAREN } },
	{ "person:introduce();", 6, (const jo_token_type[]){ JO_IDENTIFIER, JO_COLON, JO_IDENTIFIER, JO_LEFT_PAREN, JO_RIGHT_PAREN, JO_SEMI_COLON } },
	{ "()", 2, (const jo_token_type[]){ JO_LEFT_PAREN, JO_RIGHT_PAREN } },
	{ "{}", 2, (const jo_token_type[]){ JO_LEFT_BRACE, JO_RIGHT_BRACE } },
	{ "[]", 2, (const jo_token_type[]){ JO_LEFT_BRACKET, JO_RIGHT_BRACKET } },
	{ "(((", 3, (const jo_token_type[]){ JO_LEFT_PAREN, JO_LEFT_PAREN, JO_LEFT_PAREN } },
	{ "[[1]]", 5, (const jo_token_type[]){ JO_LEFT_BRACKET, JO_LEFT_BRACKET, JO_NUMBER, JO_RIGHT_BRACKET, JO_RIGHT_BRACKET } },
	{ "a[b[1]]", 7, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_BRACKET, JO_IDENTIFIER, JO_LEFT_BRACKET, JO_NUMBER, JO_RIGHT_BRACKET, JO_RIGHT_BRACKET } },
	{ "f(g(h()))", 9, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_LEFT_PAREN, JO_RIGHT_PAREN, JO_RIGHT_PAREN, JO_RIGHT_PAREN } },
	{ "{|}", 3, (const jo_token_type[]){ JO_LEFT_BRACE, JO_PIPE, JO_RIGHT_BRACE } },
	{ "{||}", 4, (const jo_token_type[]){ JO_LEFT_BRACE, JO_PIPE, JO_PIPE, JO_RIGHT_BRACE } },
	{ "{n|print(n)}", 8, (const jo_token_type[]){ JO_LEFT_BRACE, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "{ a, b | a + b }", 9, (const jo_token_type[]){ JO_LEFT_BRACE, JO_IDENTIFIER, JO_COMMA, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_PLUS, JO_IDENTIFIER, JO_RIGHT_BRACE } },
	{ "+", 1, (const jo_token_type[]){ JO_PLUS } },
	{ "++", 2, (const jo_token_type[]){ JO_PLUS, JO_PLUS } },
	{ "+++", 3, (const jo_token_type[]){ JO_PLUS, JO_PLUS, JO_PLUS } },
	{ "-", 1, (const jo_token_type[]){ JO_MINUS } },
	{ ".", 1, (const jo_token_type[]){ JO_DOT } },
	{ "..", 1, (const jo_token_type[]){ JO_CONCAT } },
	{ "...", 2, (const jo_token_type[]){ JO_CONCAT, JO_DOT } },
	{ "....", 2, (const jo_token_type[]){ JO_CONCAT, JO_CONCAT } },
	{ "a.b", 3, (const jo_token_type[]){ JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER } },
	{ "a..b", 3, (const jo_token_type[]){ JO_IDENTIFIER, JO_CONCAT, JO_IDENTIFIER } },
	{ "a.b.c.d", 7, (const jo_token_type[]){ JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER } },
	{ "a.b..c.d", 7, (const jo_token_type[]){ JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_CONCAT, JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER } },
	{ "a.b:c()", 7, (const jo_token_type[]){ JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_COLON, JO_IDENTIFIER, JO_LEFT_PAREN, JO_RIGHT_PAREN } },
	{ "a::b", 4, (const jo_token_type[]){ JO_IDENTIFIER, JO_COLON, JO_COLON, JO_IDENTIFIER } },
	{ "1..2", 3, (const jo_token_type[]){ JO_NUMBER, JO_CONCAT, JO_NUMBER } },
	{ "10..20", 3, (const jo_token_type[]){ JO_NUMBER, JO_CONCAT, JO_NUMBER } },
	{ "1.5..2", 3, (const jo_token_type[]){ JO_NUMBER, JO_CONCAT, JO_NUMBER } },
	{ "1..\"a\"", 3, (const jo_token_type[]){ JO_NUMBER, JO_CONCAT, JO_STRING } },
	{ "\"a\"..1", 3, (const jo_token_type[]){ JO_STRING, JO_CONCAT, JO_NUMBER } },
	{ "1.", 2, (const jo_token_type[]){ JO_NUMBER, JO_DOT } },
	{ ".5", 2, (const jo_token_type[]){ JO_DOT, JO_NUMBER } },
	{ "x.5", 3, (const jo_token_type[]){ JO_IDENTIFIER, JO_DOT, JO_NUMBER } },
	{ "1 2", 2, (const jo_token_type[]){ JO_NUMBER, JO_NUMBER } },
	{ "1.2 3.4", 2, (const jo_token_type[]){ JO_NUMBER, JO_NUMBER } },
	{ "12abc", 2, (const jo_token_type[]){ JO_NUMBER, JO_IDENTIFIER } },
	{ "f(1,2)", 6, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_PAREN, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_RIGHT_PAREN } },
	{ "[1,2]", 5, (const jo_token_type[]){ JO_LEFT_BRACKET, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_RIGHT_BRACKET } },
	{ "letter", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "trueish", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "falsey", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "iffy", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "elseif", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "format", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "whilst", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "_", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "_x", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "x_1_", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "abc12", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "let", 1, (const jo_token_type[]){ JO_LET } },
	{ "const", 1, (const jo_token_type[]){ JO_CONST } },
	{ "do", 1, (const jo_token_type[]){ JO_DO } },
	{ "if", 1, (const jo_token_type[]){ JO_IF } },
	{ "else", 1, (const jo_token_type[]){ JO_ELSE } },
	{ "for", 1, (const jo_token_type[]){ JO_FOR } },
	{ "while", 1, (const jo_token_type[]){ JO_WHILE } },
	{ "nil", 1, (const jo_token_type[]){ JO_NIL } },
	{ "true", 1, (const jo_token_type[]){ JO_TRUE } },
	{ "false", 1, (const jo_token_type[]){ JO_FALSE } },
	{ "if !done do { }", 6, (const jo_token_type[]){ JO_IF, JO_BANG, JO_IDENTIFIER, JO_DO, JO_LEFT_BRACE, JO_RIGHT_BRACE } },
	{ "if a != b do { } else { }", 11, (const jo_token_type[]){ JO_IF, JO_IDENTIFIER, JO_BANG_EQUAL, JO_IDENTIFIER, JO_DO, JO_LEFT_BRACE, JO_RIGHT_BRACE, JO_ELSE, JO_LEFT_BRACE, JO_RIGHT_BRACE } },
	{ "if x >= 1 do { } else if x < 0 do { }", 15, (const jo_token_type[]){ JO_IF, JO_IDENTIFIER, JO_GREATER_EQUAL, JO_NUMBER, JO_DO, JO_LEFT_BRACE, JO_RIGHT_BRACE, JO_ELSE, JO_IF, JO_IDENTIFIER, JO_LESS, JO_NUMBER, JO_DO, JO_LEFT_BRACE, JO_RIGHT_BRACE } },
	{ "while i <= 10 do { i = i + 1 }", 12, (const jo_token_type[]){ JO_WHILE, JO_IDENTIFIER, JO_LESS_EQUAL, JO_NUMBER, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_EQUAL, JO_IDENTIFIER, JO_PLUS, JO_NUMBER, JO_RIGHT_BRACE } },
	{ "for vals(list) do { i | print(i) }", 14, (const jo_token_type[]){ JO_FOR, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "let person = { name = \"Harrison\", age = 21, }", 14, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACE, JO_IDENTIFIER, JO_EQUAL, JO_STRING, JO_COMMA, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER, JO_COMMA, JO_RIGHT_BRACE } },
	{ "greet = { other | print(\"How are you, \" .. other) }", 13, (const jo_token_type[]){ JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACE, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_CONCAT, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "print(\"I am \" .. self.age .. \" years old\")", 10, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_CONCAT, JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_CONCAT, JO_STRING, JO_RIGHT_PAREN } },
	{ "heights[\"a\"]=heights.b+1", 11, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_BRACKET, JO_STRING, JO_RIGHT_BRACKET, JO_EQUAL, JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_PLUS, JO_NUMBER } },
	{ "#", 0, NULL },
	{ "##", 0, NULL },
	{ "\n#", 0, NULL },
	{ "# just a comment", 0, NULL },
	{ "# let if else { } \"", 0, NULL },
	{ "# comment\n", 0, NULL },
	{ "# c1\n# c2\n# c3", 0, NULL },
	{ "let a = 1 # trailing comments should be ignored", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER } },
	{ "# c\nlet a = 1", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER } },
	{ "a # b\nc", 2, (const jo_token_type[]){ JO_IDENTIFIER, JO_IDENTIFIER } },
	{ "a#b", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "1#2", 1, (const jo_token_type[]){ JO_NUMBER } },
	{ "# c\r\nx", 1, (const jo_token_type[]){ JO_IDENTIFIER } },
	{ "x = 1 # c\ny = 2", 6, (const jo_token_type[]){ JO_IDENTIFIER, JO_EQUAL, JO_NUMBER, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER } },
	{ "print(\"a\") # print(\"b\")", 4, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN } },
	{ "\"a\" # c \"b\"", 1, (const jo_token_type[]){ JO_STRING } },   
	{ "\"\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"a b  c\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"a\" \"b\"", 2, (const jo_token_type[]){ JO_STRING, JO_STRING } },
	{ "\"a\"\"b\"", 2, (const jo_token_type[]){ JO_STRING, JO_STRING } },
	{ "\"# not a comment\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"a..b\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"let if else nil true\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"{ x | print(x) }\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"== != <= >=\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"he said \\\"hi\\\"\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"\\\\\"", 1, (const jo_token_type[]){ JO_STRING } },
	{ "\"\\\\\" \"x\"", 2, (const jo_token_type[]){ JO_STRING, JO_STRING } },
	{ "\"a\" .. \"b\" .. \"c\"", 5, (const jo_token_type[]){ JO_STRING, JO_CONCAT, JO_STRING, JO_CONCAT, JO_STRING } },
	{ "\"a\"..\"b\"..\"c\"", 5, (const jo_token_type[]){ JO_STRING, JO_CONCAT, JO_STRING, JO_CONCAT, JO_STRING } },
	{ "x=\"a\"", 3, (const jo_token_type[]){ JO_IDENTIFIER, JO_EQUAL, JO_STRING } },
	{ "print(\"a\",\"b\")", 6, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_COMMA, JO_STRING, JO_RIGHT_PAREN } },
};

int lexer_test(size_t i) {
	const jo_lexer_test* test = &lexer_tests[i];

	jo_lexer* lexer = jo_lexer_create(test->source);
	if (jo_lexer_scan_tokens(lexer)) {
		printf("%3.ld | FAIL | \"%s\": ", i, test->source);
		jo_lexer_print_error(lexer);
		jo_lexer_free(lexer);
		return 1;
	};

	int pass = 1;

	size_t expected_count = test->expected_count;
	const jo_token_type* expected_toks = test->expected_toks;

	size_t actual_count;
	const jo_token* actual_toks = jo_lexer_get_tokens(lexer, &actual_count);

	for (size_t i = 0; i < (actual_count < expected_count ? actual_count : expected_count); i++) {
		if (expected_toks[i] != actual_toks[i].type) {
			pass = 0;
			break;
		}
	}

	printf("%3.ld | %s | \"%s\": \n", i, pass ? "PASS" : "FAIL", test->source);

	if (!pass) {
		printf("\tExpected: ");
		for (size_t i = 0; i < test->expected_count - 1; i++) {
			printf("%s, ", JO_TOKEN_STRING[test->expected_toks[i]]);
		}
		printf("%s\n", JO_TOKEN_STRING[test->expected_toks[test->expected_count - 1]]);

		printf("\tActual:   ");
		for (size_t i = 0; i < actual_count - 1; i++) {
			printf("%s, ", JO_TOKEN_STRING[actual_toks[i].type]);
		}
		printf("%s\n\n", JO_TOKEN_STRING[actual_toks[actual_count - 1].type]);
	}

	jo_lexer_free(lexer);

	return pass;
}

void lexer_suite() {
	const unsigned long test_count = sizeof(lexer_tests) / sizeof(jo_lexer_test);
	int pass = 0;

	printf("Running %ld tests on lexer:\n", test_count);
	for (size_t i = 0; i < test_count; i++) {
		pass += lexer_test(i) ? 1 : 0;
	}

	printf("----------\nTEST RESULTS: %d PASS : %ld FAIL\n----------\n", pass, test_count - pass);
}

typedef struct jo_parser_test {
	const char* source;
	const char* expected_ast;
} jo_parser_test;

const jo_parser_test parser_tests[] = { 
	{ "1 + 2", "(1 + 2)" },
	{ "1 + 2 * 2", "(1 + (2 * 2))" },
	{ "1 * 2 * 2", "((1 * 2) * 2)" }
};

int parser_test(size_t i) {
	const jo_parser_test* test = &parser_tests[i];

	jo_lexer* lexer = jo_lexer_create(test->source);
	if (jo_lexer_scan_tokens(lexer)) {
		printf("%3.ld | FAIL | \"%s\": ", i, test->source);
		jo_lexer_print_error(lexer);
		jo_lexer_free(lexer);
		return 1;
	};

	jo_parser* parser = jo_parser_from_lexer(lexer);
	if(jo_parser_parse(parser)) {
		printf("%3.ld | FAIL | \"%s\": ", i, test->source);
		jo_parser_print_error(parser);
		jo_parser_free(parser);
		jo_lexer_free(lexer);
		return 1;
	}

	int pass = 1;

	jo_expression* root = jo_parser_get_root(parser);
	char* actual_ast = jo_expression_string(root);
	if (strcmp(test->expected_ast, actual_ast) != 0) { pass = 0; }

	printf("%3.ld | %s | \"%s\": \n", i, pass ? "PASS" : "FAIL", test->source);

	if(!pass) {
		printf("\tExpected: %s\n", test->expected_ast);
		printf("\tActual:   %s\n", jo_expression_string(root));
	}

	jo_parser_free(parser);
	free(actual_ast);

	return pass;
}

void parser_suite() {
	const unsigned long test_count = sizeof(parser_tests) / sizeof(jo_parser_test);
	int pass = 0;

	printf("Running %ld tests on parser:\n", test_count);
	for (size_t i = 0; i < test_count; i++) {
		pass += parser_test(i) ? 1 : 0;
	}

	printf("----------\nTEST RESULTS: %d PASS : %ld FAIL\n----------\n", pass, test_count - pass);
}

int main() {
	lexer_suite();
	return 0;
}
