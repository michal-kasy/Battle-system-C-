#ifndef _LINKEDLIST_H
#define _LINKEDLIST_H
#include "Defs.h"

typedef int (*CheckFunction)(element,element);
typedef struct LinkedList LinkedList;


/**
 * The function builds Linked List
 * @param checkFunction  A function that checks if a Element fits the key.
 * @param freeFunction A function that free the element.
 * @param printFunction A function that prints the element.
 * @param equalFunction A function that checks if two elements are equal the element.
 * @param copyFunction A function that copies the element.
 * @return NULL if there has been error or a pointer to linked list if building was successful.
 */
LinkedList* createLinkedList(CheckFunction checkFunction,freeFunction freeFunction,printFunction printFunction, equalFunction equalFunction,copyFunction copyFunction);
/**
 * The function frees linkedlist.
 * @param linkedList a pointer to a LinkedList we want to free.
 */
void freeLinkedList(LinkedList* linkedList);
/**
 * The function adds a copy of the element to the list.
 * @param linkedList a pointer to a LinkedList that we want to add to.
 * @param elem element we wish to add
 * @returns success if it was added successfully, null_parm_provided if either of the parms were NULL and memory allocation fail if allocation memory failed
 */
status appendNode(LinkedList* linkedList, element elem);
/**
 * The function deletes the Node that contains the element in its data.
 * @param linkedList a pointer to a LinkedList we want to delete from
 * @param elem element we want to delete.
 * @return failure if the list is empty, null_parm_provided if either linkedlist or elem is null and success if it was successful.
 */
status deleteNode(LinkedList* linkedList, element elem);
/**
 * The function prints the linked list.
 * @param linkedList a pointer to a LinkedList we want to print.
 */
void displayList(LinkedList* linkedList);
/**
 * The function checks if there is a node that fits the key provided.
 * @param linkedList a pointer to a LinkedList we search in
 * @param key the key we want to search with
 * @return the first Element (**not a copy**) that fits the key or NULL if there isn't one.
 */
element searchByKeyInList(LinkedList* linkedList,element key);


#endif