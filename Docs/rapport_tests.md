# Rapport de test : module Base24

- **Projet** : calculatrice en base 24 (piscine code)
- **Module teste** : `base24.c` et `base24.h` (fonctions `b24_to_ll` et `ll_to_b24`)
- **Fichier de tests** : `tests_base24.c`
- **Auteur** : LOLA PEGUY Robel / Branch : LOLA


## 1. Objectif

Verifier que le module Base24 respecte le cahier des charges :

- conversion d'un texte en base 24 vers un `long long` (`b24_to_ll`) ;
- conversion d'un `long long` vers un texte en base 24, en majuscules (`ll_to_b24`) ;
- minuscules acceptees en entree, signes `+` et `-`, nombres negatifs ;
- detection des erreurs : chaine vide, caractere invalide, depassement de capacite.

## 2. Comment lancer les tests

1. Ouvrir la solution dans Visual Studio 2022.
2. Choisir la configuration **Debug** et la plateforme **x64**.
3. Compiler en C17 avec `/W4 /WX` (avertissement = erreur <=> zero avertissement = zero erreur).
4. Lancer avec **Ctrl+F5**.

Les tests utilisent `assert` (`<assert.h>`). Si un `assert` reussit rien ne se passe le programme se laance normalement et si l' `assert` echoue le programme se block.  Les `assert` ne sont actifs qu'en Debug : en Release, ils sont supprimes.

Le fichier `main.c` est exclu de la generation, car un programme ne peut contenir qu'un seul `main`. Pour l'instant, le `main` qui s'execute est celui de `tests_base24.c`.

## 3. Statuts retournes par le module

| Statut | Signification |
|---|---|
| `B24_OK` | la conversion a reussi |
| `B24_ERR_EMPTY` | rien a convertir : chaine vide, ou seulement un signe |
| `B24_ERR_INVALID_CHAR` | un caractere n'est pas un chiffre base 24 (par exemple `Z`, espace, `.`) |
| `B24_ERR_OVERFLOW` | le nombre ne tient pas dans un `long long`, ou le tampon de sortie est trop petit |

## 4. Resultats par section

| Fonction de test | Ce qu'elle verifie | Assertions | Resultat |
|---|---|---|---|
| `test_valeurs_valides` | chiffres, lettres A a N, majuscules et minuscules | 9 | OK |
| `test_signes` | signes `+` et `-`, doubles signes refuses | 6 | OK |
| `test_rien_a_convertir` | chaine vide, `-` seul, `+` seul | 3 | OK |
| `test_espaces_refuses` | espaces au debut, a la fin, au milieu | 4 | OK |
| `test_caracteres_interdits` | lettres au-dela de N, `#`, `.` | 6 | OK |
| `test_decimal_vers_base24` | conversion nombre vers texte, y compris un negatif | 7 | OK |
| `test_buffer_trop_petit` | tampon trop petit pour le resultat | 1 | OK |
| `test_limites_long_long` | `LLONG_MAX` et `LLONG_MIN` : conversion et retour | 5 | OK |
| `test_depassements` | depassements, et frontiere exacte de `long long` | 6 | OK |
| `test_aller_retour` | de -1000 a 1000 : nombre, texte, puis nombre | 2 | OK |



## 5. Sortie de la console

```
test_valeurs_valides : OK
test_signes : OK
test_rien_a_convertir : OK
test_espaces_refuses : OK
test_caracteres_interdits : OK
test_decimal_vers_base24 : OK
test_buffer_trop_petit : OK
test_limites_long_long : OK
test_depassements : OK
test_aller_retour : OK
Tous les tests sont OK
```

Le programme se termine avec le code 0, ce qui signifie qu'aucun `assert` n'a echoue.

