/*Nedelcu Daria - Mara 311CD*/
#include "sateliti.h"


/*  Functia care proceseaza coduurile
*   - citim numar de coduri
*   - pentru fiecare cod citim linia
*   - codul citit il trimitem mai departe la decodare
*   - il decodam pana ce in acesta nu mai sunt caractere
*/
void getSatellite(Satellite satellite, FILE *in, FILE *out) {
    char line[maxiLine];
    fgets(line, maxiLine, in);
    line[strlen(line) - 1] = '\0';
    int number_of_codes = atoi(line);
    
    for (int i = 0; i < number_of_codes; i++) {
        fgets(line, maxiLine, in);
        if (line[strlen(line) - 1] == '\n') {
            line[strlen(line) - 1] = '\0';
        }

        while (strlen(line) > 0)
            decode(satellite, line, out);
        fprintf(out, "\n");
    }
}

/*  Functie care afiseaza satelitul (funza) in functie de codul citit
*   - parcurgem arborele in functie de cod
*   - facem aceasta parcurgere pana cand ajungfem la o frunza sau
*   codul nu mai are caractere
*   - la final afisam numele satelitului, daca acesta este o frunza
*   - in caz ca mai avem caractere in cod, acesta se intoarce parcurs pana
*   in acest punct la functia originala si se apeleaza iar aceasta functie
*/
void decode(Satellite satellite, char line[1001], FILE *out) {
    while (satellite->left != NULL && strlen(line) > 0) {
        if (line[0] == '0') {
            satellite = satellite->left;
        } else if (line[0] == '1') {
            satellite = satellite->right;
        }
        char aux[1001];
        strncpy(aux, line + 1, strlen(line) - 1);
        strncpy(line, aux, strlen(line) - 1);
        line[strlen(line) - 1] = '\0';
    }
    if (satellite->left == NULL) {
        fprintf(out, "%s ", satellite->name);
    }
}