#ifndef Pokemon_h//;
#define Pokemon_h//;

struct pok_type {
    char *name;
    int count;
    struct pok_type **effective_against_me;
    struct pok_type **effective_against_others;
    int count_against_me;
    int count_against_others;
};

struct bio_info{
    double height;
    double weight;
    int attack;
} ;

struct Pokemon {
    char* name;
    char* species;
    struct bio_info* bio_info;
    struct pok_type* type;
};

/**
 *the function creates type
 * @param name the type's name
 * @return a pointer to pok_type if creation was successful, if not returns null
 */
struct pok_type* create_type(char* name);

/**
 * the function creates bio_info
 * @param height the pokemon's height
 * @param weight the pokemon's weight
 * @param attack the pokemon's attack
 * @return  NULL if there has been error or a pointer to bio_info if building was successful.
 */
struct bio_info* create_bioinfo(double height,double weight,int attack);

/**
 * the function creates pokemon
 * @param name  the pokemon's name
 * @param species the pokemon's species
 * @param height the pokemon's height
 * @param weight the pokemon's weight
 * @param attack the pokemon's attack
 * @param type the pokemon's type
 * @return NULL if there has been error or a pointer to pokemon if building was successful.
 */
struct Pokemon* create_pokemon(char* name,char* species,double height,double weight,int attack,struct pok_type* type);

/**
 * the function adds pokemon type B to effective agaisnt me list of type's A.
 * @param A - a pointer to pokemon type A,the main pokemon we want to add to its list
 * @param B -a pointer to pokemon type B, the pokemon we want to add to the list
 * @return status, success if was successful and memory_allocation_fail if failed to allocate memory
 */
status add_agaisnt_me(struct pok_type* A, struct pok_type* B);

/**
 * the function adds pokemon type B to effective agaisnt others list of type's A.
 * @param A - a pointer to pokemon type A,the main pokemon we want to add to its list
 * @param B -a pointer to pokemon type B, the pokemon we want to add to the list
 * @return status, success if was successful and memory_allocation_fail if failed to allocate memory
 */
status add_agaisnt_others(struct pok_type* A, struct pok_type* B);

/**
 * the function removes pokemon type B from effective agaisnt me list of type's A.
 * @param A - a pointer to pokemon type A,the main pokemon we want to remove from its list
 * @param B -a pointer to pokemon type B, the pokemon we want get removed from the list
 * @return status, success if was successful and memory_allocation_fail if failed to allocate memory
 */
status remove_agaisnt_me(struct pok_type* A, struct pok_type* B);

/**
 * the function removes pokemon type B from effective agaisnt other list of type's A.
 * @param A - a pointer to pokemon type A,the main pokemon we want to remove from its list
 * @param B -a pointer to pokemon type B, the pokemon we want get removed from the list
 * @return status, success if was successful and memory_allocation_fail if failed to allocate memory
 */
status remove_agaisnt_others(struct pok_type* A, struct pok_type* B);

/**
 * the function receives a pokemon and prints its info as requested
 * @param p - pointer to pokemon
 * @return returns an int, success or failure.
 */
status print_pok(struct Pokemon* p);

/**
 * the function receives a pokemon type and prints its type info as requested
 * @param t -pointer to type
 * @return returns an int, success or failure.
 */
status print_type(struct pok_type* t);

/**
 * the function deletes every memory held by the pokemon
 * @param p - pointer to pokemon
 */
status free_pokemon(struct Pokemon* p);

/**
 * the function deletes every memory held by the bio info
 * @param b - pointer to bioinfo
 */
status free_bioinfo(struct bio_info* b);

/**
 * the function deletes every memory held by the type
 * @param t - pointer to type
 */
status free_type(struct pok_type* t);

/**
 * The function returns if two pokemons are equal, based on their attack power.
 * @param pok1 - pointer to pokemon
 * @param pok2 - pointer to pokemon
 * @return -1 if the first pokemon has the bigger attack, 0 if they are equal and 1 if pokemon 2 is bigger, or -2 if one of the pointers is null.
 */
int equal_pokemon(struct Pokemon* pok1,struct Pokemon* pok2);

/**
 * The function copies a pokemon.
 * @param original_pok - pointer to pokemon
 * @return a pointer to a new copied pokemon.
 */
struct Pokemon* copy_pokemon(struct Pokemon* original_pok);

/**
 * The function calculates the pokemon's power attack given each other as an opponent.
 * @param A - pointer to pokemon
 * @param B - pointer to pokemon
 * @param attackFirst - pointer to int, the first pokemon's attack power
 * @param attackSecond - pointer to int, the second pokemon's attack power
 * @return int, which is the reduction of attack 2 from attack 1. meaning attack1-attack2.
 */
int getAttack_pokemons(struct Pokemon* A,struct Pokemon* B,int* attackFirst,int* attackSecond);

/**
 * The function returns the pokemon's type name
 * @param pok - pointer to pokemon
 * @return The function returns the pokemon's type name, or null if the pointer is null.
 */
char* getCategory_pokemon(struct Pokemon* pok);
#endif