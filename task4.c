/*Nedelcu Daria - Mara 311CD*/
#include "sateliti.h"

/*  Functie care gaseste parintele unor sateliti
*   - citim numarul de sateliti
*   - citim pe rand numele unui satelit
*   - pentru fiecare nume de satelit apelam functia findCode
*   - aceasta ne va returna codul satelitului
*   - pe care il stocam in vectorul de coduri (cuvinte)
*   - minLen = lungimea minima a codurilor
*   - m = lungimea comuna a codurilor
*   - parcurgem codul comun, pentru a determina satelitul parinte
*/
void getParent(Satellite satellite, FILE *in, FILE *out) {
    char line[maxiLine];
    fgets(line, maxiLine, in);
    line[strlen(line) - 1] = '\0';
    int number_of_satellites = atoi(line);
    char satellite_codes[maxiLine][maxiLine];
    
    for (int i = 0; i < number_of_satellites; i++) {
        fgets(line, maxiLine, in);
        if (line[strlen(line) - 1] == '\n') {
            line[strlen(line) - 1] = '\0';
        }

        findCode(satellite, line, satellite_codes[i], 0);
    }

    int miniLen = strlen(satellite_codes[0]);
    for (int i = 1; i < number_of_satellites; i++) {
        int len = strlen(satellite_codes[i]);
        if (len < miniLen)
            miniLen = len;
    }
    
    int m = 0;
    int ok = 1;
    while (ok == 1 && m < miniLen) {
        for (int i = 0; i < number_of_satellites; i++) {
            if (satellite_codes[0][m] != satellite_codes[i][m])
                ok = 0;
        }
        m++;
    }
    m--;
    
    satellite_codes[0][m] = '\0';
    int index = 0;
    while (index < m) {
        if (satellite_codes[0][index] == '0') {
            satellite = satellite->left;
        } else if (satellite_codes[0][index] == '1') {
            satellite = satellite->right;
        }
        index++;
    }
    fprintf(out, "%s\n", satellite->name);
}