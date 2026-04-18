#include <stdio.h>
#include <malloc.h>
#include <string.h>

#include "Defs.h"
#include "Pokemon.h"



struct pok_type* create_type(char* name){
    struct pok_type* t;
    t=(struct pok_type*)malloc(sizeof(struct pok_type));
    if (!t){
        free(t);
        return NULL; //couldn't find memory
    }

    t->name=(char*) malloc(strlen(name)+1);
    if (t->name==NULL) {// couldn't allocate memory for name
        return NULL;
    }
    strcpy(t->name,name);
    t->count=0;

    t->effective_against_me=NULL;  //making it empty lists
    t->effective_against_others=NULL;

    t->count_against_me=0;
    t->count_against_others=0;

    return t;
}

struct bio_info* create_bioinfo(double height,double weight,int attack){
    struct bio_info* bioinfo;
    bioinfo=(struct bio_info*) malloc(sizeof(struct bio_info));
    if (!bioinfo) {
        return NULL; // if it couldn't allocate memory
    }

    bioinfo->height=height;
    bioinfo->weight=weight;
    bioinfo->attack=attack;

    return bioinfo;
}

struct Pokemon* create_pokemon(char* name,char* species,double height,double weight,int attack,struct pok_type* type){
    if (!name||!species||!type) return NULL;
    struct Pokemon* p;
    p=(struct Pokemon*) malloc(sizeof(struct Pokemon));
    if (!p) {
        return NULL;//if it couldn't allocate memory
    }

    p->name= (char*)malloc(strlen(name)+1);
    if (!p->name) {
        free(p);
        return NULL;
    }
    strcpy(p->name,name);

    p->species= (char*)malloc(strlen(species)+1);
    if (!p->species){
        free(p->name);
        free(p);
        return NULL;
    }
    strcpy(p->species,species);

    p->bio_info=create_bioinfo(height,weight,attack);
    if (!p->bio_info) {
        free(p->name);
        free(p->species);
        free(p);
        return NULL;
    }

    p->type=type;


    return p;
}

status add_agaisnt_me(struct pok_type* A, struct pok_type* B){
    if (!A||!B){ // checking if either of the pointers is null, if yes exit with error code
        return null_parm_provided;
    }
    int count=(A->count_against_me);
    struct pok_type** tmp=realloc(A->effective_against_me,(count+1)*sizeof(struct pok_type*));

    if (tmp==NULL) {
        return memory_allocation_fail;// if failed to allocate memory return memory fail
    }
    A->effective_against_me=tmp;
    A->effective_against_me[count]=B;
    A->count_against_me=count+1;
    return success;

}

status add_agaisnt_others(struct pok_type* A, struct pok_type* B){
    if (!A||!B){ // checking if either of the pointers is null, if yes exit with error code
        return null_parm_provided;
    }
    int count=(A->count_against_others);
    struct pok_type** tmp=realloc(A->effective_against_others,(count+1)*sizeof(struct pok_type*));
    if (!tmp) {

        return memory_allocation_fail;// if failed to allocate memory return memory fail
    }
    A->effective_against_others=tmp;
    A->effective_against_others[count]=B;
    A->count_against_others=count+1;
    return success;

}

status remove_agaisnt_me(struct pok_type* A, struct pok_type* B){
    if (!A||!B){ // checking if either of the pointers is null, if yes exit with error code
        return null_parm_provided;
    }
    int count=(A->count_against_me);
    if (A->count_against_me == 0) // if there is nothing lef to remove return success
        return success;

    int found_index=-1;
    for(int i=0;i<count;i++){
        if (A->effective_against_me[i]==B){ // checking if we found the type, if yes switch it to last player
            found_index=i;
            break;
        }
    }

    for (int i=found_index;i<count-1;i++){
        A->effective_against_me[i] = A->effective_against_me[i+1]; //move every type pointer left
    }

    if (A->count_against_me==1) { // if we only have 1 type left in the list and need to remove it
        free(A->effective_against_me);
        A->effective_against_me =NULL;
        A->count_against_me=0;
        return success;
    }

    struct pok_type** tmp=realloc(A->effective_against_me,(count-1)*sizeof(struct pok_type*));
    if (tmp==NULL) {
        return memory_allocation_fail;// if failed to allocate memory return memory fail
    }
    A->effective_against_me=tmp;
    A->count_against_me=count-1;
    return success;

}

status remove_agaisnt_others(struct pok_type* A, struct pok_type* B){
    if (!A||!B){ // checking if either of the pointers is null, if yes exit with error code
       return null_parm_provided;
    }
    int count=(A->count_against_others);
    int found_index=0;
    for(int i=0;i<count;i++){
        if (A->effective_against_others[i]==B){ // checking if we found the type, if yes switch it to last player
            found_index=i;
            break;
        }
    }

    for (int i=found_index; i<count-1;i++) {
        A->effective_against_others[i] = A->effective_against_others[i+1]; //move every type left
    }
    if (A->count_against_others==1) { // if we only have 1 type left in the list and need to remove it
        free(A->effective_against_others);
        A->effective_against_others =NULL;
        A->count_against_others=0;
        return success;
    }
    struct pok_type** tmp=realloc(A->effective_against_others,(count-1)*sizeof(struct pok_type*));
    if (tmp==NULL) {
        return memory_allocation_fail;// if failed to allocate memory return memory fail
    }
    A->effective_against_others=tmp;
    A->count_against_others=count-1;
    return success;

}


