PokemonsBattles:BattleByCategory.o LinkedList.o MaxHeap.o Pokemon.o PokemonsBattleCenter.o
	gcc BattleByCategory.o LinkedList.o MaxHeap.o Pokemon.o PokemonsBattleCenter.o  -o PokemonsBattles
	
BattleByCategory.o:BattleByCategory.c BattleByCategory.h LinkedList.h MaxHeap.h Defs.h
	gcc -c BattleByCategory.c
	
LinkedList.o:LinkedList.c LinkedList.h Defs.h
	gcc -c LinkedList.c
	
MaxHeap.o:MaxHeap.c MaxHeap.h Defs.h
	gcc -c MaxHeap.c
	
Pokemon.o:Pokemon.c Pokemon.h Defs.h
	gcc -c Pokemon.c

PokemonsBattleCenter.o: PokemonsBattleCenter.c MaxHeap.h Pokemon.h LinkedList.h BattleByCategory.h Defs.h
	gcc -c PokemonsBattleCenter.c
	
clean:
	rm BattleByCategory.o LinkedList.o MaxHeap.o Pokemon.o PokemonsBattleCenter.o PokemonsBattles