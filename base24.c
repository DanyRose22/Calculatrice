#include "base24.h"
#include <ctype.h>
#include <limits.h>
#include <string.h>


static int digit_value(char c)
{
    if (c >= '0' && c <= '9')
    {
        return c - '0';
    }

    if (c >= 'a' && c <= 'n')
    {
        c = c - ('a' - 'A');
    }

    if (c >= 'A' && c <= 'N')
    {
        return c - 'A' + 10;
    }

    return -1;
}


b24_status b24_to_ll(const char* str, long long* out)
{
    unsigned long long valeur = 0;
    unsigned long long limite;
    int signe = 1;
    int chiffre;

    // Vérifier si la chaîne est vide
    if (*str == '\0')
    {
        return B24_ERR_EMPTY;
    }

    // Vérifier le signe
    if (*str == '-')
    {
        signe = -1;
        str++;
    }
    else if (*str == '+')
    {
        str++;
    }

    // Définir la limite selon le signe
    limite = (signe == -1)
        ? (unsigned long long)LLONG_MAX + 1ULL
        : (unsigned long long)LLONG_MAX;

    // Vérifier les chiffres et effectuer la conversion
    if (*str == '\0')
    {
        return B24_ERR_EMPTY;
    }

    while (*str != '\0')
    {
        chiffre = digit_value(*str);

        if (chiffre == -1)
        {
            return B24_ERR_INVALID_CHAR;
        }

        // Vérifier le dépassement avant le calcul
        if (valeur > (limite - (unsigned)chiffre) / 24ULL)
        {
            return B24_ERR_OVERFLOW;
        }

        valeur = valeur * 24ULL + (unsigned)chiffre;

        str++;
    }

    // Stocker le résultat
    if (signe == -1)
    {
        if (valeur == (unsigned long long)LLONG_MAX + 1ULL)
        {
            *out = LLONG_MIN;
        }
        else
        {
            *out = -(long long)valeur;
        }
    }
    else
    {
        *out = (long long)valeur;
    }

    return B24_OK;
}

b24_status ll_to_b24(long long value, char* buf, size_t size)
{
    const char* chiffres = "0123456789ABCDEFGHIJKLMN";
    char temporaire[sizeof(unsigned long long) * CHAR_BIT + 1];

    unsigned long long nombre;
    size_t i = 0;
    size_t longueur;
    int negatif = 0;

    if (value < 0)
    {
        negatif = 1;
        nombre = (unsigned long long)(-(value + 1)) + 1ULL;
    }
    else
    {
        nombre = (unsigned long long)value;
    }

    do
    {
        temporaire[i] = chiffres[nombre % 24];
        i++;

        nombre = nombre / 24;

    } while (nombre != 0);

    longueur = i + negatif + 1;

    if (size < longueur)
    {
        return B24_ERR_OVERFLOW;
    }

    size_t position = 0;

    if (negatif)
    {
        buf[position] = '-';
        position++;
    }

    while (i > 0)
    {
        i--;
        buf[position] = temporaire[i];
        position++;
    }

    buf[position] = '\0';

    return B24_OK;
}

