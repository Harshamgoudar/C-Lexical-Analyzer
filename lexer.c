#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

static int line = 1;

// List of C keywords
const char *keywords[] =
{
    "int", "float", "char", "double", "void",
    "if", "else", "for", "while", "do",
    "return", "break", "continue", "switch",
    "case", "default", "struct", "union",
    "enum", "typedef", "const", "static",
    "extern", "sizeof", "unsigned", "signed",
    "long", "short", "volatile", "goto",
    "auto", "register", "inline", "restrict"
};


// Check whether the word is a keyword
int isKeyword(char *str)
{
    int size = sizeof(keywords) / sizeof(keywords[0]);

    for(int i = 0; i < size; i++)
    {
        if(strcmp(str, keywords[i]) == 0)
            return 1;
    }

    return 0;
}


// Handle keywords and identifiers
Token getIdentifier(FILE *fp, int ch)
{
    Token token = {IDENTIFIER, "", line};
    int i = 0;

    while(ch != EOF &&
          (isalnum((unsigned char)ch) || ch == '_'))
    {
        if(i < MAX - 1)
            token.lexeme[i++] = ch;
        else
            token.type = ERROR;

        ch = fgetc(fp);
    }

    token.lexeme[i] = '\0';

    if(ch != EOF)
        ungetc(ch, fp);

    if(token.type != ERROR && isKeyword(token.lexeme))
        token.type = KEYWORD;

    return token;
}


// Handle integer and float constants
Token getNumber(FILE *fp, int ch)
{
    Token token = {INTEGER_CONSTANT, "", line};

    int i = 0;
    int dot = 0;

    while(ch != EOF &&
          (isdigit((unsigned char)ch) || ch == '.'))
    {
        if(ch == '.')
            dot++;

        if(i < MAX - 1)
            token.lexeme[i++] = ch;
        else
            token.type = ERROR;

        ch = fgetc(fp);
    }

    token.lexeme[i] = '\0';

    if(ch != EOF)
        ungetc(ch, fp);

    if(dot > 1)
        token.type = ERROR;

    else if(dot == 1 && token.type != ERROR)
        token.type = FLOAT_CONSTANT;

    return token;
}


// Handle string and character constants
Token getLiteral(FILE *fp, int quote)
{
    Token token = {STRING_CONSTANT, "", line};

    int ch;
    int i = 0;
    int closed = 0;

    if(quote == '\'')
        token.type = CHARACTER_CONSTANT;

    token.lexeme[i++] = quote;

    ch = fgetc(fp);

    while(ch != EOF && ch != '\n')
    {
        if(i < MAX - 1)
            token.lexeme[i++] = ch;
        else
            token.type = ERROR;

        if(ch == quote)
        {
            closed = 1;
            break;
        }

        // Handle escape characters
        if(ch == '\\')
        {
            ch = fgetc(fp);

            if(ch == EOF)
                break;

            if(ch == '\n')
                line++;

            if(i < MAX - 1)
                token.lexeme[i++] = ch;
            else
                token.type = ERROR;
        }

        ch = fgetc(fp);
    }

    token.lexeme[i] = '\0';

    if(ch == '\n')
        line++;

    if(!closed)
        token.type = ERROR;

    return token;
}


// Handle preprocessor directives
Token getPreprocessor(FILE *fp)
{
    Token token = {PREPROCESSOR, "", line};

    int ch;
    int i = 0;

    token.lexeme[i++] = '#';

    ch = fgetc(fp);

    while(ch != EOF && ch != '\n')
    {
        if(i < MAX - 1)
            token.lexeme[i++] = ch;
        else
            token.type = ERROR;

        ch = fgetc(fp);
    }

    token.lexeme[i] = '\0';

    if(ch == '\n')
        line++;

    return token;
}


