#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Defs.h"
#include "Pokemon.h"
#include "BattleByCategory.h"

static struct pok_type** Types_lst=NULL;
static Battle poks_battle;
static int capacity_main;
static int num_of_types;
typedef struct Pokemon Pokemon;

// those are wrapper functions to fit around element, using the functions of pokemon:
//wrapper function for pokemon's type name
static char* getCategory(element elem) {
    struct Pokemon* pok=(Pokemon*)elem;
    return getCategory_pokemon(pok);
}
//wrapper function for pokemon's print
static status print_pok_wrapper(element elem){
    struct Pokemon* pok=(Pokemon*)elem;
    return print_pok(pok);
}
//wrapper function for pokemon's free
static status free_pok_wrapper(element elem){
    struct Pokemon* pok=(Pokemon*)elem;
    return free_pokemon(pok);
}
// wrapper function for pokemon's equal
static int equalFunc_pok(element elem1,element elem2){
    struct Pokemon* pok1=(Pokemon*)elem1;
    struct Pokemon* pok2=(Pokemon*)elem2;
    return equal_pokemon(pok1,pok2);
}
//wrapper function for pokemon's copy
static element copyElement_pok(element elem){
    struct Pokemon* original_pok=(Pokemon*)elem;
    return (element)copy_pokemon(original_pok);

}

//wrapper function for pokemon's get attack
static int getAttack_fight(element source,element against,int* attackFirst,int* attackSecond){
    struct Pokemon* A=(Pokemon*) source;
    struct Pokemon* B=(Pokemon*) against;
    return getAttack_pokemons(A,B,attackFirst,attackSecond);
}

//the function "loads" a line into the buffer
static int read_line(FILE* reader,char* buffer, int size){
    if (!fgets(buffer, size, reader)){// if we cant read any more line return failure
        return failure; //1
    }
    return success; //0

}
//the function reads the types from the file and creates them
static int read_type(FILE* reader,char* buffer, int size, int capacity){
    Types_lst=(struct pok_type**)malloc(sizeof(struct pok_type*)*num_of_types);
    if (Types_lst==NULL){
        return memory_allocation_fail; //failed to allocate memory
    }
    for (int i=0;i<num_of_types;i++){ //initializing every pointer in types list to null
        Types_lst[i] = NULL;
    }

    while (read_line(reader,buffer,size)==success){
        buffer[strcspn(buffer," \r\n")] ='\0';
        char *trimmed = buffer;
        while (*trimmed ==' '||*trimmed=='\t')
            trimmed++;
        if (*trimmed =='\0') continue;

        if (strcmp(buffer, "Types") ==0) { // if we reached the line "Types"
            break;
        }
    }
    if (read_line(reader, buffer, size) == failure) return failure; //reading the next line
    buffer[strcspn(buffer, " \r\n")] = '\0';
    poks_battle= createBattleByCategory(capacity,num_of_types,buffer, equalFunc_pok, copyElement_pok,
                                        free_pok_wrapper, getCategory, getAttack_fight, print_pok_wrapper );
    if (!poks_battle) return memory_allocation_fail; // if there is any fail in allocating memory return it
    char* token=strtok(buffer, ",");

    for (int i=0;i<num_of_types;i++){
        token[strcspn(token," \t\r\n")]='\0';
        Types_lst[i] = create_type(token);
        if (Types_lst[i]==NULL){
            for (int j=0;j<i;j++) free_type(Types_lst[j]);// freeing memory so it doesn't leak
            free(Types_lst);
            return failure; //failed to allocate memory
        }
        token=strtok(NULL, ",");// going to the next type
    }
    return success;
}
//the function searches in type_lst for wanted type
static struct pok_type* find_pok_type(char* name){
    for (int i=0; i<num_of_types;i++) {
        if (Types_lst[i]&& Types_lst[i]->name&&strcmp(Types_lst[i]->name, name)==0) return Types_lst[i];
    }
    return NULL;
}

