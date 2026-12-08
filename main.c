#include <assert.h>
#include <string.h>
#include <limits.h>
#include "base24.h"
#include <stdio.h>


int main(void){

	long long v;
	char r[32];
	// --------------- converti la base 24 en valeur decimal --------

	assert(b24_to_ll("0", &v) == B24_OK && v == 0);
	assert(b24_to_ll("A", &v) == B24_OK && v == 10);
	assert(b24_to_ll("N", &v) == B24_OK && v == 23);
	assert(b24_to_ll("10", &v) == B24_OK && v == 24);
	assert(b24_to_ll("100", &v) == B24_OK && v == 576);
	assert(b24_to_ll("NN", &v) == B24_OK && v == 575);
	assert(b24_to_ll("a", &v) == B24_OK && v == 10);
	assert(b24_to_ll("1a", &v) == B24_OK && v == 34);
	assert(b24_to_ll("abc", &v) == B24_OK && v == 6036);

	//-------------- les signes ---------------
	assert(b24_to_ll("-1A", &v) == B24_OK && v == -34);
	assert(b24_to_ll("+1A", &v) == B24_OK && v == 34);
	assert(b24_to_ll("-0", &v) == B24_OK && v == 0);
	assert(b24_to_ll("-", &v) == B24_ERR_EMPTY);
	assert(b24_to_ll("--1", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("+-1", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1-", &v) == B24_ERR_INVALID_CHAR);

	//--------------- les refus ---------------

	assert(b24_to_ll(" 1A", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1A ", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1 A", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll(" ", &v) == B24_ERR_INVALID_CHAR);

	//--------------- caractere non autorise ---------------

	assert(b24_to_ll("", &v) == B24_ERR_EMPTY);
	assert(b24_to_ll("z", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("o", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1Z", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("1A#", &v) == B24_ERR_INVALID_CHAR);
	assert(b24_to_ll("12.5", &v) == B24_ERR_INVALID_CHAR);

	//--------------- base10 à texte ---------------

	assert(ll_to_b24(0, r, sizeof r) == B24_OK && strcmp(r, "0") == 0);
	assert(ll_to_b24(10, r, sizeof r) == B24_OK && strcmp(r, "A") == 0);
	assert(ll_to_b24(23, r, sizeof r) == B24_OK && strcmp(r, "N") == 0);
	assert(ll_to_b24(24, r, sizeof r) == B24_OK && strcmp(r, "10") == 0);
	assert(ll_to_b24(34, r, sizeof r) == B24_OK && strcmp(r, "1A") == 0);
	assert(ll_to_b24(576, r, sizeof r) == B24_OK && strcmp(r, "100") == 0);
	assert(ll_to_b24(-34, r, sizeof r) == B24_OK && strcmp(r, "-1A") == 0);

	//--------------- test de taille du buffer ---------------

	char petit[2];

	assert(ll_to_b24(24, petit, sizeof petit) == B24_ERR_OVERFLOW);

	//--------------- limites de long long ---------------

	assert(ll_to_b24(LLONG_MAX, r, sizeof r) == B24_OK);
	assert(strcmp(r, "ACD772JNC9L0L7") == 0);
	assert(b24_to_ll(r, &v) == B24_OK && v == LLONG_MAX);
	assert(ll_to_b24(LLONG_MIN, r, sizeof r) == B24_OK && r[0] == '-');

	// ---------- aller-retour sur une plage ----------
	for (long long n = -1000; n <= 1000; n++)
	{
		assert(ll_to_b24(n, r, sizeof r) == B24_OK);
		assert(b24_to_ll(r, &v) == B24_OK && v == n);
	}



	assert(b24_to_ll("NNNNNNNNNNNNNNNNNNNN", &v) == B24_ERR_OVERFLOW);

	assert(b24_to_ll("-NNNNNNNNNNNNNNNNNNNN", &v) == B24_ERR_OVERFLOW);

	assert(ll_to_b24(LLONG_MIN, r, sizeof r) == B24_OK);

	assert(b24_to_ll(r, &v) == B24_OK && v == LLONG_MIN);

	assert(b24_to_ll("+", &v) == B24_ERR_EMPTY);

	assert(b24_to_ll("12O", &v) == B24_ERR_INVALID_CHAR);


	printf("Tous les tests sont OK\n");

	return 0;
}
