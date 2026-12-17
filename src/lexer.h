#pragma once
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

typedef enum {
    IDENTIFIER,
    CONSTANT,
    KEYWORD,
    SYMBOL
} TokenType;

typedef enum {
    VOID,
    INT,
    RETURN
} TokenKeyword;

typedef union {
    int constantValue;
    char* identifierValue;
    TokenKeyword keywordValue;
    char symbolValue;
} TokenValue;

typedef struct {
    TokenType type;
    TokenValue value;
} Token;

typedef struct {
    Token* items;
    size_t count;
    size_t capacity;
} TokenList;

static inline void token_list_free(TokenList* tokenList) {
    if (!tokenList || !tokenList->items) return;

    for (size_t i = 0; i < tokenList->count; i++) {
        Token token = tokenList->items[i];
        if (token.type == IDENTIFIER) {
            free(token.value.identifierValue);
        }
    }
    free(tokenList->items);
}

static inline int token_pretty_print(const Token* const token, char* buf, size_t buf_size) {
    if (!token | !buf | (buf_size == 0)) return -1;

    switch (token->type) {
        case KEYWORD:
            switch (token->value.keywordValue) {
                case VOID: snprintf(buf, buf_size, "Token\n\tType: KEYWORD\n\tValue: VOID\n");
                case INT: snprintf(buf, buf_size, "Token\n\tType: KEYWORD\n\tValue: INT\n");
                case RETURN: snprintf(buf, buf_size, "Token\n\tType: KEYWORD\n\tValue: RETURN\n");
            }
        case CONSTANT:
            snprintf(buf, buf_size, "Token\n\tType: CONSTANT\n\tValue: %i\n", token->value.constantValue);
        case IDENTIFIER:
            snprintf(buf, buf_size, "Token\n\tType: IDENTIFIER\n\tValue: %s\n", token->value.identifierValue);
        case SYMBOL:
            snprintf(buf, buf_size, "Token\n\tType: SYMBOL\n\tValue: %c\n", token->value.symbolValue);
        default:
            return -1;
    }

    return 0;
}

int lex_file(const char* filepath, TokenList* tokenList);
int lex_text(const char* text, TokenList* tokenList);