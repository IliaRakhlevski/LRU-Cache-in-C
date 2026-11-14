# LRU Cache in C

[![CI](https://github.com/IliaRakhlevski/LRU-Cache-in-C/actions/workflows/ci.yml/badge.svg)](https://github.com/IliaRakhlevski/LRU-Cache-in-C/actions/workflows/ci.yml)

Implementation of an LRU (Least Recently Used) cache in C11.

The cache is implemented using two data structures:

- **Hash Table** (separate chaining) for O(1) lookup by key
- **Doubly Linked List** to maintain usage order

The most recently used element is stored at the head of the list, and the least recently used element is at the tail.
Every `get` and `put` moves the key to the head.
When the cache reaches its capacity, the element at the tail is evicted.

## Complexity

| Operation | Complexity |
|----------|-----------|
| get      | O(1) average |
| put      | O(1) average |

The hash table has as many buckets as the cache capacity, so the average chain length stays at most 1.

## API

```c
LRUCache* lru_cache_create(size_t capacity);              /* NULL if capacity is 0 or out of memory */
void*     lru_cache_get(LRUCache* cache, int key);        /* NULL if the key is missing */
bool      lru_cache_put(LRUCache* cache, int key, void* data);
size_t    lru_cache_size(const LRUCache* cache);
void      lru_cache_destroy(LRUCache* cache);
```

- Keys are `int`, values are `void*`.
- The cache does not own the values: it stores the pointers and never frees them.
- `lru_cache_put` returns `false` if memory allocation fails; the cache is then left unchanged
  (the list and the hash table never get out of sync).
- The cache is not thread-safe.

## Example

```c
int a = 10, b = 20, c = 30, d = 40;

LRUCache* cache = lru_cache_create(3);

lru_cache_put(cache, 1, &a);
lru_cache_put(cache, 2, &b);
lru_cache_put(cache, 3, &c);

lru_cache_get(cache, 1);         /* key 1 becomes the most recently used */
lru_cache_put(cache, 4, &d);     /* the cache is full: key 2 is evicted */

int* value = lru_cache_get(cache, 2);   /* NULL */

lru_cache_destroy(cache);
```

## Building and Testing

With Make (GCC, warnings as errors):

```bash
make            # demo program and unit tests
make test       # run the unit tests
make sanitize   # run the unit tests with AddressSanitizer (including leak detection) and UndefinedBehaviorSanitizer
```

With CMake (GCC, Clang or MSVC):

```bash
cmake -B build -DLRU_WERROR=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

`tests/test_lru_cache.c` contains the unit tests: argument checks, put and get, exact eviction order,
update of an existing key, capacity 1, hash collisions, negative and extreme keys (`INT_MIN`, `INT_MAX`),
and 50,000 random operations checked step by step against a simple reference LRU model.

CI runs the tests on every push with GCC, Clang, GCC with sanitizers and MSVC.

## Project structure

```text
├── doubly_linked_list.c / .h   generic doubly linked list
├── hash_table.c / .h           hash table with separate chaining
├── lru_cache.c / .h            LRU cache built on top of them
├── main.c                      demo program
├── tests/test_lru_cache.c      unit tests
├── Makefile, CMakeLists.txt    build files
└── .github/workflows/ci.yml    continuous integration
```
