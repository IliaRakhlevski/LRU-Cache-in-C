/* Demo: shows how the LRU cache evicts the least recently used key.
   The unit tests are in tests/test_lru_cache.c. */

#include <stdio.h>
#include "lru_cache.h"


static void print_key(LRUCache* cache, int key)
{
    int* value = (int*)lru_cache_get(cache, key);

    if (value != NULL)
        printf("  get(%d) = %d\n", key, *value);
    else
        printf("  get(%d) = (missing)\n", key);
}


int main(void)
{
    int a = 10, b = 20, c = 30, d = 40;

    LRUCache* cache = lru_cache_create(3);
    if (cache == NULL)
    {
        printf("Failed to create cache\n");
        return 1;
    }

    printf("put 1, 2, 3 into a cache of capacity 3\n");
    lru_cache_put(cache, 1, &a);
    lru_cache_put(cache, 2, &b);
    lru_cache_put(cache, 3, &c);

    printf("get 1: key 1 becomes the most recently used\n");
    print_key(cache, 1);

    printf("put 4: the cache is full, the least recently used key (2) is evicted\n");
    lru_cache_put(cache, 4, &d);

    print_key(cache, 1);
    print_key(cache, 2);
    print_key(cache, 3);
    print_key(cache, 4);

    printf("size = %zu\n", lru_cache_size(cache));

    lru_cache_destroy(cache);

    return 0;
}
