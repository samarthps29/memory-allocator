#include "allocator.h"

#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>

// METADATA_SIZE is the size of a FreeBlock struct (next pointer + size field)
// using sizeof(FreeBlock) instead of manual sum ensures compiler padding is accounted for
// memory layout: [METADATA | user data | METADATA | user data | ...]
static constexpr size_t METADATA_SIZE = sizeof(FreeBlock);

// convenience function to treat a FreeBlock pointer as raw bytes
// used for pointer arithmetic when calculating block boundaries
std::byte* cast_to_byte(FreeBlock* f) {
	return reinterpret_cast<std::byte*>(f);
}

// two blocks are adjacent if the gap between them is less than METADATA_SIZE
// if the gap were >= METADATA_SIZE, another block could fit in between
// lhs block ends at: cast_to_byte(lhs) + METADATA_SIZE + lhs_size
// rhs block starts at: cast_to_byte(rhs)
// we add another METADATA_SIZE as tolerance for the gap
bool are_adjacent(FreeBlock* lhs, size_t lhs_size, FreeBlock* rhs) {
	return cast_to_byte(rhs) <= cast_to_byte(lhs) + METADATA_SIZE + lhs_size + METADATA_SIZE;
}

// carves out required_size bytes from the block at *link and returns a pointer to usable memory
// splits the block if there is enough remaining space for a new free block after allocation
void* segment_and_allocate(FreeBlock** link, size_t required_size) {
	FreeBlock* curr = reinterpret_cast<FreeBlock*>(*link);

	// unlink curr from the free list, its successor takes its place
	*link = curr->next;

	// only split if the leftover space can fit metadata + at least 1 byte of usable space
	if (curr->size > required_size + METADATA_SIZE) {
		size_t remaining_size = curr->size - (required_size + METADATA_SIZE);

		// split block starts immediately after the allocated region
		std::byte* split_block = cast_to_byte(curr) + METADATA_SIZE + required_size;

		// write metadata for the split block
		// curr->next is still the old successor since we only modified *link, not curr itself
		FreeBlock* split = reinterpret_cast<FreeBlock*>(split_block);
		split->next = curr->next;
		split->size = remaining_size;

		// link the split block into the free list at curr's old position
		*link = split;
	}

	// mark the allocated block: null next signals it is not in the free list
	curr->next = nullptr;
	curr->size = required_size;

	// return a pointer to the usable memory region, just past the metadata
	return static_cast<void*>(cast_to_byte(curr) + METADATA_SIZE);
}

// initializes the pool as a single large free block
MemoryPool::MemoryPool(size_t pool_size) : m_pool_size(pool_size) {
	m_pool = std::make_unique<std::byte[]>(m_pool_size);
	m_head = reinterpret_cast<FreeBlock*>(m_pool.get());

	// the entire pool minus its own metadata header is available for allocation
	m_head->next = nullptr;
	m_head->size = m_pool_size - METADATA_SIZE;
}

// first-fit allocation: walks the free list and returns the first block that fits
void* MemoryPool::allocate(size_t requested_size) {
	FreeBlock** link = &m_head;

	while (*link != nullptr) {
		FreeBlock* curr = reinterpret_cast<FreeBlock*>(*link);

		if (curr->size >= requested_size) {
			return segment_and_allocate(link, requested_size);
		}

		link = &(curr->next);
	}

	throw std::runtime_error("Could not assign memory, OOM!");
}

// returns memory back to the pool, then coalesces with adjacent free blocks to prevent
// fragmentation
void MemoryPool::deallocate(void* ptr) {
	// bounds check: ptr must point within the pool's user-data region
	if (static_cast<std::byte*>(ptr) < m_pool.get() ||
		static_cast<std::byte*>(ptr) >= m_pool.get() + m_pool_size) {
		throw std::runtime_error("Invalid pointer for deallocation!");
	}

	// recover the block header by stepping back METADATA_SIZE bytes from the user pointer
	FreeBlock* user = reinterpret_cast<FreeBlock*>(static_cast<std::byte*>(ptr) - METADATA_SIZE);

	FreeBlock** link = &m_head;
	FreeBlock* prev = nullptr;

	// walk the free list to find the correct insertion point
	// the free list is kept sorted by address to make coalescing possible
	while (*link != nullptr && *link < user) {
		prev = *link;
		link = &((*link)->next);
	}

	// curr is the first free block at or after user (user's successor in the free list)
	// after this loop: prev < user < curr (by address)
	FreeBlock* curr = *link;

	// insert user between prev and curr
	user->next = curr;
	*link = user;

	// coalesce with next block (user -> curr)
	// if user and curr are adjacent, merge them into a single larger block
	if (curr != nullptr && are_adjacent(user, user->size, curr)) {
		user->next = curr->next;
		user->size = (cast_to_byte(curr) + METADATA_SIZE + curr->size) -
					 (cast_to_byte(user) + METADATA_SIZE);
	}

	// coalesce with previous block (prev -> user)
	// if prev and user are adjacent, extend prev to absorb user
	// note: user->size may already be the merged size from the step above
	if (prev != nullptr && are_adjacent(prev, prev->size, user)) {
		prev->next = user->next;
		prev->size = (cast_to_byte(user) + METADATA_SIZE + user->size) -
					 (cast_to_byte(prev) + METADATA_SIZE);
	}
}
