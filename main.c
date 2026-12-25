#include <stdio.h>
#include "lexer.h"

int main()
{
    FILE *fp;
    Token token;

    fp = fopen("test.c", "r");

    if (fp == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return 1;
    }

    printf("========== LEXICAL ANALYZER ==========\n");

    token = getToken(fp);

    while (token.type != END)
    {
        printToken(token);
        token = getToken(fp);
    }

    fclose(fp);

    return 0;
}