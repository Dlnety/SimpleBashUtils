CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror

TARGET = s21_grep
SOURCE = s21_grep.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all