CC = g++
CFLAGS = -Wall -O3 --std=c++11

main.exe : main.o random.o random_walk.o
	$(CC) random.o main.o random_walk.o -o main.exe
main.o : main.cpp
	$(CC) -c main.cpp -o main.o $(CFLAGS)
random_walk.o : random_walk.cpp random.h random_walk.h
	$(CC) -c random_walk.cpp -o random_walk.o $(CFLAGS)
random.o : random.cpp random.h
	$(CC) -c random.cpp -o random.o $(CFLAGS)
clean :
	rm *.o main.exe seed.out
