# LRU Cache in C

Simple implementation of an LRU (Least Recently Used) cache in C.

The cache is implemented using two data structures:

- **Hash Table** for O(1) lookup by key
- **Doubly Linked List** to maintain usage order

The most recently used element is stored at the head of the list, and the least recently used element is at the tail.

When the cache reaches its capacity, the least recently used element is evicted.

## Complexity

| Operation | Complexity |
|----------|-----------|
| get      | O(1) |
| put      | O(1) |

## Project structure
doubly_linked_list.c / .h
hash_table.c / .h
lru_cache.c / .h
main.c


- `doubly_linked_list` – generic doubly linked list
- `hash_table` – hash table with separate chaining
- `lru_cache` – LRU cache built on top of them
- `main.c` – simple tests

## Example

```c
LRUCache* cache = lru_cache_create(3);

lru_cache_put(cache, 1, &a);
lru_cache_put(cache, 2, &b);
lru_cache_put(cache, 3, &c);

int* value = lru_cache_get(cache, 2);