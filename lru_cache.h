#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include "hash_table.h"
#include "lru_cache.h"


typedef struct LRUCache
{
    size_t capacity;
    DoublyLinkedList* list;
    HashTable* table;

}LRUCache;


LRUCache* lru_cache_create(size_t capacity);
void* lru_cache_get(LRUCache* cache, int key);
void lru_cache_put(LRUCache* cache, int key, void* data);
void lru_cache_destroy(LRUCache* cache);

 
#endif LRU_CACHE_H
