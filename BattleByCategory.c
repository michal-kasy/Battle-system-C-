#include "BattleByCategory.h"
#include "LinkedList.h"
#include "MaxHeap.h"

#include <string.h>
#include <stdlib.h>
#include <stdio.h>


typedef int (*CheckFunction)(element,element);


struct battle_s{
    int capacity;
    int numberOfCategories;
    char* catg_string;
    LinkedList* categories_list;
    printFunction print_func;
    getCategoryFunction get_catg;
    getAttackFunction attack_func;

};

 //The function compare two heaps
static int cat_compare_func(element elem1,element elem2) {
    MaxHeap* heap1=(MaxHeap*)elem1;
    MaxHeap* heap2=(MaxHeap*)elem2;
    return (strcmp(getHeapId(heap1),getHeapId(heap2)));
}
//The function checks if element is fitting with the key received, in this case if its the same string.
static int cat_check_func(element elem, element key) {
    MaxHeap* heap=(MaxHeap*)elem;
    char* key1=(char*)key;
    return (strcmp(getHeapId(heap),key1));
}
//The function is a wrapper for a free function for heap.
static status free_heap_wrapper(element  elem){
    MaxHeap* heap=(MaxHeap*)elem;
    return destroyHeap(heap);

}
//The function is a wrapper for a print function for heap.
static status print_Heap_wrapper(element elem){
    MaxHeap* heap=(MaxHeap*)elem;
    return printHeap(heap);
}
//The function is a wrapper for a copy function for heap.
static element copy_Heap_wrapper(element elem){
    MaxHeap* heap=(MaxHeap*)elem;
    return copyHeap(heap);
}

//sort function in max heap here is get attack
static status create_category_list(Battle battle,int capacity,int numberOfCategories,char* categories,equalFunction equalElement,copyFunction copyElement,freeFunction freeElement,printFunction printElement){

    char* categoriesCopy=(char*)malloc(strlen(categories)+1); //not changing the real char*
    if (!categoriesCopy) return memory_allocation_fail;
    strcpy(categoriesCopy, categories);

    char* cat_name=strtok(categoriesCopy,",");
    int i=0;
    while(cat_name&&i<numberOfCategories){

        MaxHeap* temp_node=(MaxHeap*)createHeap(cat_name,capacity,equalElement,printElement,copyElement,freeElement);
        if (!temp_node) {
            free(categoriesCopy);
            return memory_allocation_fail;
        }
        // trying to add a node to the list using the heap we created
        status stat=appendNode(battle->categories_list,temp_node);
        destroyHeap(temp_node); //destroying the temp heap

        if (stat!=success) { // if the memory wasn't allocated correctly return
            free(categoriesCopy);
            return memory_allocation_fail;
        }


        cat_name=strtok(NULL, ",");
        i++;
    }
    free(categoriesCopy);
    return success;

}

Battle createBattleByCategory(int capacity,int numberOfCategories,char* categories,equalFunction equalElement,copyFunction copyElement,freeFunction freeElement,getCategoryFunction getCategory,getAttackFunction getAttack,printFunction printElement){
    if (!capacity||!numberOfCategories||!categories||!equalElement||!copyElement||!freeElement||! getCategory||! getAttack||!printElement) return NULL;
    Battle battle=(Battle)malloc(sizeof(struct battle_s));
    if (!battle) return NULL;
    battle->categories_list=createLinkedList(cat_check_func, free_heap_wrapper, print_Heap_wrapper,cat_compare_func,
                                             copy_Heap_wrapper);
    if (!battle->categories_list){
        free(battle);
        return NULL;
    }
    battle->print_func=printElement;
    battle->get_catg=getCategory;
    battle->attack_func=getAttack;

    status stat= create_category_list(battle,capacity,numberOfCategories,categories,equalElement,copyElement,freeElement,printElement);
    if (stat==memory_allocation_fail) // if it couldn't allocate memory
    {
        free(battle->categories_list);
        free(battle);
        return NULL;
    }
    battle->capacity=capacity;
    battle->numberOfCategories=numberOfCategories;

    char* categoriesCopy=(char*)malloc(strlen(categories)+1); //not changing the real char*
    if (!categoriesCopy) {
        free(battle->categories_list);
        free(battle);
        return NULL;
    }
    strcpy(categoriesCopy, categories);
    battle->catg_string=categoriesCopy;

    return battle;


}


