CC = gcc
CFLAGS = -Wall
TARGET = calc

$(TARGET): main.o calc.o
	$(CC) main.o calc.o -o $(TARGET) -lm

main.o: main.c calc.h
	$(CC) $(CFLAGS) -c main.c

calc.o: calc.c calc.h
	$(CC) $(CFLAGS) -c calc.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o

.PHONY: run clean