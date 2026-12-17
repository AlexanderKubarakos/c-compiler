#include "lexer.h"

#include <stdio.h>
#include <regex.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

static const char* const identifier_re = "^[a-zA-Z_]\\w*\\b";
static const char* const constant_re = "^[0-9]+\\b";
// Maybe just use strcmp
static const char* const symbol_re = "^[{}();]";

typedef struct {
    regex_t identifier_regex;
    regex_t constant_regex;
    regex_t symbol_regex;
} LexerRegex;

int create_LexerRegex(LexerRegex* lexerRegex) {
    int flags = REG_EXTENDED;

    if (regcomp(&lexerRegex->identifier_regex, identifier_re, flags) |
        regcomp(&lexerRegex->constant_regex, constant_re, flags) |
        regcomp(&lexerRegex->symbol_regex, symbol_re, flags))
            return -1;

    return 0;
}

void free_LexerRegex(LexerRegex* lexerRegex) {
    regfree(&lexerRegex->identifier_regex);
    regfree(&lexerRegex->constant_regex);
    regfree(&lexerRegex->symbol_regex);
}

int read_keyword(const char* input, int length, TokenKeyword* tokenKeyword) {
    if (strncmp(input, "int", length) == 0) {
        *tokenKeyword = INT;
        return 0;
    }
    if (strncmp(input, "void", length) == 0) {
        *tokenKeyword = VOID;
        return 0;
    }
    if (strncmp(input, "return", length) == 0) {
        *tokenKeyword = RETURN;
        return 0;
    }

    return -1;
}


int read_identifier(const char* input, const LexerRegex* lexerRegex, Token* token, int* read) {
    regmatch_t pmatch[1];
    regoff_t len;

    // Try match
    if (regexec(&lexerRegex->identifier_regex, input, 1, pmatch, 0) == REG_NOMATCH)
        return -1;

    len = pmatch[0].rm_eo;
    *read = len;

    TokenKeyword tokenKeyword;
    if (read_keyword(input, len, &tokenKeyword) == 0) {
        token->type = KEYWORD;
        token->value.keywordValue = tokenKeyword;
        return 0;
    }

    token->type = IDENTIFIER;
    token->value.identifierValue = malloc(sizeof(char) * (len+1));
    strncpy(token->value.identifierValue, input, len);
    token->value.identifierValue[len] = '\0';

    return 0;
}

int read_constant(const char* input, const LexerRegex* lexerRegex, Token* token, int* read) {
    regmatch_t pmatch[1];
    regoff_t len;

    // Try match
    if (regexec(&lexerRegex->constant_regex, input, 1, pmatch, 0) == REG_NOMATCH)
        return -1;

    len = pmatch[0].rm_eo;

    token->type = CONSTANT;
    token->value.constantValue = strtol(input, NULL, 10);
    *read = len;

    return 0;
}

int read_symbol(const char* input, const LexerRegex* lexerRegex, Token* token, int* read) {
    regmatch_t pmatch[1];
    regoff_t len;

    // Try match
    if (regexec(&lexerRegex->symbol_regex, input, 1, pmatch, 0) == REG_NOMATCH)
        return -1;

    len = pmatch[0].rm_eo;

    token->type = SYMBOL;
    token->value.symbolValue = input[0];
    *read = len;
    return 0;
}

int read_token(const char* input, const LexerRegex* lexerRegex, Token* token, int* read) {
    if (!read_constant(input, lexerRegex, token, read))
        return 0;
    if (!read_symbol(input, lexerRegex, token, read))
        return 0;
    if (!read_identifier(input, lexerRegex, token, read))
        return 0;

    return -1;
}

int lex_text(const char* text, TokenList* tokenList) {
    LexerRegex lexerRegex;
    if(create_LexerRegex(&lexerRegex) != 0) {
        fprintf(stderr, "[LEXER] Failed to create LexerRegex\n");
        return -1;
    }

    Token token;
    int read = 0;
    int text_pos = 0;
    while (text[text_pos] != '\0') {
        if (isspace(text[text_pos])) {
            text_pos++;
            continue;
        }
        if(read_token(text + text_pos, &lexerRegex, &token, &read) != 0) {
            fprintf(stderr, "[LEXER] Failed reading token\n");
            return -1;
        }
        char buf[512];
        token_pretty_print(&token, buf, 512);
        printf("%s", buf);

        text_pos += read;
    }

    printf("[LEXER] Lexed source successfully!\n");

    free_LexerRegex(&lexerRegex);

    return 0;
}

int lex_file(const char* filepath, TokenList* tokenList)
{
    // File opening
    FILE* file;
    file = fopen(filepath, "r");

    // Estimate max token buffer size needed
    if (fseek(file, 0, SEEK_END)) {
        fprintf(stderr, "[LEXER] Failed to seek input file '%s'\n", filepath);
        return -1;
    }

    char text_length = ftell(file);
    char* text = malloc(sizeof(char) * text_length);

    // Read input
    rewind(file);
    fread(text, sizeof(char), text_length, file);
    fclose(file);

    int result = lex_text(text, tokenList);
    free(text);
    return result;
}
