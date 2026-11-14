#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdlib.h>
#include <stdbool.h>
#include "doubly_linked_list.h"


typedef struct HashEntry HashEntry;

struct HashEntry
{
	int key;
	Node* node;
	HashEntry* next;

};


typedef struct HashTable
{
	size_t bucket_count;
	size_t size;
	HashEntry** buckets;

}HashTable;


HashTable* hash_table_create(size_t bucket_count);
Node* hash_table_get(HashTable* table, int key);
bool hash_table_put(HashTable* table, int key, Node* node);   /* adds or replaces; false if out of memory */
Node* hash_table_remove(HashTable* table, int key);
void hash_table_destroy(HashTable* table);


#endif /* HASH_TABLE_H */