// Handle comments and division operators
Token getComment(FILE *fp)
{
    Token token = {OPERATOR, "", line};

    int ch = fgetc(fp);
    int i = 0;

    // Single-line comment
    if(ch == '/')
    {
        token.type = COMMENT;

        ch = fgetc(fp);

        while(ch != EOF && ch != '\n')
        {
            if(i < MAX - 1)
                token.lexeme[i++] = ch;

            ch = fgetc(fp);
        }

        token.lexeme[i] = '\0';

        if(ch == '\n')
            line++;
    }

    // Multi-line comment
    else if(ch == '*')
    {
        token.type = COMMENT;

        int prev = 0;
        int closed = 0;

        ch = fgetc(fp);

        while(ch != EOF)
        {
            if(ch == '\n')
                line++;

            if(prev == '*' && ch == '/')
            {
                closed = 1;
                break;
            }

            prev = ch;
            ch = fgetc(fp);
        }

        strcpy(token.lexeme, "Block comment");

        if(!closed)
            token.type = ERROR;
    }

    // Division operator
    else
    {
        token.lexeme[0] = '/';

        if(ch == '=')
            token.lexeme[1] = '=';
        else if(ch != EOF)
            ungetc(ch, fp);
    }

    return token;
}


// Handle operators
Token getOperator(FILE *fp, int ch)
{
    Token token = {OPERATOR, "", line};

    int next;

    token.lexeme[0] = ch;

    next = fgetc(fp);

    if((next == '=' && strchr("+-*=<>!%&|^", ch)) ||
       (next == ch && strchr("+-<>&|", ch)))
    {
        token.lexeme[1] = next;

        // Handle <<= and >>=
        if((ch == '<' || ch == '>') && next == ch)
        {
            int third = fgetc(fp);

            if(third == '=')
                token.lexeme[2] = '=';
            else if(third != EOF)
                ungetc(third, fp);
        }
    }

    else if(next != EOF)
    {
        ungetc(next, fp);
    }

    return token;
}


// Main token identification function
Token getToken(FILE *fp)
{
    Token token = {END, "", 0};

    int ch;

    // Skip whitespace
    ch = fgetc(fp);

    while(ch != EOF && isspace((unsigned char)ch))
    {
        if(ch == '\n')
            line++;

        ch = fgetc(fp);
    }

    token.line = line;

    if(ch == EOF)
        return token;

    // Keyword or identifier
    if(isalpha((unsigned char)ch) || ch == '_')
        return getIdentifier(fp, ch);

    // Integer or float
    else if(isdigit((unsigned char)ch))
        return getNumber(fp, ch);

    // String or character
    else if(ch == '"' || ch == '\'')
        return getLiteral(fp, ch);

    // Preprocessor
    else if(ch == '#')
        return getPreprocessor(fp);

    // Comment or division
    else if(ch == '/')
        return getComment(fp);

    // Operator
    else if(strchr("+-*=<>!%&|^~", ch))
        return getOperator(fp, ch);

    // Delimiter
    else if(strchr("(){}[];,.:?", ch))
    {
        token.type = DELIMITER;
        token.lexeme[0] = ch;
    }

    // Unknown character
    else
    {
        token.type = UNKNOWN;
        token.lexeme[0] = ch;
    }

    return token;
}


// Display tokens
void printToken(Token token)
{
    const char *names[] =
    {
        "Keyword",
        "Identifier",
        "Integer constant",
        "Float constant",
        "Character constant",
        "String constant",
        "Operator",
        "Delimiter",
        "Preprocessor",
        "Comment",
        "Unknown",
        "Error",
        "End"
    };

    if(token.type == UNKNOWN)
    {
        printf("ERROR: Line %d: Invalid character: %s\n",
               token.line, token.lexeme);
    }

    else if(token.type == ERROR)
    {
        if(token.lexeme[0] == '"')
        {
            printf("ERROR: Line %d: Unterminated string constant\n",
                   token.line);
        }

        else if(token.lexeme[0] == '\'')
        {
            printf("ERROR: Line %d: Unterminated character constant\n",
                   token.line);
        }

        else if(strcmp(token.lexeme, "Block comment") == 0)
        {
            printf("ERROR: Line %d: Unterminated block comment\n",
                   token.line);
        }

        else
        {
            printf("ERROR: Line %d: Invalid token: %s\n",
                   token.line, token.lexeme);
        }
    }

    else if(token.type != END)
    {
        printf("INFO: Line %d: %s: %s\n",
               token.line, names[token.type], token.lexeme);
    }
}