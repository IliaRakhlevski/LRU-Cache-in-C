CC=gcc
CFLAGS=-Wall -Wextra -Werror -pedantic -std=c11 -g
SANITIZE=-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all

SOURCES=lru_cache.c hash_table.c doubly_linked_list.c
HEADERS=lru_cache.h hash_table.h doubly_linked_list.h

all: lru_cache_demo test_lru_cache

# demo program: shows how the least recently used key is evicted
lru_cache_demo: main.c $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ main.c $(SOURCES)

# unit tests: return a non-zero exit code if a check fails
test_lru_cache: tests/test_lru_cache.c $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -I. -o $@ tests/test_lru_cache.c $(SOURCES)

test: test_lru_cache
	./test_lru_cache

# the same tests with AddressSanitizer (including leak detection) and UndefinedBehaviorSanitizer
sanitize: clean
	$(MAKE) test CFLAGS="$(CFLAGS) $(SANITIZE)"

clean:
	rm -f *.o lru_cache_demo test_lru_cache

.PHONY: all test sanitize clean
