#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include <stdbool.h>
#include "hash_table.h"


/* LRU cache of int keys and void* values.
   The cache does not own the values: it stores the pointers and never frees them. */
typedef struct LRUCache
{
	size_t capacity;
	DoublyLinkedList* list;
	HashTable* table;

}LRUCache;


/* returns NULL if capacity is 0 or memory allocation fails */
LRUCache* lru_cache_create(size_t capacity);

/* returns the value and marks the key as most recently used; NULL if the key is missing */
void* lru_cache_get(LRUCache* cache, int key);

/* adds or updates the value and marks the key as most recently used;
   evicts the least recently used key if the capacity is exceeded.
   Returns false if memory allocation fails: the cache is left unchanged. */
bool lru_cache_put(LRUCache* cache, int key, void* data);

/* number of keys in the cache */
size_t lru_cache_size(const LRUCache* cache);

void lru_cache_destroy(LRUCache* cache);


#endif /* LRU_CACHE_H */
