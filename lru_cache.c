#include "lru_cache.h"



LRUCache* lru_cache_create(size_t capacity)
{
	LRUCache* cache = (LRUCache*)calloc(1, sizeof(LRUCache));
	if (cache == NULL)
		return NULL;

	cache->list = list_create();
	if (cache->list == NULL)
	{
		free(cache);
		return NULL;
	}

	cache->table = hash_table_create(capacity);
	if (cache->table == NULL)
	{
		free(cache->list);
		free(cache);
		return NULL;
	}

	cache->capacity = capacity;

	return cache;
}

void* lru_cache_get(LRUCache* cache, int key)
{
	if (cache == NULL)
		return NULL;

	Node* node = hash_table_get(cache->table, key);
	if (node == NULL)
		return NULL;

	node = list_move_to_front(cache->list, node);

	return node->data;
}

void lru_cache_put(LRUCache* cache, int key, void* data)
{
	if (cache == NULL)
		return;

	Node* node = hash_table_get(cache->table, key);

	if (node != NULL) // exists
	{
		node->data = data;
		node = list_move_to_front(cache->list, node);
		return;
	}

	// not exists
	node = list_push_front(cache->list, data);
	if (node == NULL)
		return;

	node->key = key;
	hash_table_put(cache->table, key, node);
	
	if (cache->list->size > cache->capacity)
	{
		Node *old_node = list_pop_back(cache->list);
		Node* removed_node = hash_table_remove(cache->table, old_node->key);
		free(removed_node);
	}
}

void lru_cache_destroy(LRUCache* cache)
{
	if (cache == NULL)
		return;

	hash_table_destroy(cache->table);
	list_destroy(cache->list);	
	free(cache);
}