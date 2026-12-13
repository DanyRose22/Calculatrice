//Elle sert à éviter que le même fichier soit lu deux fois.
#ifndef B24CALC_BASE24_H
#define B24CALC_BASE24_H

#include <stddef.h> //la bibliothèque standard du C

typedef enum {
    B24_OK = 0,             //  B24_OK la conversion a reussi
    B24_ERR_EMPTY,          //B24_ERR_EMPTY texte vide ou seulement un signe
    B24_ERR_INVALID_CHAR,   //B24_ERR_INVALID_CHAR un caractere n'est pas un chiffre base 24
    B24_ERR_OVERFLOW,       //B24_ERR_OVERFLOW le nombre ne tient pas dans un long long
} b24_status;


b24_status b24_to_ll(const char* str, long long* out);          // b24_to_ll convertit un texte en base 24 en un nombre long long.
                    //long long :C'est un type de nombre entier très grand Il va d'environ −9 milliards de milliards à +9 milliards de milliards
                    //const char* str :pour que la fonction lise le texte converti mais ne le change pas.
                    
b24_status ll_to_b24(long long value, char* buf, size_t size);  // ll_to_b24 transforme un nombre en texte en base 24, pour pouvoir l'afficher à l'écran.
                    //long long value : c'est le nombre que vous voulez convertir en base 24.
                    //size_t :c'est un type de nombre réservé aux tailles
#endif // fin de si (la condition)
