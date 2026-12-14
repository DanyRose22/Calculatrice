#ifndef B24CALC_LEXER_H
#define B24CALC_LEXER_H

#include <stddef.h>

/* Valeur retournee par lexer_tokenize quand la memoire manque (jamais une vraie position). */
#define LEXER_ERR_MEMORY ((size_t)-1)

typedef enum {
    TOK_NUMBER,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_END
} token_type;

typedef struct {
    token_type type;    /* nature du jeton */
    long long value;    /* valeur du nombre (0 pour les autres jetons) */
    size_t pos;         /* position du premier caractere dans le texte, a partir de 1 */
} token;

size_t lexer_tokenize(const char* input, token** tokens, size_t* count);

/*
 lexer_free : libere le tableau de jetons rempli par lexer_tokenize.
 
 tokens : le tableau a liberer. NULL est accepte (rien ne se passe).
 */
void lexer_free(token* tokens);

#endif
