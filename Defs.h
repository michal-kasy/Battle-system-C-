#ifndef defs_h//;
#define defs_h//;
typedef enum e_bool {false, true } bool ;
typedef enum e_status { success, failure, memory_allocation_fail,null_parm_provided,full } status ;
typedef enum me_other{me, other} indicator_effective_me_other_list;
typedef enum insert_remove{insert,none} indicator_insert_remove; // none means neither add to list or remove, just create a pokemon temporarily


typedef void * element ;
typedef element(*copyFunction) (element) ;
typedef status(*freeFunction) (element) ;
typedef status(*printFunction) (element) ;

/* equalFunction :Compares two elements:
* returns : 1 if first > second,
* 0 if they are equal,
* -1 if first < second. */
typedef int(*equalFunction) (element, element);
typedef char*(*getCategoryFunction)(element);

/* getAttackFunction :Calculates the attack of both elements.
* Returns (attackFirst - attackSecond) and stores each attack value in the
given pointers. */
typedef int(*getAttackFunction)(element firstElem ,element secondElem ,int* attackFirst,int* attackSecond);
#endif