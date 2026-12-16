#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "base24.h"
#include "lexer.h"
#include "parser.h"

#define LINE_SIZE 256
#define RESULT_SIZE 32

/* Résultat de la lecture d'une ligne au clavier. */
typedef enum {
    READ_OK,          /* une ligne a été lue */
    READ_EOF,         /* plus rien à lire (Ctrl+Z puis Entrée sous Windows) */
    READ_TOO_LONG     /* la ligne dépasse la taille du tableau */
} read_status;

/*
 * Par défaut la console Windows n'affiche pas bien les accents d'un texte UTF-8.
 * Cette commande la met en UTF-8 ("> nul" cache le message de la commande).
 */
static void prepare_console(void)
{
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
}

static void print_help(void)
{
    puts("Calculatrice en base 24");
    puts("  Chiffres : 0-9 puis A-N (les minuscules sont acceptées)");
    puts("  Opérateurs : + - * / et parenthèses ( )");
    puts("  Exemple : (A + B) * C");
    puts("  Commandes : help, quit, exit");
}

/*
 * Lit une ligne tapée au clavier et enlève le retour à la ligne.
 * fgets ne lit jamais plus que la taille du tableau : une ligne trop longue est coupée.
 * Dans ce cas, on vide le reste de la ligne pour qu'il ne gêne pas la saisie suivante.
 */
static read_status read_line(char* line, size_t size)
{
    size_t length;
    int c;

    if (fgets(line, (int)size, stdin) == NULL)
    {
        return READ_EOF;
    }
    length = strcspn(line, "\r\n");
    if (line[length] == '\0')
    {
        /* Pas de retour à la ligne : soit la ligne a été coupée, soit c'est la dernière. */
        c = getchar();
        if (c != '\n' && c != EOF)
        {
            while (c != '\n' && c != EOF)
            {
                c = getchar();
            }
            return READ_TOO_LONG;
        }
    }
    line[length] = '\0';
    return READ_OK;
}

/* Vrai si la ligne ne contient que des espaces (ou rien du tout). */
static bool is_blank(const char* line)
{
    while (*line != '\0')
    {
        if (!isspace((unsigned char)*line))
        {
            return false;
        }
        line++;
    }
    return true;
}

/* Vrai si la ligne est exactement la commande donnée, en ignorant les espaces autour. */
static bool command_matches(const char* line, const char* name)
{
    size_t length;

    while (isspace((unsigned char)*line))
    {
        line++;
    }
    length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1]))
    {
        length--;
    }
    return length == strlen(name) && strncmp(line, name, length) == 0;
}

/* Affiche le résultat d'un calcul, écrit en base 24. */
static void print_result(long long value)
{
    printf("(decimal : %lld)\n", value);
    char text[RESULT_SIZE];

    if (ll_to_b24(value, text, sizeof text) == B24_OK)
    {
        puts(text);
    }
    else
    {
        puts("Erreur : affichage impossible");
    }
}

/*
 * Affiche l'erreur trouvée par le lexeur. Il nous donne une position (la première est 1).
 * À cette position, soit il y a un caractère interdit, soit c'est le début d'un nombre
 * trop grand. Pour savoir lequel, on regarde si ce caractère est un chiffre valide.
 */
static void print_lexer_error(const char* text, size_t position)
{
    char one[2];
    long long ignored;

    if (position == LEXER_ERR_MEMORY)
    {
        puts("Erreur : mémoire insuffisante");
        return;
    }
    one[0] = text[position - 1];
    one[1] = '\0';
    if (b24_to_ll(one, &ignored) == B24_OK)
    {
        puts("Erreur : dépassement de capacité");
        return;
    }
    printf("Erreur : caractère invalide '%c' (position %zu)\n", text[position - 1], position);
}

/* Affiche l'erreur trouvée pendant le calcul, avec les messages imposés. */
static void print_eval_error(eval_status status)
{
    switch (status)
    {
    case EVAL_ERR_PAREN:    puts("Erreur : parenthèses non équilibrées"); break;
    case EVAL_ERR_DIV_ZERO: puts("Erreur : division par zéro");           break;
    case EVAL_ERR_OVERFLOW: puts("Erreur : dépassement de capacité");     break;
    default:                puts("Erreur : syntaxe invalide");            break;
    }
}

/* Découpe la ligne en jetons, calcule, puis affiche le résultat ou l'erreur. */
static void run_expression(const char* text)
{
    token* tokens = NULL;
    size_t count = 0;
    long long value = 0;
    size_t error = lexer_tokenize(text, &tokens, &count);
    eval_status status;

    if (error != 0)
    {
        print_lexer_error(text, error);
        return;
    }
    status = parser_evaluate(tokens, count, &value);
    lexer_free(tokens);
    if (status == EVAL_OK)
    {
        print_result(value);
    }
    else
    {
        print_eval_error(status);
    }
}

int main(void)
{
    char line[LINE_SIZE];
    read_status status;

    prepare_console();
    for (;;)
    {
        printf("b24> ");
        fflush(stdout);
        status = read_line(line, sizeof line);
        if (status == READ_EOF)
        {
            break;
        }
        if (status == READ_TOO_LONG)
        {
            puts("Erreur : ligne trop longue");
        }
        else if (command_matches(line, "quit") || command_matches(line, "exit"))
        {
            break;
        }
        else if (command_matches(line, "help"))
        {
            print_help();
        }
        else if (!is_blank(line))
        {
            run_expression(line);
        }
    }
    return 0;
}
