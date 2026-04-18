#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "MaxHeap.h"
struct MaxHeap_S{
    char* name;
    int capacity;
    int cur_size;
    element* max_list;
    equalFunction sort_func;
    printFunction print_func;
    copyFunction copy_func;
    freeFunction free_func;
};

MaxHeap* createHeap(char* name, int capacity, equalFunction sortFunction,printFunction printFunction, copyFunction copyFunction, freeFunction freeFunction){
    if (!sortFunction||!printFunction||!copyFunction||!freeFunction) return NULL;

    MaxHeap* maxHeap=(MaxHeap*)malloc(sizeof(MaxHeap));
    if (!maxHeap) return NULL;
    char* temp_name=(char*)malloc(strlen(name)+1);
    if (!temp_name){ // if failed to create memory
        free(maxHeap);
        return NULL;
    }
    strcpy(temp_name, name);
    maxHeap->name=temp_name;
    maxHeap->capacity=capacity;
    maxHeap->cur_size=0;
    maxHeap->sort_func=sortFunction;
    maxHeap->print_func=printFunction;
    maxHeap->copy_func=copyFunction;
    maxHeap->free_func=freeFunction;
    maxHeap->max_list=(element*)malloc(sizeof(element)*capacity);
    if (!maxHeap->max_list){ //if failed to create memory
        free(maxHeap->name);
        free(maxHeap);
        return NULL;
    }
    for (int i=0;i<capacity;i++){ // initializing every cell to null
        maxHeap->max_list[i]=NULL;
    }

    return maxHeap;
}

MaxHeap* copyHeap(MaxHeap* maxHeap){
    if (!maxHeap) return NULL;
    MaxHeap* newHeap= createHeap(maxHeap->name,maxHeap->capacity,maxHeap->sort_func,maxHeap->print_func,maxHeap->copy_func,maxHeap->free_func);
    if (!newHeap) return NULL;
    newHeap->cur_size=maxHeap->cur_size;
    for (int i=0;i<newHeap->cur_size;i++){ // copying every cell in list
        newHeap->max_list[i]=newHeap->copy_func(maxHeap->max_list[i]);


    }
    return newHeap;
}

status destroyHeap(MaxHeap* maxHeap){
    if (maxHeap){
        if (maxHeap->name) {// if there is a name free it
            free(maxHeap->name);
        }
        if(maxHeap->max_list) { // going through every value in the list
            for (int i = 0; i < maxHeap->cur_size; i++) {
                if (maxHeap->max_list[i]) {
                    maxHeap->free_func(maxHeap->max_list[i]);
                    maxHeap->max_list[i] = NULL;
                }
            }
            free(maxHeap->max_list);
        }

        free(maxHeap);
        return success;
    }
    return failure;
}



//The function does max heapify as learnt in lass.
static void max_heapify(element* list,int i, int size,equalFunction sortFunction){
    int idx_left=2*i+1;
    int idx_right=2*i+2;
    int largest_idx;
    if (idx_left<size &&(sortFunction(list[idx_left],list[i])>0)){ // checking if the largest number is in the left
        largest_idx=idx_left;
    }
    else largest_idx=i;
    if (idx_right<size &&(sortFunction(list[idx_right],list[largest_idx])>0)){// checking if the largest number is in the right
        largest_idx=idx_right;
    }
    if(largest_idx!=i){
        element temp=list[i];
        list[i]=list[largest_idx];
        list[largest_idx]=temp;
        max_heapify(list,largest_idx,size,sortFunction);
    }
}
// Wrapper function for max_heapify
static void max_heapify_wrapper(MaxHeap* maxHeap,int i){
    max_heapify(maxHeap->max_list,i,maxHeap->cur_size,maxHeap->sort_func);
}

status insertToHeap(MaxHeap* maxHeap, element elem){
    if (!maxHeap||!elem) return null_parm_provided;
    if (maxHeap->cur_size==maxHeap->capacity) return failure;
    maxHeap->max_list[maxHeap->cur_size] =maxHeap->copy_func(elem); //inserting copy of the element at the end
    maxHeap->cur_size++;

    //max heapify tree from bottom to up
    for (int i=(maxHeap->cur_size/2)-1; i>=0;i--) {
        max_heapify_wrapper(maxHeap,i);
    }

    return success;
}

status printHeap(MaxHeap* maxHeap){
    if(!maxHeap) return null_parm_provided;
    if (maxHeap->cur_size==0){ // if we have no values print not elements.
        printf("%s:\n",maxHeap->name);
        printf("No elements.\n\n");
        return success;
    }
    else{
        MaxHeap* printHeap= copyHeap(maxHeap);
        if (!printHeap) return memory_allocation_fail;

        printf("%s:\n",maxHeap->name);
        for (int i=0;i<maxHeap->cur_size;i++){ //going through every elem from big to small using extract max
            int counting_print=i+1;
            printf("%d. ",counting_print);
            element cur_print= PopMaxHeap(printHeap);
            if(!cur_print) return failure; // if it couldn't pop the heap
            maxHeap->print_func(cur_print);
            maxHeap->free_func(cur_print);
        }
        destroyHeap(printHeap);
        return success;
    }

}

element PopMaxHeap(MaxHeap* maxHeap) {
    if(!maxHeap) return NULL;
    if(maxHeap->cur_size==0) return NULL; //list is empty return null as requested

    element max_element=maxHeap->max_list[0]; //switching between the last and first elements
    maxHeap->max_list[0]=maxHeap->max_list[maxHeap->cur_size-1]; //putting the last elem in the first place so we can max heapify after
    maxHeap->max_list[maxHeap->cur_size-1]=NULL;
    maxHeap->cur_size=maxHeap->cur_size-1;
    max_heapify_wrapper(maxHeap,0);
    return max_element;

}

element TopMaxHeap(MaxHeap* maxHeap){
    if(!maxHeap) return NULL;
    if(maxHeap->cur_size==0) return NULL; //list is empty return null as requested
    return maxHeap->max_list[0];

}

char* getHeapId(MaxHeap* maxHeap){
    if(!maxHeap) return NULL;
    return maxHeap->name;
}

int getHeapCurrentSize(MaxHeap* maxHeap){
    if(!maxHeap) return -1;
    return maxHeap->cur_size;
}

