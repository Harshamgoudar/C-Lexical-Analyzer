#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexer.h"

static int line = 1;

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

Token getToken(FILE *fp)
{
    Token token = {END, "", 0};
    int ch, next, i = 0;

    // Skip whitespace and count lines
    while((ch = fgetc(fp)) != EOF)
    {
        if(ch == '\n')
            line++;

        if(!isspace((unsigned char)ch))
            break;
    }

    token.line = line;

    if(ch == EOF)
        return token;

    // Keyword or identifier
    if(isalpha((unsigned char)ch) || ch == '_')
    {
        do
        {
            if(i < MAX - 1)
                token.lexeme[i++] = ch;
            else
                token.type = ERROR;

            ch = fgetc(fp);

        } while(ch != EOF &&
                (isalnum((unsigned char)ch) || ch == '_'));

        if(ch != EOF)
            ungetc(ch, fp);

        token.lexeme[i] = '\0';

        if(token.type != ERROR)
        {
            if(isKeyword(token.lexeme))
                token.type = KEYWORD;
            else
                token.type = IDENTIFIER;
        }
    }

    // Integer or floating-point constant
    else if(isdigit((unsigned char)ch))
    {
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

        if(ch != EOF)
            ungetc(ch, fp);

        token.lexeme[i] = '\0';

        if(token.type == ERROR || dot > 1)
            token.type = ERROR;
        else if(dot == 1)
            token.type = FLOAT_CONSTANT;
        else
            token.type = INTEGER_CONSTANT;
    }

    // String or character constant
    else if(ch == '"' || ch == '\'')
    {
        int quote = ch;
        int closed = 0;

        token.type = (quote == '"')
                     ? STRING_CONSTANT
                     : CHARACTER_CONSTANT;

        token.lexeme[i++] = ch;

        while((ch = fgetc(fp)) != EOF)
        {
            if(ch == '\n')
            {
                line++;
                break;
            }

            if(i < MAX - 1)
                token.lexeme[i++] = ch;
            else
                token.type = ERROR;

            if(ch == quote)
            {
                closed = 1;
                break;
            }

            // Handle escape sequences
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
        }

        token.lexeme[i] = '\0';

        if(!closed)
            token.type = ERROR;
    }

    // Preprocessor directive
    else if(ch == '#')
    {
        token.type = PREPROCESSOR;
        token.lexeme[i++] = ch;

        while((ch = fgetc(fp)) != EOF && ch != '\n')
        {
            if(i < MAX - 1)
                token.lexeme[i++] = ch;
            else
                token.type = ERROR;
        }

        if(ch == '\n')
            line++;

        token.lexeme[i] = '\0';
    }

    // Comments or division operator
    else if(ch == '/')
    {
        next = fgetc(fp);

        if(next == '/')
        {
            token.type = COMMENT;

            while((ch = fgetc(fp)) != EOF && ch != '\n')
            {
                if(i < MAX - 1)
                    token.lexeme[i++] = ch;
            }

            if(ch == '\n')
                line++;

            token.lexeme[i] = '\0';
        }

        else if(next == '*')
        {
            int prev = 0;
            int closed = 0;

            token.type = COMMENT;

            while((ch = fgetc(fp)) != EOF)
            {
                if(ch == '\n')
                    line++;

                if(prev == '*' && ch == '/')
                {
                    closed = 1;
                    break;
                }

                prev = ch;
            }

            if(!closed)
                token.type = ERROR;

            strcpy(token.lexeme, "Block comment");
        }

        else
        {
            token.type = OPERATOR;
            token.lexeme[0] = '/';

            if(next == '=')
                token.lexeme[1] = '=';
            else if(next != EOF)
                ungetc(next, fp);
        }
    }

    // Operators
    else if(strchr("+-*=<>!%&|^~", ch))
    {
        token.type = OPERATOR;
        token.lexeme[0] = ch;

        next = fgetc(fp);

        if((next == '=' && strchr("+-*=<>!%&|^", ch)) ||
           (next == ch && strchr("+-<>&|", ch)))
        {
            token.lexeme[1] = next;

            if((ch == '<' || ch == '>') && next == ch)
            {
                int third = fgetc(fp);

                if(third == '=')
                    token.lexeme[2] = third;
                else if(third != EOF)
                    ungetc(third, fp);
            }
        }
        else if(next != EOF)
        {
            ungetc(next, fp);
        }
    }

    // Delimiters
    else if(strchr("(){}[];,.:?", ch))
    {
        token.type = DELIMITER;
        token.lexeme[0] = ch;
    }

    // Unknown token
    else
    {
        token.type = UNKNOWN;
        token.lexeme[0] = ch;
    }

    return token;
}

void printToken(Token token)
{
    const char *names[] = {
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

    if (token.type == UNKNOWN)
    {
        printf("ERROR: Line %d: Invalid character: %s\n",
               token.line, token.lexeme);
    }

    else if (token.type == ERROR)
    {
        if (token.lexeme[0] == '"')
        {
            printf("ERROR: Line %d: Unterminated string constant\n",
                   token.line);
        }

        else if (token.lexeme[0] == '\'')
        {
            printf("ERROR: Line %d: Unterminated character constant\n",
                   token.line);
        }

        else if (strcmp(token.lexeme, "Block comment") == 0)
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

    else if (token.type != END)
    {
        printf("INFO: Line %d: %s: %s\n",
               token.line, names[token.type], token.lexeme);
    }
}