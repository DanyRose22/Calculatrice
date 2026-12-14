#ifndef B24CALC_PARSER_H
#define B24CALC_PARSER_H

#include <stddef.h>

#include "lexer.h"

typedef enum {
    EVAL_OK = 0,
    EVAL_ERR_SYNTAX,
    EVAL_ERR_PAREN,
    EVAL_ERR_DIV_ZERO,
    EVAL_ERR_OVERFLOW
} eval_status;

/*
 * parser_evaluate : calcule la valeur d'une expression deja decoupee en jetons.
 *
 * Priorites, de la plus forte a la plus faible : parentheses, moins (ou plus) unaire,
 * * et /, puis + et -. A priorite egale, le calcul se fait de gauche a droite.
 * La division est entiere, tronquee vers zero.
 *
 * tokens : les jetons produits par lexer_tokenize. Ne doit pas etre NULL si count > 0.
 * count  : nombre de jetons dans le tableau (TOK_END compris).
 * result : recoit la valeur calculee. N'est modifie que si la fonction retourne EVAL_OK.
 *
 * Retourne :
 *   EVAL_OK            le calcul a reussi
 *   EVAL_ERR_PAREN     parentheses mal fermees (verifie en premier)
 *   EVAL_ERR_SYNTAX    expression incomplete ou mal formee (par exemple "2 +" ou "2 3")
 *   EVAL_ERR_DIV_ZERO  division par zero
 *   EVAL_ERR_OVERFLOW  un resultat ne tient pas dans un long long
 */
eval_status parser_evaluate(const token* tokens, size_t count, long long* result);

#endif
