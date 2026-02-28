/* ============================================================================
 * MelhorzynSystem - Memory Manager Header
 * Simple page-frame allocator and heap
 * ============================================================================ */

#ifndef MEMORY_H
#define MEMORY_H

#include "../../include/melhorzynsystem.h"

/* Memory constants */
#define PAGE_SIZE       4096
#define HEAP_START      0x100000    /* 1 MB - start of usable memory */
#define HEAP_SIZE       0x1000000   /* 16 MB heap */
#define HEAP_END        (HEAP_START + HEAP_SIZE)

/* Memory block header (for heap allocator) */
typedef struct mem_block {
    uint32_t            size;       /* Block size (excluding header) */
    bool                free;       /* Is this block free? */
    struct mem_block*   next;       /* Next block in list */
    uint32_t            magic;      /* Magic number for validation */
} PACKED mem_block_t;

#define MEM_BLOCK_MAGIC 0xDEADBEEF
#define MEM_HEADER_SIZE sizeof(mem_block_t)

/* Functions */
void    memory_init(void);
void*   kmalloc(size_t size);
void*   kmalloc_aligned(size_t size, size_t alignment);
void*   kcalloc(size_t count, size_t size);
void*   krealloc(void* ptr, size_t new_size);
void    kfree(void* ptr);
size_t  memory_used(void);
size_t  memory_free(void);
size_t  memory_total(void);
void    memory_dump(void);

#endif /* MEMORY_H */
