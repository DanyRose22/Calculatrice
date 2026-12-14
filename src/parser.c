#include "parser.h"

#include <limits.h>
#include <stdbool.h>

/*
 * Retient où on en est dans la lecture des jetons, un peu comme un doigt qui suit
 * les mots d'une phrase.
 */
typedef struct {
    const token* tokens;
    size_t count;
    size_t index;
} cursor;

/*
 * Ces trois fonctions s'appellent les unes les autres.
 * Il faut donc les annoncer ici, avant de les écrire.
 */
static eval_status parse_expression(cursor* c, long long* out);
static eval_status parse_term(cursor* c, long long* out);
static eval_status parse_factor(cursor* c, long long* out);

/*
 * Dit quel est le jeton sous le "doigt", sans avancer.
 * Si on est arrivé au bout du tableau, on fait comme si c'était TOK_END.
 */
static token_type peek_type(const cursor* c)
{
    if (c->index >= c->count)
    {
        return TOK_END;
    }
    return c->tokens[c->index].type;
}

/* Avance d'un jeton, sans jamais dépasser la fin du tableau. */
static void advance(cursor* c)
{
    if (c->index < c->count)
    {
        c->index++;
    }
}

/*
 * La valeur sans son signe : -5 devient 5.
 * On passe par des nombres non signés pour que ça marche aussi avec le plus petit long long.
 */
static unsigned long long magnitude(long long v)
{
    return (v < 0) ? 0ULL - (unsigned long long)v : (unsigned long long)v;
}

/*
 * Les fonctions suivantes (add_ll, sub_ll, mul_ll, div_ll, neg_ll) font chacune un calcul,
 * mais elles vérifient d'abord que le résultat va tenir dans un long long.
 * On vérifie AVANT de calculer : en C, un calcul qui dépasse sur un entier signé donne
 * un résultat imprévisible, donc on ne peut pas le tester après coup.
 */

 /* a + b, sauf si le résultat dépasse les limites d'un long long. */
static eval_status add_ll(long long a, long long b, long long* res)
{
    if ((b > 0 && a > LLONG_MAX - b) || (b < 0 && a < LLONG_MIN - b))
    {
        return EVAL_ERR_OVERFLOW;
    }
    *res = a + b;
    return EVAL_OK;
}

/* a - b, sauf si le résultat dépasse les limites d'un long long. */
static eval_status sub_ll(long long a, long long b, long long* res)
{
    if ((b < 0 && a > LLONG_MAX + b) || (b > 0 && a < LLONG_MIN + b))
    {
        return EVAL_ERR_OVERFLOW;
    }
    *res = a - b;
    return EVAL_OK;
}

/*
 * a * b, sauf si le résultat dépasse les limites d'un long long.
 * Pour le savoir sans faire la multiplication, on compare |a| à limite / |b|.
 */
static eval_status mul_ll(long long a, long long b, long long* res)
{
    unsigned long long limit;

    if (a != 0 && b != 0)
    {
        /* Un résultat négatif a droit à une unité de plus (LLONG_MIN) qu'un positif. */
        limit = (unsigned long long)LLONG_MAX + (((a > 0) == (b > 0)) ? 0ULL : 1ULL);
        if (magnitude(a) > limit / magnitude(b))
        {
            return EVAL_ERR_OVERFLOW;
        }
    }
    *res = a * b;
    return EVAL_OK;
}

/*
 * a / b (division entière). Deux cas sont refusés :
 * diviser par 0, et LLONG_MIN / -1 (le résultat serait trop grand).
 */
static eval_status div_ll(long long a, long long b, long long* res)
{
    if (b == 0)
    {
        return EVAL_ERR_DIV_ZERO;
    }
    if (a == LLONG_MIN && b == -1)
    {
        return EVAL_ERR_OVERFLOW;
    }
    *res = a / b;
    return EVAL_OK;
}

/* -a. Seul LLONG_MIN pose problème : son opposé est trop grand pour un long long. */
static eval_status neg_ll(long long a, long long* res)
{
    if (a == LLONG_MIN)
    {
        return EVAL_ERR_OVERFLOW;
    }
    *res = -a;
    return EVAL_OK;
}

/* Fait le calcul "a op b" avec l'opérateur donné : +, -, * ou /. */
static eval_status apply_binary(token_type op, long long a, long long b, long long* res)
{
    switch (op)
    {
    case TOK_PLUS:  return add_ll(a, b, res);
    case TOK_MINUS: return sub_ll(a, b, res);
    case TOK_STAR:  return mul_ll(a, b, res);
    case TOK_SLASH: return div_ll(a, b, res);
    default:        return EVAL_ERR_SYNTAX;
    }
}

/*
 * Un signe devant une valeur : "-5", "--5" ou "-(2 + 3)".
 * On saute le signe, on calcule ce qui suit, puis on change le signe si c'était un moins.
 */
