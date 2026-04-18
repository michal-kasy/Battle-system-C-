#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>

#include "Defs.h"
#include "LinkedList.h"

typedef struct Node{
    element data;
    struct Node* next;
}Node;


struct LinkedList {
    Node* head;
    Node* tail;
    CheckFunction check_func;
    freeFunction free_func;
    printFunction print_func;
    equalFunction compare_func;
    copyFunction copy_func;
};

//The function receives element and makes it a Node.
static Node* innitNode(LinkedList* linkedList,element elem){
    Node* node=(Node*)malloc(sizeof(Node));
    if (!node){
        return NULL; //couldn't find memory
    }
    node->data=linkedList->copy_func(elem);
    node->next=NULL;

    return node;
}

//The function frees the Node using the free function provided by the user.
static void freeNode(LinkedList* linkedList,Node* node){
    if (node){
        if(node->data) linkedList->free_func(node->data);
        free(node);
    }
}


LinkedList* createLinkedList(CheckFunction checkFunction,freeFunction freeFunction,printFunction printFunction, equalFunction equalFunction,copyFunction copyFunction){
    if (!checkFunction||!freeFunction||!printFunction||!equalFunction||!copyFunction) return NULL;

    LinkedList* linkedList=malloc(sizeof(LinkedList));
    if (!linkedList){
        return NULL; //couldn't find memory
    }

    linkedList->head=NULL;
    linkedList->tail=NULL;
    linkedList->check_func=checkFunction;
    linkedList->free_func=freeFunction;
    linkedList->print_func=printFunction;
    linkedList->compare_func=equalFunction;
    linkedList->copy_func=copyFunction;


    return linkedList;
}


void freeLinkedList(LinkedList* linkedList){
    if(linkedList){
        Node* cur_node=linkedList->head;
        while(cur_node){//deleting as long as we can

            Node* next=cur_node->next;
            linkedList->free_func(cur_node->data);
            free(cur_node);
            cur_node=next;
        }

        free(linkedList);
    }
}

status appendNode(LinkedList* linkedList, element elem){
    if (!linkedList||!elem) return null_parm_provided; //if got a null pointer

    Node* temp_node= innitNode(linkedList,elem);
    if (!temp_node) { // if prog couldn't allocate memory return fail
        return memory_allocation_fail;
    }
    if (linkedList->head==NULL){// if we have an empty list
        linkedList->head=temp_node;
        linkedList->tail=temp_node;
        return success;
    }
    else{ // if we already have values in the list
        linkedList->tail->next=temp_node;
        linkedList->tail=temp_node;
        return success;

    }


}

status deleteNode(LinkedList* linkedList, element elem){
    if (!linkedList||!elem) return null_parm_provided; //if got a null pointer
    if (!linkedList->head) return failure; // if the list is empty
    Node* prev_node=linkedList->head;
    Node* cur_node=linkedList->head->next;

    if(linkedList->compare_func(linkedList->head->data,elem)==0){ //if the elem is the head of the list
        Node *old=linkedList->head;
        linkedList->head=cur_node;
        if (cur_node==NULL) { // if we only have 1 value in the list before deleting
            linkedList->tail=NULL;
        }
        else if (cur_node==linkedList->tail) { //if we only habe 1 value in the list after deleting
            linkedList->tail=linkedList->head;
        }

        freeNode(linkedList,old);

        return success;
    }
    while(cur_node){ //running on every node in the list
        if (linkedList->compare_func(cur_node->data,elem)==0){ // found the elem that we want to delete
            if (!cur_node->next){ // if it is the last elem in the list
                prev_node->next=NULL;
                linkedList->tail=prev_node;
                freeNode(linkedList,cur_node);
                return success;
            }
            prev_node->next=cur_node->next;
            freeNode(linkedList,cur_node);
            return success;
        }
        prev_node=cur_node;
        cur_node=cur_node->next;
    }
    return failure; // went through every node in the list and couldn't find the elem to delete
}

void displayList(LinkedList* linkedList){
    if (!linkedList) return ;
    Node* cur_node=linkedList->head;
    while(cur_node){
        linkedList->print_func(cur_node->data);
        cur_node=cur_node->next;
    }
}

element searchByKeyInList(LinkedList* linkedList, element key){
    if (!linkedList||!key) return NULL;
    Node* cur_node=linkedList->head;
    while(cur_node){
        if (linkedList->check_func(cur_node->data,key)==0){ // if the node is the one we are looking for
            return cur_node->data;
        }
        cur_node=cur_node->next;
    }
    return NULL;
}

