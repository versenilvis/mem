#pragma once

#include <cstddef>
#include <stddef.h>
#include <stdbool.h>
#include <sys/mman.h>
#include <iostream>

constexpr size_t POOL_SIZE = 1024 * 1024;
constexpr size_t ALIGNMENT = 8;

struct block {
  bool is_free;
  size_t size;
  block* next;
};

extern char* pool_start;
extern char* pool_curr;
void init_pool();

void my_malloc(size_t size);

void my_free(void* ptr);

void coalesce();
