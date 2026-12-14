#include "../src/lexer.h"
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
	{ "let string = \"Harrison DiAmbrosio\"", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_STRING } },
	{ "let number = 10", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER } },
	{ "let list = [ 1, 2, 3 ]", 10, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACKET, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_COMMA, JO_NUMBER, JO_RIGHT_BRACE } },
	{ "let nothing = nil", 4, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_NIL } },
	{ "const pi = 3.14159", 4, (const jo_token_type[]){ JO_CONST, JO_IDENTIFIER, JO_EQUAL, JO_NUMBER } },
	{ "let pn = { number | print(number) }", 11, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACKET, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "let greet_egg = { print(\"Hello Eggbert!\") }", 9, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACKET, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "const heights = { \"harrison\" = 600, \"adrian\" = 500, \"dexter\" = 400 }", 16, (const jo_token_type[]){ JO_CONST, JO_IDENTIFIER, JO_EQUAL, JO_LEFT_BRACE, JO_STRING, JO_EQUAL, JO_NUMBER, JO_COMMA, JO_STRING, JO_EQUAL, JO_NUMBER, JO_COMMA, JO_STRING, JO_EQUAL, JO_NUMBER, JO_RIGHT_BRACE } },
	{ "print(heights.harrison == (heights[\"adrian\"] + 100))", 15, (const jo_token_type[]){ JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_DOUBLE_EQUAL, JO_LEFT_PAREN, JO_IDENTIFIER, JO_LEFT_BRACKET, JO_STRING, JO_RIGHT_BRACKET, JO_PLUS, JO_NUMBER, JO_RIGHT_PAREN, JO_RIGHT_PAREN } },
	{ "if n == 10 do { print(\"n is equal to 10\") } else { print(\"n is NOT equal to 10\") }", 18, (const jo_token_type[]){ JO_IF, JO_IDENTIFIER, JO_DOUBLE_EQUAL, JO_NUMBER, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE, JO_ELSE, JO_LEFT_BRACE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "let equal = if n == 10 do { true } else { false }", 15, (const jo_token_type[]){ JO_LET, JO_IDENTIFIER, JO_EQUAL, JO_IF, JO_IDENTIFIER, JO_DOUBLE_EQUAL, JO_NUMBER, JO_DO, JO_LEFT_BRACE, JO_TRUE, JO_RIGHT_BRACE, JO_ELSE, JO_LEFT_BRACE, JO_FALSE, JO_RIGHT_BRACE } },
	{ "if open(\"file.txt\") do { file | const contents = read(file) print(contents) } else { print(\"Could not open file\") }", 28, (const jo_token_type[]){ JO_IF, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_PIPE, JO_CONST, JO_IDENTIFIER, JO_EQUAL, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE, JO_ELSE, JO_LEFT_BRACE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN, JO_RIGHT_BRACE } },
	{ "for keys(heights), vals(heights) do { name, height | print(name, height) } }", 24, (const jo_token_type[]){ JO_FOR, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_COMMA, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_DO, JO_LEFT_BRACE, JO_IDENTIFIER, JO_COMMA, JO_IDENTIFIER, JO_PIPE, JO_IDENTIFIER, JO_LEFT_PAREN, JO_IDENTIFIER, JO_COMMA, JO_IDENTIFIER, JO_RIGHT_PAREN, JO_RIGHT_BRACE, JO_RIGHT_BRACE } },
	{ "person.greet(\"adrian\")", 6, (const jo_token_type[]){ JO_IDENTIFIER, JO_DOT, JO_IDENTIFIER, JO_LEFT_PAREN, JO_STRING, JO_RIGHT_PAREN } },
	{ "person:introduce()", 5, (const jo_token_type[]){ JO_IDENTIFIER, JO_COLON, JO_IDENTIFIER, JO_LEFT_PAREN, JO_RIGHT_PAREN } },
};

int lexer_test(const jo_lexer_test* test) {
	printf("\t[i]\t\"%s\":\t", test->source);

	jo_lexer* lexer = jo_lexer_create(test->source);
	if (jo_lexer_scan_tokens(lexer)) {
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

	printf("%s\n", pass ? "PASS" : "FAIL");

	if (!pass) {
		printf("\tExpected: ");
		for (size_t i = 0; i < test->expected_count - 1; i++) {
			printf("%s, ", JO_TOKEN_STRING[test->expected_toks[i]]);
		}
		printf("%s\n", JO_TOKEN_STRING[test->expected_toks[test->expected_count - 1]]);

		printf("\tActual: ");
		for (size_t i = 0; i < actual_count - 1; i++) {
			printf("%s, ", JO_TOKEN_STRING[actual_toks[i].type]);
		}
		printf("%s\n", JO_TOKEN_STRING[actual_toks[actual_count - 1].type]);
	}

	jo_lexer_free(lexer);

	return pass;
}

void lexer_suite() {
	const unsigned long test_count = sizeof(lexer_tests) / sizeof(jo_lexer_test);
	int pass = 0;

	printf("Running %ld tests on lexer:\n", test_count);
	for (size_t i = 0; i < test_count; i++) {
		pass += lexer_test(&lexer_tests[i]) ? 1 : 0;
	}

	printf("----------\nTEST RESULTS: %d PASS : %ld FAIL\n----------\n", pass, test_count - pass);
}

int main() {
	lexer_suite();
	return 0;
}
