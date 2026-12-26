CC = gcc
CFLAGS = -std=c11 -g3 -O0 -Wall -Wextra -Wpedantic

sop-cake: sop-cake.c Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: clean check
clean:
	$(RM) sop-cake

check: sop-cake
	bash -n granny.sh
	timeout 15 bash check-fifo.sh
