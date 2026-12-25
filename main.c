#include <stdio.h>
#include "lexer.h"

int main()
{
    FILE *fp = fopen("test_error.c", "r");

    if (fp == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return 1;
    }

    printf("========== LEXICAL ANALYZER ==========\n");

    Token token;

    while ((token = getToken(fp)).type != END)
    {
        printToken(token);
    }

    fclose(fp);

    return 0;
}