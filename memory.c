/*Nedelcu Daria - Mara 311CD*/
#include "sateliti.h"

/*
*	Functie care creează un arbore de tip satelit cu un singur nod
*	- aloca memorie pentru un arbore de tip satelit
*	- seteazt frecventa satelitului
*	- setează numele satelitului
*	- setează satelitii stanga, dreapta si parintele la NULL
*	- returneaza satelitul creat
*/
Satellite createSatellite(int value, char *name) {
	Satellite root = malloc(sizeof(SatelliteNode));
	if (root == NULL) {
		printf("Memory allocation failed\n");
		return NULL;
	}
	root->frequency = value;
	root->name = malloc(maxiName * sizeof(char));
	strncpy(root->name, name, maxiName);
	root->left = NULL;
	root->right = NULL;
	root->parent = NULL;
	return root;
}

/*
*   Funcție care dealoca intreaga memorie alocata pentru un arbore binar
*	- root va pointa catre NULL după ce se va apela functia
*/
void destroySatellite(Satellite *root) {
    if (*root == NULL || root == NULL) {
        return;
    }
	if ((*root)->left != NULL) {
    	destroySatellite(&(*root)->left);
	}
	if ((*root)->right != NULL) {
		destroySatellite(&(*root)->right);
	}
	if ((*root)->name != NULL) {
		free((*root)->name);
		(*root)->name = NULL;
	}
    free(*root);
    *root = NULL;
}


/*
*   Functie care creeaza un MinHeap
*	- aloca memorie pentru un MinHeap
*	- seteaza dimensiunea curenta la 0
*	- seteaza capacitatea maxima
*/
MinHeap* createMinHeap(int capacity) {
    MinHeap *minHeap = malloc(sizeof(MinHeap));
	if (minHeap == NULL) {
		printf("Memory allocation failed\n");
		return NULL;
	}
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->array = malloc(capacity * sizeof(Satellite));
	if (minHeap->array == NULL) {
		printf("Memory allocation failed\n");
		free(minHeap);
		return NULL;
	}
    return minHeap;
}

/*
*   Funcție care elibereaza memoria alocata pentru un MinHeap
*	- setează dimensiunea curentă la 0
*   - setează capacitatea maximă la 0
*	- elibereaza memoria alocata pentru fiecare satelit din MinHeap
*/
void destroyMinHeap(MinHeap *minHeap) {
	if (minHeap == NULL) 
		return;

	if (minHeap->array != NULL) {
		for (int i = 0; i < minHeap->size; i++) {
			if (minHeap->array[i] != NULL) {
				destroySatellite(&minHeap->array[i]);
			}
		}
	free(minHeap->array);
	minHeap->array = NULL;
	}

    minHeap->size = 0;
    minHeap->capacity = 0;

	free(minHeap);
}

/*	Functie care creeaza o coada
*	- aloca memorie pentru o coada
*	- seteaza dimensiunea curenta la 0
*	- seteaza primul si ultimul nod la NULL
*/
Queue* createQueue(void){
	Queue* q = (Queue*)malloc(sizeof(Queue));
	if (q == NULL) {
		printf("Memory allocation failed\n");
		return NULL;
	}
	q->front = NULL;
	q->rear = NULL;
	q->size = 0;
	return q;
}

/*	Functie care elibereaza memoria alocata pentru o coada
*	- elibereaza fiecare nod din coada
*	- elibereaza coada
*/
void destroyQueue(Queue *q){
	if (q == NULL)
		return;
	QueueNode* temp = q->front;
	while(q->front != NULL){
		q->front = q->front->next;
		free(temp);
		temp = q->front;
	}
	free(q);
	return;
}