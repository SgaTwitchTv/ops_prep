CC = gcc
CFLAGS = -std=c11 -g3 -O0 -Wall -Wextra -Wpedantic

sop-ttpd: sop-ttpd.c ttpd.h Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) -pthread $< $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: clean check
clean:
	$(RM) sop-ttpd

check: sop-ttpd
	timeout 15 ./sop-ttpd 2 10
