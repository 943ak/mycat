CC = gcc
CFLAGS = -Wall -Wextra -Werror
TARGET = mycat

all: $(TARGET)

$(TARGET): src/mycat.c
	$(CC) $(CFLAGS) src/mycat.c -o $(TARGET)

install:
	cp $(TARGET) /usr/local/bin/
	cp man/mycat.1 /usr/local/share/man/man1/
	mandb

clean:
	rm -f $(TARGET)

.PHONY: all install clean
