CC=g++
CFLAGS=

run: main
	./main.exe

main: main.o
	$(CC) main.o -o main.exe

main.o: main.cpp
	$(CC) -c main.cpp

clean:
	rm -f *.o *.exe