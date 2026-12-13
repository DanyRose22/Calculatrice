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

/*
 * lexer_tokenize : decoupe un texte en jetons (nombres base 24, + - * / et parentheses).
 *
 * Les espaces sont ignores. Un '-' est toujours un jeton TOK_MINUS : le signe d'un nombre
 * negatif est traite plus tard par le parseur. La grammaire n'est pas verifiee ici.
 *
 * input  : le texte a decouper, termine par '\0'. Ne doit pas etre NULL.
 * tokens : recoit l'adresse d'un tableau de jetons alloue par la fonction, a liberer avec
 *          lexer_free. Vaut NULL si la fonction retourne autre chose que 0.
 * count  : recoit le nombre de jetons du tableau, TOK_END compris. Vaut 0 en cas d'erreur.
 *
 * Retourne :
 *   0                  tout s'est bien passe ; le dernier jeton est toujours TOK_END
 *   une position >= 1  position du caractere interdit, ou du premier caractere d'un nombre
 *                      trop grand pour un long long
 *   LEXER_ERR_MEMORY   la memoire est insuffisante
 */
size_t lexer_tokenize(const char* input, token** tokens, size_t* count);

/*
 * lexer_free : libere le tableau de jetons rempli par lexer_tokenize.
 *
 * tokens : le tableau a liberer. NULL est accepte (rien ne se passe).
 */
void lexer_free(token* tokens);

#endif
