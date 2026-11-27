CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = banking
SOURCES = main.c input.c accounts.c transactions.c storage.c

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o
