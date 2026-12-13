#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "lexer.h"

// lexer_tokenize : une expression simple avec un nombre de deux chiffres
static void test_expression_simple(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("1A + 3", &t, &n) == 0);
	assert(n == 4);
	assert(t[0].type == TOK_NUMBER && t[0].value == 34 && t[0].pos == 1);
	assert(t[1].type == TOK_PLUS && t[1].pos == 4);
	assert(t[2].type == TOK_NUMBER && t[2].value == 3 && t[2].pos == 6);
	assert(t[3].type == TOK_END && t[3].pos == 7);
	lexer_free(t);
}

// lexer_tokenize : texte vide, il reste seulement TOK_END
static void test_chaine_vide(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("", &t, &n) == 0);
	assert(n == 1);
	assert(t[0].type == TOK_END && t[0].pos == 1);
	lexer_free(t);
}

// lexer_tokenize : espaces et tabulations ignores
static void test_espaces_ignores(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("  \t 7 \t ", &t, &n) == 0);
	assert(n == 2);
	assert(t[0].type == TOK_NUMBER && t[0].value == 7 && t[0].pos == 5);
	assert(t[1].type == TOK_END && t[1].pos == 9);
	lexer_free(t);
}

// lexer_tokenize : les quatre operateurs et les deux parentheses
static void test_operateurs(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("+-*/()", &t, &n) == 0);
	assert(n == 7);
	assert(t[0].type == TOK_PLUS && t[0].pos == 1);
	assert(t[1].type == TOK_MINUS && t[1].pos == 2);
	assert(t[2].type == TOK_STAR && t[2].pos == 3);
	assert(t[3].type == TOK_SLASH && t[3].pos == 4);
	assert(t[4].type == TOK_LPAREN && t[4].pos == 5);
	assert(t[5].type == TOK_RPAREN && t[5].pos == 6);
	assert(t[6].type == TOK_END && t[6].pos == 7);
	lexer_free(t);
}

// lexer_tokenize : parentheses et nombres colles aux operateurs
static void test_parentheses_et_nombres(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("(N+1)*2", &t, &n) == 0);
	assert(n == 8);
	assert(t[0].type == TOK_LPAREN);
	assert(t[1].type == TOK_NUMBER && t[1].value == 23 && t[1].pos == 2);
	assert(t[2].type == TOK_PLUS);
	assert(t[3].type == TOK_NUMBER && t[3].value == 1);
	assert(t[4].type == TOK_RPAREN);
	assert(t[5].type == TOK_STAR);
	assert(t[6].type == TOK_NUMBER && t[6].value == 2 && t[6].pos == 7);
	assert(t[7].type == TOK_END && t[7].pos == 8);
	lexer_free(t);
}

// lexer_tokenize : minuscules acceptees, nombre de plusieurs chiffres
static void test_minuscules(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("abc+12", &t, &n) == 0);
	assert(n == 4);
	assert(t[0].type == TOK_NUMBER && t[0].value == 6036 && t[0].pos == 1);
	assert(t[1].type == TOK_PLUS && t[1].pos == 4);
	assert(t[2].type == TOK_NUMBER && t[2].value == 26 && t[2].pos == 5);
	lexer_free(t);
}

// lexer_tokenize : un '-' est toujours un jeton a part
static void test_moins_separe(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("-5", &t, &n) == 0);
	assert(n == 3);
	assert(t[0].type == TOK_MINUS && t[1].type == TOK_NUMBER && t[1].value == 5);
	lexer_free(t);

	assert(lexer_tokenize("5-3", &t, &n) == 0);
	assert(n == 4);
	assert(t[0].type == TOK_NUMBER && t[1].type == TOK_MINUS && t[2].type == TOK_NUMBER);
	lexer_free(t);
}

// lexer_tokenize : la grammaire n'est pas verifiee, c'est le travail du parseur
static void test_grammaire_non_verifiee(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("2 3", &t, &n) == 0);
	assert(n == 3);
	lexer_free(t);

	assert(lexer_tokenize("(3 + 4", &t, &n) == 0);
	assert(n == 5);
	lexer_free(t);
}

// lexer_tokenize : caractere interdit, retourne sa position et ne laisse rien
static void test_caractere_invalide(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("2 + Z", &t, &n) == 5);
	assert(t == NULL && n == 0);
	assert(lexer_tokenize("Z", &t, &n) == 1);
	assert(lexer_tokenize("12.5", &t, &n) == 3);
	assert(lexer_tokenize("1A #", &t, &n) == 4);
	assert(lexer_tokenize("o", &t, &n) == 1);
}

// lexer_tokenize : nombre trop grand, retourne la position de son premier caractere
static void test_nombre_trop_grand(void)
{
	token* t = NULL;
	size_t n = 0;

	assert(lexer_tokenize("ACD772JNC9L0L7", &t, &n) == 0);
	assert(t[0].value == LLONG_MAX);
	lexer_free(t);
	assert(lexer_tokenize("ACD772JNC9L0L8", &t, &n) == 1);
	assert(lexer_tokenize("1 + ACD772JNC9L0L8", &t, &n) == 5);
	assert(lexer_tokenize("0000000000" "0000000000" "0000000000" "0000000000"
		"0000000000" "0000000000" "0000000000" "1", &t, &n) == 1);
}

int main(void)
{
	test_expression_simple();
	printf("test_expression_simple : OK\n");
	test_chaine_vide();
	printf("test_chaine_vide : OK\n");
	test_espaces_ignores();
	printf("test_espaces_ignores : OK\n");
	test_operateurs();
	printf("test_operateurs : OK\n");
	test_parentheses_et_nombres();
	printf("test_parentheses_et_nombres : OK\n");
	test_minuscules();
	printf("test_minuscules : OK\n");
	test_moins_separe();
	printf("test_moins_separe : OK\n");
	test_grammaire_non_verifiee();
	printf("test_grammaire_non_verifiee : OK\n");
	test_caractere_invalide();
	printf("test_caractere_invalide : OK\n");
	test_nombre_trop_grand();
	printf("test_nombre_trop_grand : OK\n");
	printf("Tous les tests sont OK\n");
	return 0;
}
