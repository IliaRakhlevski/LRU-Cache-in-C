#include <stdio.h>
#include "lru_cache.h"



static void print_test_result(const char* test_name, int passed)
{
    if (passed)
        printf("[PASS] %s\n", test_name);
    else
        printf("[FAIL] %s\n", test_name);
}



int main(void)
{
    int a = 10;
    int b = 20;
    int c = 30;
    int d = 40;
    int e = 50;

    LRUCache* cache = lru_cache_create(3);
    if (cache == NULL)
    {
        printf("Failed to create cache\n");
        return 1;
    }

    printf("=== TEST 1: empty cache ===\n");
    print_test_result("get missing key returns NULL", lru_cache_get(cache, 1) == NULL);
    printf("\n");

    printf("=== TEST 2: put 3 elements ===\n");
    lru_cache_put(cache, 1, &a);
    lru_cache_put(cache, 2, &b);
    lru_cache_put(cache, 3, &c);

    print_test_result("get key 1 == 10", *(int*)lru_cache_get(cache, 1) == 10);
    print_test_result("get key 2 == 20", *(int*)lru_cache_get(cache, 2) == 20);
    print_test_result("get key 3 == 30", *(int*)lru_cache_get(cache, 3) == 30);
    printf("\n");

    printf("=== TEST 3: access key 1, then insert key 4 ===\n");
    lru_cache_get(cache, 1);      // now 1 becomes most recently used
    lru_cache_put(cache, 4, &d);  // should evict least recently used

    print_test_result("key 1 still exists", lru_cache_get(cache, 1) != NULL);
    print_test_result("key 4 exists", lru_cache_get(cache, 4) != NULL);
    print_test_result("key 3 still exists", lru_cache_get(cache, 3) != NULL);
    print_test_result("key 2 was evicted", lru_cache_get(cache, 2) == NULL);
    printf("\n");

    printf("=== TEST 4: update existing key ===\n");
    lru_cache_put(cache, 1, &e);

    void* data = lru_cache_get(cache, 1);
    print_test_result("updated key 1 == 50", data != NULL && *(int*)data == 50);
    printf("\n");

    printf("=== TEST 5: insert key 5 and check eviction ===\n");
    lru_cache_put(cache, 5, &b);

    print_test_result("key 5 exists", lru_cache_get(cache, 5) != NULL);
    print_test_result("key 1 still exists", lru_cache_get(cache, 1) != NULL);

    /* depending on access order, one of older keys should be evicted */
    print_test_result("cache still returns NULL for some evicted key",
        lru_cache_get(cache, 3) == NULL || lru_cache_get(cache, 4) == NULL);
    printf("\n");

    lru_cache_destroy(cache);

    return 0;
}