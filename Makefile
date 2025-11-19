OBJS	= main.o memory.o task1.o task2.o task3.o task4.o
SOURCE	= main.c memory.c task1.c task2.c task3.c task4.c
HEADER	= sateliti.h
OUT	= tema2
FLAGS	= -g -c -Wall
LFLAGS	= 
CC	= gcc

build: tema2

tema2: $(OBJS)
	$(CC) -g $(OBJS) -o $(OUT) $(LFLAGS)

main.o: main.c
	$(CC) $(FLAGS) main.c 

memory.o: memory.c
	$(CC) $(FLAGS) memory.c

task1.o: task1.c
	$(CC) $(FLAGS) task1.c 

task2.o: task2.c
	$(CC) $(FLAGS) task2.c

task3.o: task3.c
	$(CC) $(FLAGS) task3.c

task4.o: task4.c
	$(CC) $(FLAGS) task4.c

run: build
	./$(OUT)

clean:
	rm -f $(OBJS) $(OUT)
