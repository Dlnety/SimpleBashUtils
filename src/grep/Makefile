CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror

TARGET = bash_grep
SOURCE = bash_grep.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)

rebuild: clean all