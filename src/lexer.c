#include "lexer.h"
#include "base24.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define NUMBER_BUF_SIZE 64

/* Vrai si c est un chiffre base 24 : 0-9, A-N ou a-n. */
static bool is_b24_digit(char c)
{
    if (c >= '0' && c <= '9')
    {
        return true;
    }
    c = (char)toupper((unsigned char)c);
    return c >= 'A' && c <= 'N';
}

/* Si c est un operateur ou une parenthese, ecrit son type dans *type et retourne vrai. */
static bool operator_type(char c, token_type* type)
{
    switch (c)
    {
    case '+': *type = TOK_PLUS;   return true;
    case '-': *type = TOK_MINUS;  return true;
    case '*': *type = TOK_STAR;   return true;
    case '/': *type = TOK_SLASH;  return true;
    case '(': *type = TOK_LPAREN; return true;
    case ')': *type = TOK_RPAREN; return true;
    default:  return false;
    }
}

/*
 * Lit le nombre qui commence a input[*i] et avance *i juste apres son dernier chiffre.
 * Retourne vrai si le nombre est valide et tient dans un long long.
 */
static bool read_number(const char* input, size_t* i, token* t)
{
    char buffer[NUMBER_BUF_SIZE];
    size_t start = *i;
    size_t length;

    while (is_b24_digit(input[*i]))
    {
        (*i)++;
    }
    length = *i - start;
    if (length >= sizeof buffer)
    {
        return false;
    }
    memcpy(buffer, input + start, length);
    buffer[length] = '\0';
    t->type = TOK_NUMBER;
    return b24_to_ll(buffer, &t->value) == B24_OK;
}

/*
 * Lit un jeton a input[*i] (qui n'est pas un espace) et avance *i.
 * Retourne 0 si tout va bien, sinon la position de l'erreur (a partir de 1).
 */
static size_t read_token(const char* input, size_t* i, token* t)
{
    token_type type;

    t->value = 0;
    t->pos = *i + 1;
    if (is_b24_digit(input[*i]))
    {
        return read_number(input, i, t) ? 0 : t->pos;
    }
    if (!operator_type(input[*i], &type))
    {
        return *i + 1;
    }
    t->type = type;
    (*i)++;
    return 0;
}

size_t lexer_tokenize(const char* input, token** tokens, size_t* count)
{
    size_t length = strlen(input);
    token* list = malloc((length + 1) * sizeof * list);
    size_t n = 0;
    size_t i = 0;
    size_t error;

    *tokens = NULL;
    *count = 0;
    if (list == NULL)
    {
        return LEXER_ERR_MEMORY;
    }
    while (input[i] != '\0')
    {
        if (isspace((unsigned char)input[i]))
        {
            i++;
            continue;
        }
        error = read_token(input, &i, &list[n]);
        if (error != 0)
        {
            free(list);
            return error;
        }
        n++;
    }
    list[n].type = TOK_END;
    list[n].value = 0;
    list[n].pos = length + 1;
    *tokens = list;
    *count = n + 1;
    return 0;
}

void lexer_free(token* tokens)
{
    free(tokens);
}