status destroyBattleByCategory(Battle b){
    if(b){
        freeLinkedList(b->categories_list);
        free(b->catg_string);
        free(b);
        return success;
        }
    return failure;
    }


int getNumberOfObjectsInCategory(Battle b,char* category){
    if (!b||!category) return -1;
    MaxHeap* wanted_heap= (MaxHeap*)searchByKeyInList(b->categories_list,category);
    if (!wanted_heap){
        return -1;//if it couldn't find heap
    }
    return getHeapCurrentSize(wanted_heap);

}

status insertObject(Battle b, element elem){
    if (!b||!elem) return null_parm_provided;
    char* wanted_category=(char*)b->get_catg(elem);
    MaxHeap* wanted_heap= (MaxHeap*)searchByKeyInList(b->categories_list,wanted_category);
    if (!wanted_heap){
        return failure;//if it couldn't find heap
    }
    int curr_size=getNumberOfObjectsInCategory(b,wanted_category);
    if (curr_size==b->capacity) {
        return full; // if heap is already full
    }
    else if(curr_size==-1){ //couldn't find heap
        return failure;
    }
    status stat=insertToHeap(wanted_heap,elem);
    return stat;

}


void displayObjectsByCategories(Battle b){
    if (!b) return;
    displayList(b->categories_list);
}

element removeMaxByCategory(Battle b,char* category){
    if (!b||!category) return NULL;
    MaxHeap* wanted_heap= (MaxHeap*)searchByKeyInList(b->categories_list,category);
    if (!wanted_heap){
        return NULL;//if it couldn't find heap
    }
    return (element)PopMaxHeap(wanted_heap);
}


element fight(Battle b,element elem){
    if(!b||!elem) return NULL;
    int max_attack=0; // saving attack as 0 and element as null until we find an opponent
    element max_element=NULL;

    int elem_attack=0; // the provided elem's attack
    int max_diff=0; // the max difference we found between the given element and opponent so far

    char* categoriesCopy=(char*)malloc(strlen(b->catg_string)+1); //not changing the real char*
    if (!categoriesCopy) return NULL;
    strcpy(categoriesCopy, b->catg_string);

    char* cat_name=strtok(categoriesCopy,",");
    int i=0;
    while(cat_name &&i<b->numberOfCategories){
        MaxHeap* cur_heap=(MaxHeap*)searchByKeyInList(b->categories_list,cat_name);
        if (cur_heap) { // if we found the heap (to avoid null cases)
            element cur_max= TopMaxHeap(cur_heap);
            if (cur_max){ // if we have a value in the max of the list (if there are values in the list at all)
                int attackA;
                int attackB;
                int temp_diff= b->attack_func((element)cur_max,elem,&attackA,&attackB);
                if (i==0){ //if it is running for the first time, the max attack and max element is this element
                    max_element=cur_max;
                    max_diff=temp_diff;
                    max_attack=attackA;
                    elem_attack=attackB;
                }
                else{ // if it's not the first category we want to compare it to what is already saved
                    if (temp_diff>max_diff){
                        max_element=cur_max;
                        max_diff=temp_diff;
                        max_attack=attackA;
                        elem_attack=attackB;
                    }
                }
            }
        }
        cat_name=strtok(NULL, ",");
        i++;
    }
    free(categoriesCopy);
    if (!max_element) { // if we didn't find a single opponent
        return NULL;
    }
    //printing like required
    printf("The final battle between:\n");
    b->print_func(elem);
    printf("In this battle his attack is :%d\n\n",elem_attack);
    printf("against ");
    b->print_func(max_element);
    printf("In this battle his attack is :%d\n\n",max_attack);
    if (max_attack>elem_attack){// if we found someone who can win the fight return him
        printf("THE WINNER IS:\n");
        b->print_func(max_element);
        return max_element;
    }
    else if (max_attack==elem_attack){
        printf("IT IS A DRAW.\n");
        return max_element;
    }
    else{
        printf("THE WINNER IS:\n");
        b->print_func(elem);
        return elem;
    }

}
