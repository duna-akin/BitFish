fish_game: src/main.c src/game.c src/bit_manip.c src/file.c
	gcc -c src/main.c -o main.o
	gcc -c src/game.c -o game.o
	gcc -c src/bit_manip.c -o src/bit_manip.o
	gcc -c src/file.c -o src/file.o
	gcc -o fish_game main.o game.o bit_manip.o file.o

test_bit: tests/test_bit.c src/bit_manip.c src/bit_manip.h
	gcc -c tests/test_bit.c -o test_bit.o
	gcc -c src/bit_manip.c -o bit_manip.o
	gcc -o test_bit test_bit.o bit_manip.o	

test_game: tests/test_game.c src/bit_manip.c src/bit_manip.h src/game.c src/game.h
	gcc -c tests/test_game.c -o test_game.o
	gcc -c src/bit_manip.c -o bit_manip.o
	gcc -c src/game.c -o game.o
	gcc -o test_game test_game.o bit_manip.o game.o
	
clean:
	rm -f fish_game test_bit test_game
	rm -f *.o *~
	rm -f src/*.o