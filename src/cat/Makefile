CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGET = s21_cat
SRC = s21_cat.c

all: s21_cat

s21_cat: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all