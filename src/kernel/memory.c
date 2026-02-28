/* ============================================================================
 * MelhorzynSystem - Memory Manager Implementation
 * First-fit heap allocator with coalescing
 * ============================================================================ */

#include "memory.h"
#include "string.h"
#include "vga.h"

static mem_block_t* heap_start_block = NULL;
static size_t total_allocated = 0;

/* ---- Initialization ---- */

void memory_init(void) {
    heap_start_block = (mem_block_t*)HEAP_START;
    heap_start_block->size = HEAP_SIZE - MEM_HEADER_SIZE;
    heap_start_block->free = true;
    heap_start_block->next = NULL;
    heap_start_block->magic = MEM_BLOCK_MAGIC;
    total_allocated = 0;
}

/* ---- Helper: Split a block if it's large enough ---- */

static void split_block(mem_block_t* block, size_t size) {
    if (block->size >= size + MEM_HEADER_SIZE + 16) {
        mem_block_t* new_block = (mem_block_t*)((uint8_t*)block + MEM_HEADER_SIZE + size);
        new_block->size = block->size - size - MEM_HEADER_SIZE;
        new_block->free = true;
        new_block->next = block->next;
        new_block->magic = MEM_BLOCK_MAGIC;
        
        block->size = size;
        block->next = new_block;
    }
}

/* ---- Helper: Coalesce adjacent free blocks ---- */

static void coalesce(void) {
    mem_block_t* current = heap_start_block;
    while (current != NULL && current->next != NULL) {
        if (current->free && current->next->free) {
            current->size += MEM_HEADER_SIZE + current->next->size;
            current->next = current->next->next;
        } else {
            current = current->next;
        }
    }
}

/* ---- Allocation ---- */

void* kmalloc(size_t size) {
    if (size == 0) return NULL;
    
    /* Align size to 4 bytes */
    size = (size + 3) & ~3;
    
    /* First-fit search */
    mem_block_t* current = heap_start_block;
    while (current != NULL) {
        if (current->magic != MEM_BLOCK_MAGIC) {
            /* Heap corruption detected! */
            vga_put_colored("\n[MEMORY] Heap corruption detected!\n", 
                          vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_RED));
            return NULL;
        }
        
        if (current->free && current->size >= size) {
            split_block(current, size);
            current->free = false;
            total_allocated += current->size;
            return (void*)((uint8_t*)current + MEM_HEADER_SIZE);
        }
        current = current->next;
    }
    
    /* Out of memory */
    return NULL;
}

void* kmalloc_aligned(size_t size, size_t alignment) {
    void* ptr = kmalloc(size + alignment);
    if (ptr == NULL) return NULL;
    
    uint32_t addr = (uint32_t)ptr;
    uint32_t aligned = (addr + alignment - 1) & ~(alignment - 1);
    
    if (aligned == addr) return ptr;
    
    /* Store original pointer just before aligned address */
    /* Note: this is a simplified approach */
    return (void*)aligned;
}

void* kcalloc(size_t count, size_t size) {
    size_t total = count * size;
    void* ptr = kmalloc(total);
    if (ptr != NULL) {
        memset(ptr, 0, total);
    }
    return ptr;
}

void* krealloc(void* ptr, size_t new_size) {
    if (ptr == NULL) return kmalloc(new_size);
    if (new_size == 0) { kfree(ptr); return NULL; }
    
    mem_block_t* block = (mem_block_t*)((uint8_t*)ptr - MEM_HEADER_SIZE);
    if (block->magic != MEM_BLOCK_MAGIC) return NULL;
    
    if (block->size >= new_size) return ptr;
    
    void* new_ptr = kmalloc(new_size);
    if (new_ptr != NULL) {
        memcpy(new_ptr, ptr, block->size);
        kfree(ptr);
    }
    return new_ptr;
}

/* ---- Deallocation ---- */

void kfree(void* ptr) {
    if (ptr == NULL) return;
    
    mem_block_t* block = (mem_block_t*)((uint8_t*)ptr - MEM_HEADER_SIZE);
    
    if (block->magic != MEM_BLOCK_MAGIC) {
        vga_put_colored("\n[MEMORY] Invalid free detected!\n",
                      vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_RED));
        return;
    }
    
    total_allocated -= block->size;
    block->free = true;
    
    coalesce();
}

/* ---- Statistics ---- */

size_t memory_used(void) {
    return total_allocated;
}

size_t memory_free(void) {
    size_t free_mem = 0;
    mem_block_t* current = heap_start_block;
    while (current != NULL) {
        if (current->free) {
            free_mem += current->size;
        }
        current = current->next;
    }
    return free_mem;
}

size_t memory_total(void) {
    return HEAP_SIZE;
}

void memory_dump(void) {
    char buf[32];
    uint8_t info_color = vga_entry_color(VGA_COLOR_CYAN, VGA_COLOR_BLACK);
    
    vga_put_colored("\n[MEMORY] Heap Status:\n", info_color);
    
    vga_put_colored("  Total:     ", info_color);
    utoa(memory_total() / 1024, buf, 10);
    vga_put_colored(buf, info_color);
    vga_put_colored(" KB\n", info_color);
    
    vga_put_colored("  Used:      ", info_color);
    utoa(memory_used() / 1024, buf, 10);
    vga_put_colored(buf, info_color);
    vga_put_colored(" KB\n", info_color);
    
    vga_put_colored("  Free:      ", info_color);
    utoa(memory_free() / 1024, buf, 10);
    vga_put_colored(buf, info_color);
    vga_put_colored(" KB\n", info_color);
    
    /* Count blocks */
    int total_blocks = 0, free_blocks = 0;
    mem_block_t* current = heap_start_block;
    while (current != NULL) {
        total_blocks++;
        if (current->free) free_blocks++;
        current = current->next;
    }
    
    vga_put_colored("  Blocks:    ", info_color);
    itoa(total_blocks, buf, 10);
    vga_put_colored(buf, info_color);
    vga_put_colored(" (", info_color);
    itoa(free_blocks, buf, 10);
    vga_put_colored(buf, info_color);
    vga_put_colored(" free)\n", info_color);
}
