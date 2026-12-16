CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGET = bash_cat
SRC = bash_cat.c

all: bash_cat

bash_cat: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all