// helper functions to convert string into a double and string into int
static double str_to_double(char* str){
    if (!str) return -1;
    char* final;
    double result=strtod(str,&final);
    if (*final==*str) return -1;
    return result;
}
static int str_to_int(char* str){
    if (!str) return -1;
    char* final;
    int result=strtol(str,&final,10);
    if (*final==*str) return -1;
    return result;
}
//the function reads the effective on me and agaisnt other from the file and creates the lists
static int read_effective(FILE* reader,char* buffer, int size){

    while (read_line(reader,buffer,size)==success){
        buffer[strcspn(buffer, "\r\n")] ='\0';
        if (strcmp(buffer,"Pokemons")==0) { // if we reached the line "Pokemons" we need to stop the function
            return success;
        }
        buffer[strcspn(buffer, "\r\n")] ='\0';
        char *trimmed=buffer;
        while (*trimmed==' '||*trimmed =='\t')
            trimmed++;
        if (*trimmed=='\0') continue; //skipping empty lines

        char* type_name=strtok(trimmed," "); //find the type name
        struct pok_type* cur_type= find_pok_type(type_name);

        if (cur_type==NULL) return failure; // if we don't have the type in our list
        char* category=strtok(NULL, ":");

        char* other_type_name=strtok(NULL, ",");
        if (other_type_name==NULL) break;
        other_type_name[strcspn(other_type_name," \n\t\r")]='\0';
        struct pok_type* other_type= find_pok_type(other_type_name);
        if (other_type==NULL) return failure; // if we don't have the type in our list

        while (1) {
            if (strcmp(category, "effective-against-me")==0) { // checking if the category is effective against me
                status stat= add_agaisnt_me(cur_type,other_type); // if there were a fail in allocation memory return it
                if (stat==memory_allocation_fail) return memory_allocation_fail;
            }
            else{
                status stat=add_agaisnt_others(cur_type,other_type);// if there were a fail in allocation memory return it
                if (stat==memory_allocation_fail) return memory_allocation_fail;

            }

            other_type_name=strtok(NULL, ",");
            if (other_type_name==NULL) break; // if we finished with the line

            other_type_name[strcspn(other_type_name," \n\t\r")]='\0';
            other_type= find_pok_type(other_type_name);
            if (other_type==NULL) return failure; // if we don't have the type in our list

        }
    }
    return success;
}

//the function reads the pokemons from the file and creates them
static int read_pokemons(FILE* reader,char* buffer, int size){
    while(read_line(reader, buffer, size)==success){
        buffer[strcspn(buffer, "\r\n")] ='\0';

        if (strlen(buffer) == 0)
            break;

        char* name=strtok(buffer,",");
        char* species=strtok(NULL,",");
        double height=str_to_double(strtok(NULL,","));
        double weight=str_to_double(strtok(NULL,","));
        int attack=str_to_int(strtok(NULL,","));
        if (height==-1||weight==-1||attack==-1){ // if one of them didnt succeed
            return failure;
        }
        char* type_name = strtok(NULL, ",");
        type_name[strcspn(type_name," \n\t\r")]='\0';
        struct pok_type* type= find_pok_type(type_name);

        struct Pokemon* cur_pok=create_pokemon(name,species,height,weight,attack,type); // creating pokemon using the info from the file
        if (!cur_pok) return memory_allocation_fail; // if it couldn't create a pok return fail
        int stat= insertObject(poks_battle,(element)cur_pok);
        if (stat!=success) {
            free_pokemon(cur_pok);
            return stat; // if there was a fail in adding the pokemon return it.
        }
        type->count++;
        free_pokemon(cur_pok);

    }
    return success;
}

//this function is used to print the menu
static char* print_menu(char* user_choice){
    printf("Please choose one of the following numbers:\n"
           "1 : Print all Pokemons by types\n"
           "2 : Print all Pokemons types\n"
           "3 : Insert Pokemon to battles training camp\n"
           "4 : Remove strongest Pokemon by type\n"
           "5 : Fight\n"
           "6 : Exit\n");
    scanf("%s",user_choice);
    return user_choice;

}
//this function is used to print every pokemon
static int print_all_pok(){
    displayObjectsByCategories(poks_battle);
    return success;
}

