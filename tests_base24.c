
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <assert.h>
#include "base24.h"

// b24_to_ll : valeurs valides (chiffres, majuscules et minuscules)
static void test_valeurs_valides(void)
{
	long long v;

	assert(b24_to_ll("0", &v) == B24_OK && v == 0);
	assert(b24_to_ll("A", &v) == B24_OK && v == 10);
	assert(b24_to_ll("N", &v) == B24_OK && v == 23);
	assert(b24_to_ll("10", &v) == B24_OK && v == 24);
	assert(b24_to_ll("100", &v) == B24_OK && v == 576);
	assert(b24_to_ll("NN", &v) == B24_OK && v == 575);
	assert(b24_to_ll("a", &v) == B24_OK && v == 10);
	assert(b24_to_ll("1a", &v) == B24_OK && v == 34);
	assert(b24_to_ll("abc", &v) == B24_OK && v == 6036);
}

// b24_to_ll : signes + et -
static void test_signes(void)
{
	long long v;

	assert(b24_to_ll("-1A", &v) == B24_OK && v == -34);
	assert(b24_to_ll("+1A", &v) == B24_OK && v == 34);
	assert(b24_to_ll("-0", &v) == B24_OK && v == 0);
	assert(b24_to_ll("--1", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("+-1", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1-", &v) == B24_ERR_INVALID_CHAR);
}

// b24_to_ll : rien a convertir ("", "-", "+")
static void test_rien_a_convertir(void)
{
	long long v;

	assert(b24_to_ll("", &v) == B24_ERR_EMPTY);
	assert(b24_to_ll("-", &v) == B24_ERR_EMPTY);
	assert(b24_to_ll("+", &v) == B24_ERR_EMPTY);
}

// b24_to_ll : espaces refuses
static void test_espaces_refuses(void)
{
	long long v;

	assert(b24_to_ll(" 1A", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1A ", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1 A", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll(" ", &v) == B24_ERR_INVALID_CHAR);
}

// b24_to_ll : caracteres interdits
static void test_caracteres_interdits(void)
{
	long long v;

	assert(b24_to_ll("z", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("o", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1Z", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1A#", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("12.5", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("12O", &v) == B24_ERR_INVALID_CHAR);
}

// ll_to_b24 : decimal vers base 24
static void test_decimal_vers_base24(void)
{
	char r[32];

	assert(ll_to_b24(0, r, sizeof r) == B24_OK && strcmp(r, "0") == 0);
	assert(ll_to_b24(10, r, sizeof r) == B24_OK && strcmp(r, "A") == 0);
	assert(ll_to_b24(23, r, sizeof r) == B24_OK && strcmp(r, "N") == 0);
	assert(ll_to_b24(24, r, sizeof r) == B24_OK && strcmp(r, "10") == 0);
	assert(ll_to_b24(34, r, sizeof r) == B24_OK && strcmp(r, "1A") == 0);
	assert(ll_to_b24(576, r, sizeof r) == B24_OK && strcmp(r, "100") == 0);
	assert(ll_to_b24(-34, r, sizeof r) == B24_OK && strcmp(r, "-1A") == 0);
}

// ll_to_b24 : buffer trop petit
static void test_buffer_trop_petit(void)
{
	char petit[2];

	assert(ll_to_b24(24, petit, sizeof petit) == B24_ERR_OVERFLOW);
}

// limites de long long (LLONG_MAX, LLONG_MIN)
static void test_limites_long_long(void)
{
	long long v;
	char r[32];

	assert(ll_to_b24(LLONG_MAX, r, sizeof r) == B24_OK);
	assert(strcmp(r, "ACD772JNC9L0L7") == 0);
	assert(b24_to_ll(r, &v) == B24_OK && v == LLONG_MAX);
	assert(ll_to_b24(LLONG_MIN, r, sizeof r) == B24_OK && r[0] == '-');
	assert(b24_to_ll(r, &v) == B24_OK && v == LLONG_MIN);
}

// b24_to_ll : depassements (overflow), les 4 dernieres lignes sont optionnelles
static void test_depassements(void)
{
	long long v;

	assert(b24_to_ll("NNNNNNNNNNNNNNNNNNNN", &v) == B24_ERR_OVERFLOW);
	assert(b24_to_ll("-NNNNNNNNNNNNNNNNNNNN", &v) == B24_ERR_OVERFLOW);
	assert(b24_to_ll("ACD772JNC9L0L8", &v) == B24_ERR_OVERFLOW);
	assert(b24_to_ll("-ACD772JNC9L0L8", &v) == B24_OK && v == LLONG_MIN);
	assert(b24_to_ll("-ACD772JNC9L0L9", &v) == B24_ERR_OVERFLOW);
	assert(b24_to_ll("ACD772JNC9L0L7", &v) == B24_OK && v == LLONG_MAX);
}

// aller-retour sur une plage : base 24 -> valeur -> base 24
static void test_aller_retour(void)
{
	long long v;
	char r[32];

	for (long long n = -1000; n <= 1000; n++)
	{
		assert(ll_to_b24(n, r, sizeof r) == B24_OK);
		assert(b24_to_ll(r, &v) == B24_OK && v == n);
	}

}


int main(void)
{
	test_valeurs_valides();
	test_signes();
	test_rien_a_convertir();
	test_espaces_refuses();
	test_caracteres_interdits();
	test_decimal_vers_base24();
	test_buffer_trop_petit();
	test_limites_long_long();
	test_depassements();
	test_aller_retour();
	printf("test_valeurs_valides : OK\n");
	printf("test_signes : OK\n");
	printf("test_rien_a_convertir : OK\n");
	printf("test_espaces_refuses : OK\n");
	printf("test_caracteres_interdits : OK\n");
	printf("test_decimal_vers_base24 : OK\n");
	printf("test_buffer_trop_petit : OK\n");
	printf("test_limites_long_long : OK\n");
	printf("test_depassements : OK\n");
	printf("test_aller_retour : OK\n");
	printf("Tous les tests sont OK\n");
	return 0;
}
