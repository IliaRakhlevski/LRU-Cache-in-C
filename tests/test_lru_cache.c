/* Unit tests for the LRU cache.
   No test framework: every CHECK prints the failed condition, and the program
   returns a non-zero exit code if any check failed, so it can run in CI. */

#include <stdio.h>
#include <limits.h>
#include "lru_cache.h"

static int checks_run = 0;
static int checks_failed = 0;

#define CHECK(cond)                                                          \
	do {                                                                     \
		checks_run++;                                                        \
		if (!(cond)) {                                                       \
			checks_failed++;                                                 \
			printf("  FAILED: %s (%s:%d)\n", #cond, __FILE__, __LINE__);     \
		}                                                                    \
	} while (0)

/* values stored in the cache: the cache keeps only pointers to them */
static int values[64];

/* value stored under the key, or -1 if the key is missing */
static int get_value(LRUCache* cache, int key)
{
	int* p = (int*)lru_cache_get(cache, key);
	return p == NULL ? -1 : *p;
}

static void test_create_and_null_arguments(void)
{
	printf("create and NULL arguments\n");
	CHECK(lru_cache_create(0) == NULL);
	CHECK(lru_cache_get(NULL, 1) == NULL);
	CHECK(lru_cache_put(NULL, 1, &values[1]) == false);
	CHECK(lru_cache_size(NULL) == 0);
	lru_cache_destroy(NULL);                   /* must not crash */

	LRUCache* cache = lru_cache_create(3);
	CHECK(cache != NULL);
	CHECK(lru_cache_size(cache) == 0);
	CHECK(lru_cache_get(cache, 1) == NULL);    /* empty cache */
	lru_cache_destroy(cache);
}

static void test_put_and_get(void)
{
	printf("put and get\n");
	LRUCache* cache = lru_cache_create(3);
	CHECK(lru_cache_put(cache, 1, &values[1]));
	CHECK(lru_cache_put(cache, 2, &values[2]));
	CHECK(lru_cache_put(cache, 3, &values[3]));
	CHECK(lru_cache_size(cache) == 3);
	CHECK(get_value(cache, 1) == 1);
	CHECK(get_value(cache, 2) == 2);
	CHECK(get_value(cache, 3) == 3);
	CHECK(get_value(cache, 4) == -1);
	lru_cache_destroy(cache);
}

static void test_eviction_order(void)
{
	printf("eviction order\n");
	LRUCache* cache = lru_cache_create(3);
	lru_cache_put(cache, 1, &values[1]);
	lru_cache_put(cache, 2, &values[2]);
	lru_cache_put(cache, 3, &values[3]);

	/* without any access the oldest key is evicted */
	lru_cache_put(cache, 4, &values[4]);                      /* order: 4 3 2 */
	CHECK(lru_cache_size(cache) == 3);
	CHECK(get_value(cache, 1) == -1);

	/* get refreshes a key: 2 becomes the most recently used */
	CHECK(get_value(cache, 2) == 2);                          /* order: 2 4 3 */
	lru_cache_put(cache, 5, &values[5]);                      /* evicts 3 */
	CHECK(get_value(cache, 3) == -1);
	CHECK(get_value(cache, 2) == 2);                          /* order: 2 5 4 */
	CHECK(get_value(cache, 4) == 4);                          /* order: 4 2 5 */
	CHECK(get_value(cache, 5) == 5);                          /* order: 5 4 2 */

	/* put of an existing key updates the value and refreshes the key, size unchanged */
	CHECK(lru_cache_put(cache, 2, &values[20]));             /* order: 2 5 4 */
	CHECK(lru_cache_size(cache) == 3);
	CHECK(get_value(cache, 2) == 20);
	lru_cache_put(cache, 6, &values[6]);                      /* evicts 4 */
	CHECK(get_value(cache, 4) == -1);
	CHECK(get_value(cache, 5) == 5);
	CHECK(get_value(cache, 2) == 20);
	CHECK(get_value(cache, 6) == 6);
	lru_cache_destroy(cache);
}

static void test_capacity_one(void)
{
	printf("capacity 1\n");
	LRUCache* cache = lru_cache_create(1);
	lru_cache_put(cache, 1, &values[1]);
	CHECK(get_value(cache, 1) == 1);
	lru_cache_put(cache, 2, &values[2]);
	CHECK(lru_cache_size(cache) == 1);
	CHECK(get_value(cache, 1) == -1);
	CHECK(get_value(cache, 2) == 2);
	lru_cache_destroy(cache);
}

static void test_collisions_and_special_keys(void)
{
	printf("hash collisions, negative and extreme keys\n");
	/* 4 buckets: keys 0, 4, 8, 12 fall into the same bucket */
	LRUCache* cache = lru_cache_create(4);
	lru_cache_put(cache, 0, &values[0]);
	lru_cache_put(cache, 4, &values[4]);
	lru_cache_put(cache, 8, &values[8]);
	lru_cache_put(cache, 12, &values[12]);
	CHECK(get_value(cache, 0) == 0);
	CHECK(get_value(cache, 4) == 4);
	CHECK(get_value(cache, 8) == 8);
	CHECK(get_value(cache, 12) == 12);
	lru_cache_put(cache, 16, &values[16]);                    /* evicts 0, same bucket */
	CHECK(get_value(cache, 0) == -1);
	CHECK(get_value(cache, 16) == 16);
	lru_cache_destroy(cache);

	cache = lru_cache_create(4);
	lru_cache_put(cache, -1, &values[1]);
	lru_cache_put(cache, INT_MIN, &values[2]);
	lru_cache_put(cache, INT_MAX, &values[3]);
	CHECK(get_value(cache, -1) == 1);
	CHECK(get_value(cache, INT_MIN) == 2);
	CHECK(get_value(cache, INT_MAX) == 3);
	CHECK(get_value(cache, 1) == -1);
	lru_cache_destroy(cache);
}

/* simple reference LRU: an array ordered from the most to the least recently used */
#define REF_CAPACITY 8
typedef struct { int key; int* value; } RefEntry;
static RefEntry ref[REF_CAPACITY];
static int ref_size = 0;

static int ref_find(int key)
{
	for (int i = 0; i < ref_size; i++)
		if (ref[i].key == key)
			return i;
	return -1;
}

static void ref_move_to_front(int i)
{
	RefEntry e = ref[i];
	for (int j = i; j > 0; j--)
		ref[j] = ref[j - 1];
	ref[0] = e;
}

static int* ref_get(int key)
{
	int i = ref_find(key);
	if (i < 0)
		return NULL;
	ref_move_to_front(i);
	return ref[0].value;
}

static void ref_put(int key, int* value)
{
	int i = ref_find(key);
	if (i >= 0)
	{
		ref[i].value = value;
		ref_move_to_front(i);
		return;
	}
	if (ref_size < REF_CAPACITY)
		ref_size++;                    /* otherwise the last (least recently used) entry is dropped */
	for (int j = ref_size - 1; j > 0; j--)
		ref[j] = ref[j - 1];
	ref[0].key = key;
	ref[0].value = value;
}

static void test_random_against_reference(void)
{
	enum { OPS = 50000, KEYS = 32 };
	unsigned int seed = 12345;
	int mismatches = 0;
	printf("random operations against a reference model (%d operations)\n", OPS);

	LRUCache* cache = lru_cache_create(REF_CAPACITY);
	for (int op = 0; op < OPS; op++)
	{
		seed = seed * 1103515245u + 12345u;
		int key = (int)((seed >> 16) % KEYS) - KEYS / 2;     /* negative keys too */
		int* value = &values[(seed >> 8) % 64];

		if ((seed >> 4) % 2 == 0)
		{
			if (lru_cache_get(cache, key) != ref_get(key))
				mismatches++;
		}
		else
		{
			if (!lru_cache_put(cache, key, value))
				mismatches++;
			ref_put(key, value);
		}
		if (lru_cache_size(cache) != (size_t)ref_size)
			mismatches++;
	}
	CHECK(mismatches == 0);

	/* the cache holds exactly the keys of the reference model */
	for (int key = -KEYS / 2; key < KEYS / 2; key++)
		CHECK(lru_cache_get(cache, key) == ref_get(key));
	lru_cache_destroy(cache);
}

int main(void)
{
	for (int i = 0; i < 64; i++)
		values[i] = i;

	test_create_and_null_arguments();
	test_put_and_get();
	test_eviction_order();
	test_capacity_one();
	test_collisions_and_special_keys();
	test_random_against_reference();

	printf("\n%d checks, %d failed\n", checks_run, checks_failed);
	return checks_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