//the function prints every pokemon in types_lst
static status print_all_types(){
    for (int i=0;i<num_of_types;i++){
        if(print_type(Types_lst[i])==failure) return failure;//if we couldn't print a type return failure
    }
    return success;
}
// this function is used to free everything
static void free_everything(){
    for (int i=0; i<num_of_types;i++) {
        free_type(Types_lst[i]); //freeing every type in the list
    }
    free(Types_lst);
    destroyBattleByCategory(poks_battle);

}
// this function is used when there is a memory fail in the main
static void mem_fail_main(){
    free_everything();
    printf("No memory available.\n");

}
//the function helps to create a pokemon for main usage.
static Pokemon* create_pok_main(indicator_insert_remove ind,int* stat){
    *stat=success;
    char buffer[300];
    printf("Please enter Pokemon type name:\n");
    scanf("%s",buffer);
    struct pok_type* type= find_pok_type(buffer);
    if (!type) {
        printf("Type name doesn't exist.\n");
        *stat=failure;
        return NULL; // just fail
    }
    if (ind==insert){// if we want to insert a new pokemon check if its type is full
        if (type->count==capacity_main){
            printf("Type at full capacity.\n");
            *stat=full;
            return NULL;
        }
    }

    printf("Please enter Pokemon name:\n");
    scanf("%s",buffer);
    char name[300];//copying it into a new string
    strcpy(name, buffer);

    printf("Please enter Pokemon species:\n");
    scanf("%s",buffer);
    char species[300]; //copying it into a new string
    strcpy(species, buffer);

    printf("Please enter Pokemon height:\n");
    scanf("%s",buffer);
    double height=str_to_double(buffer);

    printf("Please enter Pokemon weight:\n");
    scanf("%s",buffer);
    double weight=str_to_double(buffer);

    printf("Please enter Pokemon attack:\n");
    scanf("%s",buffer);
    int attack=str_to_int(buffer);

    if (height==-1||weight==-1||attack==-1){ // if one of them didnt succeed
        *stat=failure;
        return NULL; //couldn't convert one of them
    }

    struct Pokemon* cur_pok=create_pokemon(name,species,height,weight,attack,type);

    if (!cur_pok) {// if it couldn't allocate memory
        *stat=memory_allocation_fail;
        mem_fail_main();
        return NULL; //memory fail
    }

    return cur_pok;
}
// the function is used to insert into battle
static status insert_to_battle(){
    int stat_create_pok;
    struct Pokemon* pok=create_pok_main(insert,&stat_create_pok);
    if (!pok) {
        return stat_create_pok;
    }
    int stat= insertObject(poks_battle,(element)pok); // adding pokemon to battle
    if (stat!=success) { // if it wasn't successful for any reason
        free_pokemon(pok);
        if (stat==full) { // if the status is full it means the type is at full capacity
            printf("Type at full capacity.\n");
            return full;
        }
        return failure;
    }
    printf("The Pokemon was successfully added.\n");
    print_pok(pok);
    pok->type->count++;
    free_pokemon(pok);
    return success;
}
// the function is used to remove strongest pokemon in a type
static void remove_strongest_in_type(){
    char buffer[300];
    printf("Please enter type name:\n");
    scanf("%s",buffer);
    struct pok_type* type= find_pok_type(buffer);
    if (!type) {
        printf("Type name doesn't exist.\n");
        return;
    }
    if (type->count==0){
        printf("There is no Pokemon to remove.\n");
        return;
    }
    Pokemon* pok= removeMaxByCategory(poks_battle,type->name);
    if (!pok) return;

    printf("The strongest Pokemon was removed:\n");
    print_pok(pok);
    type->count--;
    free_pokemon(pok); // freeing the copy we received
}
// this function is used to do the fight in the battle
static status fight_main(){
    int stat_create_pok;
    struct Pokemon* pok=create_pok_main(none,&stat_create_pok);
    if (!pok) {
        return stat_create_pok;
    }
    printf("You choose to fight with:\n");
    print_pok(pok);
    if(fight(poks_battle,(element)pok)==NULL){ // if there came no element back and just null means it couldn't fight agaisnt any one
        printf("There are no Pokemons to fight against you.\n");
        free_pokemon(pok);

        return success;
    }
    free_pokemon(pok);
    return success;
}

int main(int argc, char* argv[]) {
    num_of_types =str_to_int(argv[1]);
    capacity_main =str_to_int(argv[2]);
    if (num_of_types==-1||capacity_main==-1){ // if one of the convertion failed
        return failure;
    }
    char *filepath = argv[3];
    FILE *reader = fopen(filepath, "r");

    char buffer[300];
    int type_indicator = read_type(reader, buffer, 300, capacity_main);

    int effective_indicator = read_effective(reader, buffer, 300);

    int pokemons_indicator = read_pokemons(reader, buffer, 300);

    if (type_indicator!=success||effective_indicator!=success||pokemons_indicator!=success) {
        if (type_indicator==memory_allocation_fail || effective_indicator==memory_allocation_fail||pokemons_indicator==memory_allocation_fail){
            mem_fail_main();
            fclose(reader);
            return failure;
        }
        free_everything();
        fclose(reader);
        return failure; //if one of them didn't work return fail.
    }

    fclose(reader); //if everything passed close the reader
    char user_choice_char[300];
    int choice_num;
    status stat;
    while (true) {
        choice_num = str_to_int(print_menu(user_choice_char));
        switch (choice_num) {
            case 1:
                print_all_pok();
                break;
            case 2:
                print_all_types();
                break;
            case 3:
                stat=insert_to_battle();
                if (stat==memory_allocation_fail) return failure;
                break;
            case 4:
                remove_strongest_in_type();
                break;
            case 5:
                stat=fight_main();
                if (stat==memory_allocation_fail) return failure;
                break;
            case 6:
                free_everything();
                printf("All the memory cleaned and the program is safely closed.\n");
                return success;
            default:
                printf("Please choose a valid number.\n");
                break;
        }
    }
}