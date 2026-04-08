CFLAGS = -Wall -Werror -std=c99 -fsanitize=address
CC = gcc

mysh: mysh.o lib.o lib2.o
	$(CC) $(CFLAGS) $^ -o $@

test_basic: test_basic.o lib.o lib2.o
	$(CC) $(CFLAGS) $^ -o $@

test_redirections: test_redirections.o lib.o lib2.o 
	$(CC) $(CFLAGS) $^ -o $@

test_pipes: test_pipes.o lib.o lib2.o 
	$(CC) $(CFLAGS) $^ -o $@

mysh.o: mysh.c lib.h lib2.h
	$(CC) $(CFLAGS) -c $< -o $@

lib.o: lib.c lib.h
	$(CC) $(CFLAGS) -c $< -o $@

lib2.o: lib2.c lib2.h lib.h
	$(CC) $(CFLAGS) -c $< -o $@

test_basic.o: test_basic.c lib2.h lib.h
	$(CC) $(CFLAGS) -c $< -o $@

test_redirections.o: test_redirections.c lib2.h lib.h
	$(CC) $(CFLAGS) -c $< -o $@

test_pipes.o: test_pipes.c lib2.h lib.h
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f *.o mysh 

.PHONY: clean