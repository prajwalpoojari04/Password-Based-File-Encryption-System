CC = gcc

CFLAGS = -Wall

all:
	$(CC) $(CFLAGS) src/main.c src/encrypt.c src/decrypt.c src/logger.c src/utility.c src/hash.c -o encryption_system -lcrypto

run:
	./encryption_system

clean:
	rm -f encryption_system