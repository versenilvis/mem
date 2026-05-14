#include "allocator.h"
using bl = block;

char* pool_start = nullptr;
char* pool_curr = nullptr;
block* freelist = nullptr;

void init_pool() {
  pool_start = (char*)mmap(NULL, POOL_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (pool_start == MAP_FAILED) {
    pool_start = nullptr;
    pool_curr = nullptr;
    return;
  }
  pool_curr = pool_start;
}

constexpr std::size_t alignment = alignof(std::max_align_t);
std::size_t align(std::size_t size) { return (size + alignment - 1) & ~(alignment - 1); }

void block_split(bl* b, std::size_t req_sz) {
  req_sz = align(req_sz);
  bl* leftover = (bl*)((char*)(b + 1) + req_sz);

  leftover->size = b->size - sizeof(bl) - req_sz;
  leftover->is_free = true;
  leftover->next = b->next;

  b->size = req_sz;
  b->is_free = false;
  b->next = leftover;
}

void* my_malloc(std::size_t size) {
  std::size_t header = sizeof(bl);
  size = align(size);
  std::size_t total_size = header + size;
  bl* curr = freelist;

  while (curr != NULL and !(curr->is_free and curr->size >= size)) curr = curr->next;

  if (curr) {
    if (curr->size >= size + sizeof(bl) + alignment) block_split(curr, size);
    else curr->is_free = false;
    return curr + 1;
  } else {
    if (pool_curr + total_size > pool_start + POOL_SIZE) return nullptr;
    bl* meta = (bl*)pool_curr;
    pool_curr += total_size;
    meta->size = size;
    meta->is_free = false;

    if (freelist == nullptr or meta < freelist) {
      meta->next = freelist;
      freelist = meta;
    } else {
      bl* insert_pos = freelist;
      while (insert_pos->next != nullptr and insert_pos->next < meta) insert_pos = insert_pos->next;
      meta->next = insert_pos->next;
      insert_pos->next = meta;
    }
    return (bl*)meta + 1;
  }
}
void coalesce(bl* ptr) {
  if (!ptr) return;
  if (ptr->next and ptr->next->is_free and (char*) ptr + sizeof(bl) + ptr->size == (char*)ptr->next) {
    bl* merged = ptr->next;
    ptr->size += sizeof(bl) + merged->size;
    ptr->next = merged->next;
  }
  bl* curr = freelist;
  while (curr and curr->next != ptr) curr = curr->next;

  if (curr and curr->next == ptr and curr->is_free and (char*) curr + sizeof(bl) + curr->size == (char*)ptr) {
    curr->size += sizeof(bl) + ptr->size;
    curr->next = ptr->next;
  }
}

void my_free(void* ptr) {
  if (!ptr) return;
  bl* meta = (bl*)ptr - 1;
  meta->is_free = true;
  coalesce(meta);
}
