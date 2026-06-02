/**
 * @file slab.h
 * @brief A high-performance, fixed-size partition static library for memory management.
 * * This library reduces system call overhead by pre-allocating 1MB slabs and 
 * partitioning them into various size classes (64B to 16KB).
 */

#ifndef SLAB_ALLOC_H
#define SLAB_ALLOC_H

#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes the global Slab Manager and pre-allocates the 1MB slabs.
 * * Must be called before any getMemory() requests.
 * @return true if all 1MB blocks were successfully allocated from the system.
 */
bool slab_init(void);

/**
 * @brief Requests a block of memory from the appropriate size-class slab.
 * * The function selects the smallest slab size that fits the requested bytes.
 * Support range: 1 byte to 16,384 bytes (16KB).
 * * @param bytes The number of bytes required.
 * @return void* Pointer to the allocated memory, or NULL if:
 * - Requested bytes > 16KB
 * - The target slab is completely full
 * - Library not initialized
 */
void* getMemory(int bytes);

/**
 * @brief Marks a memory address as free and returns it to its respective slab.
 * * Time complexity: O(1) - Constant time regardless of allocation count.
 * * @param addr Pointer to the memory block previously returned by getMemory().
 * @return true if the address was valid and successfully returned to the free-list.
 * @return false if the address was NULL or did not belong to any managed slab.
 */
bool freeMemory(void* addr);

/**
 * @brief Shuts down the allocator and releases all 1MB slabs back to the OS.
 * * Warning: Any pointers retrieved from getMemory() become invalid after this call.
 */
void slab_shutdown(void);

#ifdef __cplusplus
}
#endif

#endif // SLAB_ALLOC_H