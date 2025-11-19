/*Nedelcu Daria - Mara 311CD*/
#include "sateliti.h"

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Not enough arguments\n");
        return 0;
    }

    FILE *in = fopen(argv[2], "r");
    FILE *out = fopen(argv[3], "w");

    // Formarea arborelui satelitilor
    MinHeap *minHeap = createMinHeap(1000);
    readSatellites(in, minHeap);
    while (minHeap->size > 1) {
        mergeMinHeap(minHeap);
    }
    Satellite root = minHeap->array[0];


    // Meniul de comenzi
    if (strcmp(argv[1], "-c1") == 0)
        printSatellite(root, out);

    if (strcmp(argv[1], "-c2") == 0)
        getSatellite(root, in, out);

    if (strcmp(argv[1], "-c3") == 0)
        getCodes(root, in, out);

    if (strcmp(argv[1], "-c4") == 0)
        getParent(root, in, out);


    // Dealocarea memoriei
    destroyMinHeap(minHeap);

    fclose(in);
    fclose(out);
}