status print_pok(struct Pokemon* p){
    if(!p) return null_parm_provided;
    int indicator= printf("%s :\n", p->name);
    if (indicator<0){
        return failure;
    }
    indicator= printf("%s, %s Type.\n",p->species, p->type->name);
    if (indicator<0){
        return failure;
    }
    indicator=printf("Height: %.2f m    Weight: %.2f kg    Attack: %d\n\n", p->bio_info->height,p->bio_info->weight,p->bio_info->attack);
    if (indicator<0){
        return failure;
    }
    return success;
}


status print_type(struct pok_type* t){
    if(!t) return null_parm_provided;
    int indicator= printf("Type %s -- %d pokemons\n",t->name,t->count);
    if (indicator<0){
        return failure;
    }

    //printing the array of effective against me
    int count=t->count_against_me;
    if (count!=0) {
        indicator= printf("\tThese types are super-effective against %s:",t->name);
        if (indicator<0){
            return failure;
        }
        for (int i=0;i<count;i++) {
            indicator = printf("%s", t->effective_against_me[i]->name);
            if (indicator <0) {
                return failure;
            }
            if (i <count-1) printf(" ,");
        }
        printf("\n");
    }
    //printing the array of effective against others
    count=t->count_against_others;

    if (count!=0) {
        indicator= printf("\t%s moves are super-effective against:",t->name);
        if (indicator<0){
            return failure;
        }
        for (int i = 0; i < count; i++) {
            indicator = printf("%s", t->effective_against_others[i]->name);
            if (indicator < 0) {
                return failure;
            }
            if (i <count-1) printf(" ,");
        }
        printf("\n\n");

    }
    if (t->count_against_me==0 && t->count_against_others==0) printf("\n"); // if we don't have any skip a line

    return success;
}

//functions to free up the memory

status free_pokemon(struct Pokemon* p){
    if (!p) return null_parm_provided;
    free (p->name);
    free(p->species);
    if(free_bioinfo(p->bio_info)==null_parm_provided) return failure;
    free(p);
    return success;

}

status free_bioinfo(struct bio_info* b){
    if (!b) return null_parm_provided;
    free(b);
    return success;
}

status free_type(struct pok_type* t){
    if (!t) return null_parm_provided;
    free (t->name);
    if (t->effective_against_me){ // checking if the pointer is null, if not free up its space
        free(t->effective_against_me);
    }
    if (t->effective_against_others){
        free(t->effective_against_others);
    }
    free(t);
    return success;
}

int equal_pokemon(struct Pokemon* pok1,struct Pokemon* pok2){
    if (!pok1||!pok2) return -2;
    if (pok1->bio_info->attack==pok2->bio_info->attack){
        return 0;
    }
    else if (pok1->bio_info->attack>pok2->bio_info->attack){
        return 1;
    }
    else{
        return -1;
    }
}

struct Pokemon* copy_pokemon(struct Pokemon* original_pok){
    if (!original_pok) return NULL;
    struct Pokemon* new_pok= create_pokemon(original_pok->name,original_pok->species,original_pok->bio_info->height,original_pok->bio_info->weight,original_pok->bio_info->attack,original_pok->type);
//    if (!new_pok) return NULL;
    return new_pok;
}
//the function checks if a pokemon type is in the wanted list
static int check_if_in_array(struct pok_type* type,char* name, int indicator){
    if(indicator==me){
        for (int i=0; i<type->count_against_me;i++) {
            if (strcmp(type->effective_against_me[i]->name, name) == 0) return 1;// we have it in our array
        }
        return 0;    // we don't have it in the array
    }
    else {
        for (int i=0; i<type->count_against_others;i++) {
            if (strcmp(type->effective_against_others[i]->name, name) == 0) return 1;// we have it in our array
        }
        return 0;    // we don't have it in the array
    }

}

// helper function to get attack
static int getattack_pokemon(struct Pokemon* A,struct Pokemon* B){
    int temp_attack=A->bio_info->attack;

    int indicator= check_if_in_array(A->type,B->type->name,me); // if we have the other pokemons in the effective against me list
    if (indicator==1){
        temp_attack=temp_attack-10;

    }
    else{ // if we dont have it in our list check if B has type A in effective agaisnt others
        indicator= check_if_in_array(B->type,A->type->name,other);
        if (indicator==1){ // if it is in the list
            temp_attack=temp_attack-10;

        }
    }
    if (temp_attack<0) temp_attack=0; // if its below 0 set to 0
    return temp_attack;
}

//pok A fights agaisnt pok B (given pokemon B what is A's attack power)
int getAttack_pokemons(struct Pokemon* A,struct Pokemon* B,int* attackFirst,int* attackSecond) {
    *attackFirst=getattack_pokemon(A, B);
    *attackSecond=getattack_pokemon(B, A);

    return *attackFirst-*attackSecond;
}

char* getCategory_pokemon(struct Pokemon* pok){
    if (!pok) return NULL;
    return pok->type->name;
}