static eval_status parse_unary(cursor* c, long long* out)
{
    token_type sign = peek_type(c);
    long long value;
    eval_status status;

    advance(c);
    status = parse_factor(c, &value);
    if (status != EVAL_OK)
    {
        return status;
    }
    if (sign == TOK_MINUS)
    {
        return neg_ll(value, out);
    }
    *out = value;
    return EVAL_OK;
}

/*
 * Une expression entre parenthèses, par exemple "(2 + 3)".
 * On saute le "(", on calcule l'intérieur, puis on vérifie qu'il y a bien un ")".
 */
static eval_status parse_parenthesized(cursor* c, long long* out)
{
    eval_status status;

    advance(c);
    status = parse_expression(c, out);
    if (status != EVAL_OK)
    {
        return status;
    }
    if (peek_type(c) != TOK_RPAREN)
    {
        return EVAL_ERR_SYNTAX;
    }
    advance(c);
    return EVAL_OK;
}

/*
 * Un facteur, c'est la plus petite pièce d'un calcul. C'est soit :
 *   - un nombre
 *   - un signe suivi d'un facteur
 *   - une expression entre parenthèses
 * Règle de la grammaire : facteur ::= ("+" | "-") facteur | nombre | "(" expression ")"
 */
static eval_status parse_factor(cursor* c, long long* out)
{
    token_type type = peek_type(c);

    if (type == TOK_NUMBER)
    {
        *out = c->tokens[c->index].value;
        advance(c);
        return EVAL_OK;
    }
    if (type == TOK_PLUS || type == TOK_MINUS)
    {
        return parse_unary(c, out);
    }
    if (type == TOK_LPAREN)
    {
        return parse_parenthesized(c, out);
    }
    return EVAL_ERR_SYNTAX;
}

/*
 * Un terme, c'est une suite de facteurs reliés par * ou /, comme "2 * 3 / 4".
 * La boucle fait les opérations une par une, dans l'ordre, de gauche à droite.
 * Règle de la grammaire : terme ::= facteur { ("*" | "/") facteur }
 */
static eval_status parse_term(cursor* c, long long* out)
{
    eval_status status = parse_factor(c, out);
    token_type op;
    long long right;

    while (status == EVAL_OK && (peek_type(c) == TOK_STAR || peek_type(c) == TOK_SLASH))
    {
        op = peek_type(c);
        advance(c);
        status = parse_factor(c, &right);
        if (status == EVAL_OK)
        {
            status = apply_binary(op, *out, right, out);
        }
    }
    return status;
}

/*
 * Une expression, c'est une suite de termes reliés par + ou -, comme "2 + 3 * 4 - 1".
 * Les * et / sont calculés avant les + et - parce qu'ils sont gérés plus bas, dans
 * parse_term, qui est appelé en premier.
 * Règle de la grammaire : expression ::= terme { ("+" | "-") terme }
 */
static eval_status parse_expression(cursor* c, long long* out)
{
    eval_status status = parse_term(c, out);
    token_type op;
    long long right;

    while (status == EVAL_OK && (peek_type(c) == TOK_PLUS || peek_type(c) == TOK_MINUS))
    {
        op = peek_type(c);
        advance(c);
        status = parse_term(c, &right);
        if (status == EVAL_OK)
        {
            status = apply_binary(op, *out, right, out);
        }
    }
    return status;
}

/*
 * Vérifie que les parenthèses sont bien fermées : on compte +1 à chaque "(" et -1 à chaque ")".
 * Le compteur ne doit jamais passer sous 0, et il doit valoir 0 à la fin.
 */
static bool parentheses_balanced(const token* tokens, size_t count)
{
    size_t depth = 0;
    size_t i;

    for (i = 0; i < count; i++)
    {
        if (tokens[i].type == TOK_LPAREN)
        {
            depth++;
        }
        else if (tokens[i].type == TOK_RPAREN)
        {
            if (depth == 0)
            {
                return false;    /* une ")" sans "(" avant elle */
            }
            depth--;
        }
    }
    return depth == 0;
}

eval_status parser_evaluate(const token* tokens, size_t count, long long* result)
{
    cursor c;
    long long value = 0;
    eval_status status;

    /* On vérifie les parenthèses d'abord, avant même de commencer à calculer. */
    if (!parentheses_balanced(tokens, count))
    {
        return EVAL_ERR_PAREN;
    }
    c.tokens = tokens;
    c.count = count;
    c.index = 0;
    status = parse_expression(&c, &value);
    if (status != EVAL_OK)
    {
        return status;
    }
    /* Après le calcul, il ne doit plus rester que TOK_END. Sinon ("2 3"), la syntaxe est fausse. */
    if (peek_type(&c) != TOK_END)
    {
        return EVAL_ERR_SYNTAX;
    }
    *result = value;    /* on n'écrit le résultat que si tout a réussi */
    return EVAL_OK;
}
