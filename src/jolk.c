#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <readline/readline.h>
#include <readline/history.h>
#include <sys/stat.h>

#include "lexer.h"

int repl() {
	printf("Welcome to the Jolk REPL\n");

	char quit = 0;
	char* line;

	while(!quit) {
		if ((line = readline("> ")) == NULL) {
			quit = 1;
			continue;
		}

		size_t line_len = strlen(line);
		if (line_len) { add_history(line); } // Line isn't emtpy

		jo_lexer* lexer = jo_lexer_create(line);
		if(jo_lexer_scan_tokens(lexer) != 0) {
			char* err_str = jo_lexer_get_err_str(lexer);
			printf("%s\n", err_str);
			free(err_str);
			return 1;
		}
		jo_debug_token_list(lexer);

		jo_lexer_free(lexer);
		free(line);
	}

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

	char* source_buffer = (char*)malloc(sizeof(char) * st.st_size);
	size_t bytes = fread(source_buffer, sizeof(char), st.st_size, f);
	if(ferror(f) != 0) {
		perror("fread");
		return 1;
	} else if(bytes != st.st_size) {
		printf("Expected %ld bytes, read %ld bytes\n", st.st_size, bytes);
		return 1;
	}

	printf("%s\n", source_buffer);

	jo_lexer* lexer = jo_lexer_create(source_buffer);
	if(jo_lexer_scan_tokens(lexer) != 0) {
		char* err_str = jo_lexer_get_err_str(lexer);
		printf("%s\n", err_str);
		free(err_str);
		return 1;
	}
	jo_debug_token_list(lexer);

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


