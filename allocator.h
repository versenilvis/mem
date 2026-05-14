#pragma once

#include <cstddef>
#include <sys/mman.h>

constexpr size_t POOL_SIZE = 1024 * 1024;

struct block {
  bool is_free;
  size_t size;
  block* next;
};

extern char* pool_start;
extern char* pool_curr;
extern block* freelist;

void init_pool();

void* my_malloc(size_t size);

void my_free(void* ptr);

void coalesce();
