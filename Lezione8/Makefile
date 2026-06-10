CC = g++
CFLAGS = -O3 --std=c++11
AFLAGS = -larmadillo
all: main.exe
main.exe : metro.o main.o random.o
	$(CC) metro.o random.o main.o -o main.exe $(AFLAGS)
main.o : main.cpp metro.h 
	$(CC) -c main.cpp -o main.o $(CFLAGS)
metro.o : metro.cpp metro.h random.h 
	$(CC) -c metro.cpp -o metro.o $(CFLAGS)
random.o : random.cpp random.h
	$(CC) -c random.cpp -o random.o $(CFLAGS)
clean :
	rm *.o main.exe
remove:
	rm *.dat*

	