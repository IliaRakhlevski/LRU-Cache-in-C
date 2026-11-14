#include "hash_table.h"


/* negative keys are converted to large unsigned values, which is well defined */
static size_t hash_index(int key, size_t bucket_count)
{
	return (size_t)key % bucket_count;
}

HashTable* hash_table_create(size_t bucket_count)
{
	HashTable* table = NULL;

	if (bucket_count == 0)
		return NULL;

	table = (HashTable*)malloc(sizeof(HashTable));
	if (table == NULL)
		return NULL;

	table->buckets = (HashEntry**)calloc(bucket_count, sizeof(HashEntry*));
	if (table->buckets == NULL)
	{
		free(table);
		return NULL;
	}

	table->bucket_count = bucket_count;

	table->size = 0;

	return table;
}

Node* hash_table_get(HashTable* table, int key)
{
	if (table == NULL)
		return NULL;

	size_t ind = hash_index(key, table->bucket_count);

	HashEntry *entry = table->buckets[ind];

	while (entry != NULL)
	{
		if (entry->key == key)
			return entry->node;
		entry = entry->next;
	}

	return NULL;
}

bool hash_table_put(HashTable* table, int key, Node* node)
{
	if (table == NULL || node == NULL)
		return false;

	size_t ind = hash_index(key, table->bucket_count);

	HashEntry* entry = table->buckets[ind];

	while (entry != NULL)
	{
		if (entry->key == key) // already present: replace the node
		{
			entry->node = node;
			return true;
		}
		entry = entry->next;
	}

	entry = (HashEntry*)calloc(1, sizeof(HashEntry));
	if (entry == NULL)
		return false;

	entry->key = key;
	entry->node = node;
	entry->next = table->buckets[ind];
	table->buckets[ind] = entry;

	table->size++;

	return true;
}

Node* hash_table_remove(HashTable* table, int key)
{
	if (table == NULL)
		return NULL;

	size_t ind = hash_index(key, table->bucket_count);

	HashEntry* entry = table->buckets[ind];
	HashEntry* prev_entry = NULL;

	while (entry != NULL)
	{
		if (entry->key == key)
			break;
		prev_entry = entry;
		entry = entry->next;
	}

	if (entry == NULL) // not found
		return NULL;

	Node *node = entry->node;

	if (prev_entry == NULL)
		table->buckets[ind] = entry->next;
	else
		prev_entry->next = entry->next;

	free(entry);

	table->size--;

	return node;
}

void hash_table_destroy(HashTable* table)
{
	if (table == NULL)
		return;

	for (size_t i = 0; i < table->bucket_count; i++)
	{
		HashEntry* entry = table->buckets[i];
		HashEntry* prev_entry = NULL;

		while (entry != NULL)
		{
			prev_entry = entry;
			entry = entry->next;
			free(prev_entry);
		}
	}
	free(table->buckets);
	free(table);
}
