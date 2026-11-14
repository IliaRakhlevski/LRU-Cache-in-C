cmake_minimum_required(VERSION 3.16)
project(LRUCache C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(LRU_WERROR   "Treat compiler warnings as errors" OFF)
option(LRU_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)

# warnings and sanitizers shared by all targets
function(lru_configure target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        if(LRU_WERROR)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -pedantic)
        if(LRU_WERROR)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
        if(LRU_SANITIZE)
            target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
            target_link_options(${target} PRIVATE -fsanitize=address,undefined)
        endif()
    endif()
endfunction()

add_library(lru_cache STATIC lru_cache.c hash_table.c doubly_linked_list.c)
target_include_directories(lru_cache PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
lru_configure(lru_cache)

# demo program
add_executable(lru_cache_demo main.c)
target_link_libraries(lru_cache_demo PRIVATE lru_cache)
lru_configure(lru_cache_demo)

# unit tests
add_executable(test_lru_cache tests/test_lru_cache.c)
target_link_libraries(test_lru_cache PRIVATE lru_cache)
lru_configure(test_lru_cache)

enable_testing()
add_test(NAME lru_cache_tests COMMAND test_lru_cache)
