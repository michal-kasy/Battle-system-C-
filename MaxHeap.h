#ifndef _MAXHEP_H
#define _MAXHEAP_H
#include "Defs.h"

typedef struct MaxHeap_S MaxHeap;


/**
 * The function create a MaxHeap.
 * @param name  char*, the name of the heap.
 * @param capacity int which means max number of values that can be in the heap.
 * @param sortFunction  A function that says how to sort elements.
 * @param printFunction A function that prints the element.
 * @param copyFunction A function that copies the element.
 * @param freeFunction A function that free the element.
 * @return NULL if there has been error or a pointer to MaxHeap if building was successful.
 */
MaxHeap* createHeap(char* name, int capacity, equalFunction sortFunction,printFunction printFunction, copyFunction copyFunction, freeFunction freeFunction);
/**
 * The function copies a MaxHeap
 * @param maxHeap pointer to the MaxHeap that we want to copy
 * @return a pointer to a new MaxHeap that contains all the data of the original one.
 */
MaxHeap* copyHeap(MaxHeap* maxHeap);
/**
 * The function free the MaxHeap
 * @param maxHeap a pointer to a MaxHeap.
 * @return success if the destroy was successful, failure if it wasn't.
 */
status destroyHeap(MaxHeap* maxHeap);
/**
 * The function adds a copy of the element to the MaxHeap.
 * @param maxHeap a pointer to a MaxHeap.
 * @param elem the element we want to add.
 * @return a status, success if insertion was successful, failure if heap is at max capacity, and null_parm_provided if received null parameter.
 */
status insertToHeap(MaxHeap* maxHeap, element elem);
/**
 * The function removes and returns the max element in the Heap.
 * @param maxHeap a pointer to a MaxHeap.
 * @return the element itself if there is one. NULL if list is empty or maxHeap is NULL.
 */
element PopMaxHeap(MaxHeap* maxHeap);
/**
 * The function prints the Heap.
 * @param maxHeap a pointer to a MaxHeap.
 * @return a status, success if print was successful, failure if couldn't print, and null_parm_provided if received null parameter.
 */
status printHeap(MaxHeap* maxHeap);
/**
 * The function returns the max element in the Heap.
 * @param maxHeap a pointer to a MaxHeap.
 * @return the element itself if there is one. NULL if list is empty or maxHeap is NULL.
 */
element TopMaxHeap(MaxHeap* maxHeap);
/**
 * The function returns the heap's Id.
 * @param maxHeap a pointer to a MaxHeap.
 * @return char*, heaps name.
 */
char* getHeapId(MaxHeap* maxHeap);
/**
 * The function returns the heap current size.
 * @param maxHeap a pointer to a MaxHeap.
 * @return int, which is the amount of values currently in the heap
 */
int getHeapCurrentSize(MaxHeap* maxHeap);

#endif