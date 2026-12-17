#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "lexer.h"

typedef enum {
    ALL = 0,
    LEXER,
    PARSE,
    CODEGEN
} CompilerStage;

typedef struct {
    char* filepath;
    CompilerStage stage;
} CompilerOptions;

static int read_arguments(CompilerOptions* options, const int argc, const char *argv[]) {

    if (argc > 3) {
        fprintf(stderr,"Too many arguments\n");
        return 1;
    }
    if (argc < 2) {
        fprintf(stderr,"Too few arguments\n");
        return 1;
    }

    options->filepath = malloc(512);
    strcpy(options->filepath, argv[1]);

    options->stage = ALL;
    if (argc == 3) {
        const char* intermediate_stage_option = argv[2];
        if (strcmp(intermediate_stage_option, "--lex") == 0) {
            options->stage = LEXER;
        } else if (strcmp(intermediate_stage_option, "--parse") == 0) {
            options->stage = PARSE;
        } else if (strcmp(intermediate_stage_option, "--codegen") == 0) {
            options->stage = CODEGEN;
        } else {
            fprintf(stderr, "Unrecognized argument for compile stage: \"%s\"\n", intermediate_stage_option);
            return 1;
        }
    }

    return 0;
}

int compile_driver(const CompilerOptions options) {
    char preprocess_command[1024];
    char preprocessed_filename[1024];
    sprintf(preprocessed_filename, "%s.i", options.filepath);
    sprintf(preprocess_command, "gcc -E -P %s -o %s", options.filepath, preprocessed_filename);
    if (system(preprocess_command) != 0) {
        fprintf(stderr, "Failed to preprocess file: %s\n", preprocess_command);
        return 1;
    }
    printf("Preprocessing: Success\n");
    // compile here...
    // Load preprocessed file...
    TokenList tokens = {0};
    lex_file(preprocessed_filename, &tokens);
    // assemble here
    token_list_free(&tokens);
    return 0;
}

int main(const int argc, const char *argv[]) {
    CompilerOptions options;
    if (read_arguments(&options, argc, argv) != 0) {
        fprintf(stderr, "Failed to read arguments\n");
        return 1;
    }
    printf("Compile options:\n");
    printf("\tFile name: %s\n", options.filepath);
    printf("\tStage: %i\n\n", options.stage);

    compile_driver(options);
}