#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>

#define MAX 100

typedef enum
{
    KEYWORD,
    IDENTIFIER,
    INTEGER_CONSTANT,
    FLOAT_CONSTANT,
    CHARACTER_CONSTANT,
    STRING_CONSTANT,
    OPERATOR,
    DELIMITER,
    PREPROCESSOR,
    COMMENT,
    UNKNOWN,
    ERROR,
    END
} TokenType;

typedef struct
{
    TokenType type;
    char lexeme[MAX];
    int line;
} Token;

Token getToken(FILE *fp);
void printToken(Token token);

#endif