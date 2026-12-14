#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "lexer.h"
#include "parser.h"

// Decoupe puis calcule un texte. Une erreur du lexeur est rendue comme EVAL_ERR_SYNTAX.
static eval_status eval(const char* text, long long* out)
{
	token* t = NULL;
	size_t n = 0;
	eval_status status;

	if (lexer_tokenize(text, &t, &n) != 0)
	{
		return EVAL_ERR_SYNTAX;
	}
	status = parser_evaluate(t, n, out);
	lexer_free(t);
	return status;
}

// parser_evaluate : un seul nombre
static void test_nombres_seuls(void)
{
	long long v = 0;

	assert(eval("0", &v) == EVAL_OK && v == 0);
	assert(eval("A", &v) == EVAL_OK && v == 10);
	assert(eval("NN", &v) == EVAL_OK && v == 575);
	assert(eval("  1a  ", &v) == EVAL_OK && v == 34);
}

// parser_evaluate : exemples du cahier des charges
static void test_exemples_du_cahier_des_charges(void)
{
	long long v = 0;

	assert(eval("1A + 3", &v) == EVAL_OK && v == 37);
	assert(eval("(N + 1) * 2", &v) == EVAL_OK && v == 48);
	assert(eval("10 / 3", &v) == EVAL_OK && v == 8);
	assert(eval("-5 * 6", &v) == EVAL_OK && v == -30);
	assert(eval("-A + 3", &v) == EVAL_OK && v == -7);
}

// parser_evaluate : * et / avant + et -, les parentheses avant tout
static void test_priorites(void)
{
	long long v = 0;

	assert(eval("2 + 3 * 4", &v) == EVAL_OK && v == 14);
	assert(eval("2 * 3 + 4", &v) == EVAL_OK && v == 10);
	assert(eval("(2 + 3) * 4", &v) == EVAL_OK && v == 20);
	assert(eval("2 * (3 + 4)", &v) == EVAL_OK && v == 14);
	assert(eval("((2))", &v) == EVAL_OK && v == 2);
}

// parser_evaluate : a priorite egale, de gauche a droite
static void test_gauche_a_droite(void)
{
	long long v = 0;

	assert(eval("8 - 3 - 2", &v) == EVAL_OK && v == 3);
	assert(eval("5 - 3 - 1", &v) == EVAL_OK && v == 1);
	assert(eval("100 / 10 / 2", &v) == EVAL_OK && v == 12);
	assert(eval("20 / 4 * 2", &v) == EVAL_OK && v == 24);
}

// parser_evaluate : division entiere tronquee vers zero
static void test_division_entiere(void)
{
	long long v = 0;

	assert(eval("7 / 2", &v) == EVAL_OK && v == 3);
	assert(eval("-7 / 2", &v) == EVAL_OK && v == -3);
	assert(eval("7 / -2", &v) == EVAL_OK && v == -3);
	assert(eval("0 / 5", &v) == EVAL_OK && v == 0);
}

// parser_evaluate : moins et plus unaires
static void test_moins_unaire(void)
{
	long long v = 0;

	assert(eval("-(2 + 3)", &v) == EVAL_OK && v == -5);
	assert(eval("2 * -3", &v) == EVAL_OK && v == -6);
	assert(eval("--5", &v) == EVAL_OK && v == 5);
	assert(eval("-+5", &v) == EVAL_OK && v == -5);
	assert(eval("+7", &v) == EVAL_OK && v == 7);
	assert(eval("5 - -3", &v) == EVAL_OK && v == 8);
}

// parser_evaluate : division par zero, et result n'est pas modifie
static void test_division_par_zero(void)
{
	long long v = 12345;

	assert(eval("7 / 0", &v) == EVAL_ERR_DIV_ZERO);
	assert(eval("1 / (3 - 3)", &v) == EVAL_ERR_DIV_ZERO);
	assert(eval("0 / 0", &v) == EVAL_ERR_DIV_ZERO);
	assert(v == 12345);
}

// parser_evaluate : parentheses mal fermees
static void test_erreur_parentheses(void)
{
	long long v = 0;

	assert(eval("(3 + 4", &v) == EVAL_ERR_PAREN);
	assert(eval("3 + 4)", &v) == EVAL_ERR_PAREN);
	assert(eval(")(", &v) == EVAL_ERR_PAREN);
	assert(eval("(", &v) == EVAL_ERR_PAREN);
	assert(eval("((1 + 2)", &v) == EVAL_ERR_PAREN);
}

// parser_evaluate : expression incomplete ou mal formee
static void test_erreur_syntaxe(void)
{
	long long v = 0;

	assert(eval("", &v) == EVAL_ERR_SYNTAX);
	assert(eval("2 +", &v) == EVAL_ERR_SYNTAX);
	assert(eval("* 3", &v) == EVAL_ERR_SYNTAX);
	assert(eval("2 3", &v) == EVAL_ERR_SYNTAX);
	assert(eval("()", &v) == EVAL_ERR_SYNTAX);
	assert(eval("2 + * 3", &v) == EVAL_ERR_SYNTAX);
	assert(eval("(1 2)", &v) == EVAL_ERR_SYNTAX);
}

// parser_evaluate : depassements de capacite
static void test_depassements(void)
{
	long long v = 0;

	assert(eval("ACD772JNC9L0L7 + 1", &v) == EVAL_ERR_OVERFLOW);
	assert(eval("ACD772JNC9L0L7 * 2", &v) == EVAL_ERR_OVERFLOW);
	assert(eval("0 - ACD772JNC9L0L7 - 2", &v) == EVAL_ERR_OVERFLOW);
	assert(eval("0 - ACD772JNC9L0L7 - 1", &v) == EVAL_OK && v == LLONG_MIN);
	assert(eval("-(0 - ACD772JNC9L0L7 - 1)", &v) == EVAL_ERR_OVERFLOW);
	assert(eval("ACD772JNC9L0L7 + 0", &v) == EVAL_OK && v == LLONG_MAX);
}

int main(void)
{
	test_nombres_seuls();
	printf("test_nombres_seuls : OK\n");
	test_exemples_du_cahier_des_charges();
	printf("test_exemples_du_cahier_des_charges : OK\n");
	test_priorites();
	printf("test_priorites : OK\n");
	test_gauche_a_droite();
	printf("test_gauche_a_droite : OK\n");
	test_division_entiere();
	printf("test_division_entiere : OK\n");
	test_moins_unaire();
	printf("test_moins_unaire : OK\n");
	test_division_par_zero();
	printf("test_division_par_zero : OK\n");
	test_erreur_parentheses();
	printf("test_erreur_parentheses : OK\n");
	test_erreur_syntaxe();
	printf("test_erreur_syntaxe : OK\n");
	test_depassements();
	printf("test_depassements : OK\n");
	printf("Tous les tests sont OK\n");
	return 0;
}
