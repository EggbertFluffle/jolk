#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <readline/readline.h>
#include <readline/history.h>
#include <sys/stat.h>

#include "lexer.h"
#include "parser.h"

int repl() {
	printf("Welcome to the Jolk REPL\n");

	// char quit = 0;
	char* line;

	// while(!quit) {
	if ((line = readline("> ")) == NULL) {
		// quit = 1;
		// continue;
	}

	size_t line_len = strlen(line);
	if (line_len) { add_history(line); } // Line isn't emtpy

	jo_lexer* lexer = jo_lexer_create(line);
	if(jo_lexer_scan_tokens(lexer) != 0) {
		jo_lexer_print_error(lexer);
		return 1;
	}

	size_t tokens_len;
	const jo_token* tokens = jo_lexer_get_tokens(lexer, &tokens_len);

	jo_parser* parser = jo_parser_create(tokens, tokens_len);

	jo_parser_free(parser);
	jo_lexer_free(lexer);
	free(line);
	// }

	return 0;
}

int file(char* file_path) {
	printf("Interpreting file %s\n", file_path);

	struct stat st;
	if (stat(file_path, &st)) {
		perror("stat");
		return 1;
	}

	FILE* f = fopen(file_path, "r");
	if (!f) {
		perror("fopen");
		return 1;
	}

	char* source_buffer = (char*)malloc(sizeof(char) * (st.st_size + 1));
	if (!source_buffer) {
		fclose(f);
		perror("calloc");
		return 1;
	}

	size_t bytes = fread(source_buffer, sizeof(char), st.st_size, f);
	if(ferror(f) != 0) {
		perror("fread");

		free(source_buffer);
		fclose(f);
		return 1;
	} 
	source_buffer[bytes] = '\0';

	jo_lexer* lexer = jo_lexer_create(source_buffer);
	if(jo_lexer_scan_tokens(lexer) != 0) {
		jo_lexer_print_error(lexer);

		free(source_buffer);
		fclose(f);
		return 1;
	}
	jo_debug_token_list(lexer);

	free(source_buffer);
	jo_lexer_free(lexer);
	fclose(f);

	return 0;
}

int main(int argc, char** argv) {
	if (argc == 1) { // Produce REPL if no files
		return repl();
	} else if (argc == 2) {
		return file(argv[1]);
	}

	return 1;
}


