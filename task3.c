/*Nedelcu Daria - Mara 311CD*/
#include "sateliti.h"


/*  Functie care proceseaza satelitii, in vederea codurilor lor
*   - citim numarul de sateliti
*   - citim pe rand numele unui satelit
*   - pentru fiecare nume de satelit apelam functia findCode
*   - aceasta ne va returna codul satelitului
*   - la final afisam codul satelitului
*/
void getCodes(Satellite satellite, FILE *in, FILE *out) {
    char line[maxiLine];
    fgets(line, maxiLine, in);
    line[strlen(line) - 1] = '\0';
    int number_of_satellites = atoi(line);
    
    for (int i = 0; i < number_of_satellites; i++) {
        fgets(line, maxiLine, in);
        if (line[strlen(line) - 1] == '\n') {
            line[strlen(line) - 1] = '\0';
        }

        char code[maxiLine];
        findCode(satellite, line, code, 0);
        fprintf(out, "%s", code);
    }
    fprintf(out, "\n");
}

/*  Functie care face codul satelitului
*   - functia este una recursiva
*   - depth =  adancimea curenta a arborelui de sateliti
*   - daca am ajuns la satelitul dorit, nu mai apelam functia recursiv si
*   returnam 1 (am gasit satelitul)
*   - altfel verificam daca exista un satelit stang, punem pe cod
*   de adancime(nivel) 0, si apelam functia recursiv
*   - facem acelasi lucru si pentru satelitul drept, doar ca punem 1
*   - daca am mers pe ramura buna functia returneaza 1
*   - astfel valorile din cod o sa fie rescrise astfel incat in cod
*   in final sa avem codul bun al satelitului dorit
*/
int findCode(Satellite satellite, const char* name, char* code, int depth) {
    if (strcmp(satellite->name, name) == 0) {
        code[depth] = '\0';
        return 1;
    }

    if (satellite->left != NULL) {
        code[depth] = '0';
        if (findCode(satellite->left, name, code, depth + 1) != 0)
            return 1;
    }

    if (satellite->right != NULL) {
        code[depth] = '1';
        if (findCode(satellite->right, name, code, depth + 1) != 0)
            return 1;
    }

    return 0;
}