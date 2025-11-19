/*Nedelcu Daria - Mara 311CD*/
#include "sateliti.h"


/*  Functie care citeste satelitii din fisier
*   - se citeste numarul de sateliti
*   - se citeste fiecare satelit
*   - se creeaza un satelit pentru fiecare satelit citit
*   - se adauga satelitul in MinHeap
*/
void readSatellites(FILE* in, MinHeap *minHeap) {
    char *line = malloc(sizeof(char) * maxiLine);

    fgets(line, maxiLine, in);
    if (line[strlen(line) - 1] == '\n')
        line[strlen(line) - 1] = '\0';
    int number_of_satellites = atoi(line);
    minHeap->size = number_of_satellites;

    for (int i = 0; i < number_of_satellites; i++) {
        fgets(line, maxiLine, in);
        if (line[strlen(line) - 1] == '\n')
            line[strlen(line) - 1] = '\0';

        char *frequency_char = strtok(line, " ");
        int frequency = atoi(frequency_char);
        char *name = strtok(NULL, " ");

        Satellite newSatellite = createSatellite(frequency, name);
        minHeap->array[i] = newSatellite;
    }

    free(line);
}


/*  Functie care sorteaza minHeap-ul descrescator
*   - se sorteaza MinHeap-ul in functie de frecventa satelitilor
*   - in cazul in care frecventele sunt egale,
*    se sorteaza in functie de nume, alfabetic
*/
void sortMinHeap(MinHeap *minHeap) {
    Satellite aux;
    for (int i = 0; i < minHeap->size - 1; i++) {
        for (int j = i + 1; j < minHeap->size; j++) {
            if (minHeap->array[i]->frequency <
                minHeap->array[j]->frequency) {
                aux = minHeap->array[i];
                minHeap->array[i] = minHeap->array[j];
                minHeap->array[j] = aux;
            } else if (minHeap->array[i]->frequency ==
                        minHeap->array[j]->frequency) {
                if (strcmp(minHeap->array[i]->name,
                    minHeap->array[j]->name) < 0) {
                    aux = minHeap->array[i];
                    minHeap->array[i] = minHeap->array[j];
                    minHeap->array[j] = aux;
                }
            }
        }
    }
}


/*  Functie care creeaza arborele satelitilor
*   - sortam descrescator MinHeap-ul
*   - se creeaza un satelit nou, care va fi
*   parintele ultimilor 2 sateliti din minHeap
*   - setam copii satelitului nou creat
*   - adaugam noul sateli in minHeap
*   - scadem size-ul minHeap-ului
*/
void mergeMinHeap(MinHeap *minHeap) {
    sortMinHeap(minHeap);

    char newName[maxiName];
    strncpy(newName, minHeap->array[minHeap->size - 1]->name, maxiName);
    strncat(newName, minHeap->array[minHeap->size - 2]->name,
            maxiName - strlen(newName) - 1);
    int newFrequency = minHeap->array[minHeap->size - 1]->frequency +
                        minHeap->array[minHeap->size - 2]->frequency;
    Satellite newSatellite = createSatellite(newFrequency, newName);

    minHeap->array[minHeap->size - 1]->parent = newSatellite;
    minHeap->array[minHeap->size - 2]->parent = newSatellite;

    newSatellite->left = minHeap->array[minHeap->size - 1];
    newSatellite->right = minHeap->array[minHeap->size - 2];
    minHeap->array[minHeap->size - 2] = newSatellite;
    minHeap->size--;
}


/*  Functie care pune un satelit in coada
*   - se aloca memorie pentru un nou nod
*   - se adauga satelitul in coada
*   - se incrementeaza dimensiunea cozii
*/
void enqueue(Queue *q, Satellite elem){
	QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
	newNode->elem = elem;
	q->size++;
	newNode->next = NULL;
	if(q->rear == NULL){
		q->front = newNode;
		q->rear = newNode;
		return;
	}
	q->rear->next = newNode;
	q->rear = newNode;
}

/*  Functie care elibereaza un nod din coada
*   - se decrementeaza dimensiunea cozii
*   - se elibereaza nodul din fata cozii
*   - se muta pointerul la nodul din fata cozii
*   - daca coada devine goala, se seteaza rear-ul la NULL
*/
void dequeue(Queue* q){
	if (q->front == NULL)
		return;
	q->size--;
	QueueNode* temp = q->front;
	q->front = q->front->next;
	if(q->front == NULL)
		q->rear = NULL;
	free(temp);
}

/*  Functie care verifica daca coada este goala
*   - returneaza 1 daca coada este goala
*   - returneaza 0 daca coada nu este goala
*/
int isQueueEmpty(Queue *q){
	if (q->rear == NULL)
		return 1;
	return 0;
}

/*  Functie care returneaza elementul din fata cozii
*/
Satellite front(Queue* q){
	if(q->front == NULL)
		return NULL;
	return q->front->elem;
}


/*  Functie care printeaza satelitii in ordine, pe niveluri
*   - se foloseste o coada pentru a parcurge arborele
*   - se afiseaza frecventa si numele satelitului
*   - se afiseaza un newline la sfarsitul fiecarui nivel
*   - level = numarul de noduri de pe nivelul curent
*   - ct = numarul de noduri de pe nivelul urmator
*   - se decrementeaza level la fiecare nod afisat
*   - se incrementeaza ct la fiecare nod adaugat in coada
*   - se reseteaza level si ct la sfarsitul fiecarui nivel
*/
void printSatellite(Satellite root, FILE *out) {
    if (root == NULL) {
        return;
    }

    int ct = 0;
    int level = 1;
    Queue *q = createQueue();
    enqueue(q, root);
    while (!isQueueEmpty(q)) {
        Satellite current = front(q);
        dequeue(q);

        fprintf(out, "%d-%s ", current->frequency, current->name);
        level--;
        

        if (current->left != NULL) {
            enqueue(q, current->left);
            ct++;
        }
        if (current->right != NULL) {
            enqueue(q, current->right);
            ct++;
        }

        if (level == 0) {
            level = ct;
            ct = 0;
            fprintf(out, "\n");
        }
    }
    fprintf(out, "\n");

    destroyQueue(q);
}