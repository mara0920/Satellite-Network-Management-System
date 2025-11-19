/*Nedelcu Daria - Mara 311CD*/
#ifndef SATELITI_H__
#define SATELITI_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define maxiFrequency 10000
#define maxiName 1001
#define maxiLine 1001

/*
*   Structura unui satelit
*   - frequency: frecventa satelitului
*   - name: numele satelitului
*   - left: satelitul stang
*   - right: satelitul drept
*   - parent: parintele satelitului
*/
typedef struct Satellite {
    int frequency;
    char *name;
    struct Satellite* left;
    struct Satellite* right;
    struct Satellite* parent;
} SatelliteNode, *Satellite;

/*  Structura unui MinHeap
*   - array: vectorul de sateliti
*   - size: dimensiunea curenta a heap-ului
*   - capacity: capacitatea maxima a heap-ului
*/
typedef struct {
    Satellite* array;
    int size;
    int capacity;
} MinHeap;


/*  Structura unui nod din coada
*   - elem: elementul din coada
*   - next: urmatorul nod din coada
*/
typedef struct QueueNode{
	Satellite elem;
	struct QueueNode *next;
}QueueNode;

/*  Structura unei cozi
*   - front: primul nod din coada
*   - rear: ultimul nod din coada
*   - size: dimensiunea curenta a cozii
*/
typedef struct Queue{
	QueueNode *front;
	QueueNode *rear;
	long size;
}Queue;



/*  Functii pentru alocarea si dealocarea memoriei
*   - se gasesc in fisierul memory.c
*/
Satellite createSatellite(int value, char *name);
void destroySatellite(Satellite *root);
MinHeap* createMinHeap(int capacity);
void destroyMinHeap(MinHeap *minHeap);
Queue* createQueue(void);
void destroyQueue(Queue *q);


/*  Functii pentru task1
*   - se gasesc in fisierul task1.c
*/
void readSatellites(FILE* in, MinHeap *minHeap);
void sortMinHeap(MinHeap *minheap);
void mergeMinHeap(MinHeap *minHeap);
void enqueue(Queue *q, Satellite elem);
void dequeue(Queue* q);
int isQueueEmpty(Queue *q);
Satellite front(Queue* q);
void printSatellite(Satellite root, FILE *out);


/*  Functii pentru task2
*   - se gasesc in fisierul task2.c
*/
void getSatellite(Satellite satellite, FILE *in, FILE *out);
void decode(Satellite satellite, char line[1001], FILE *out);


/*  Functii pentru task3
*   - se gasesc in fisierul task3.c
*/
void getCodes(Satellite satellite, FILE *in, FILE *out);
int findCode(Satellite root, const char* name, char* code, int depth);


/*  Functii pentru task4
*   - se gasesc in fisierul task4.c
*/
void getParent(Satellite satellite, FILE *in, FILE *out);

#endif