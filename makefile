mainLife : mainLife.o life.o
	cc -o mainLife out/mainLife.o out/life.o

life.o : src/life.c src/life.h
	cc -c src/life.c -o out/life.o

mainLife.o : src/mainLife.c src/life.h
	cc -c src/mainLife.c -o out/mainLife.o

clean :
	rm out/*.o
	rm mainLife
