#include <cstddef>
#include <memory>

struct FreeBlock {
	FreeBlock* next;
	size_t size;
};

class MemoryPool {
   public:
	// constructor
	MemoryPool(size_t size);

	// delete copy constructor and copy assignment operator
	MemoryPool(const MemoryPool&) = delete;
	MemoryPool& operator=(const MemoryPool&) = delete;

	// define custom move constructor
	MemoryPool(MemoryPool&& other) noexcept
		: m_pool_size(other.m_pool_size), m_pool(std::move(other.m_pool)), m_head(other.m_head) {
		other.m_head = nullptr;
		other.m_pool_size = 0;
	}

	// define custom move assignment operator
	MemoryPool& operator=(MemoryPool&& other) noexcept {
		if (this != &other) {
			m_pool_size = other.m_pool_size;
			m_pool = std::move(other.m_pool);
			m_head = other.m_head;
			other.m_head = nullptr;
			other.m_pool_size = 0;
		}
		return *this;
	}

	// public interface
	void* allocate(size_t size);
	void deallocate(void* ptr);

   private:
	// private members
	size_t m_pool_size;
	std::unique_ptr<std::byte[]> m_pool;
	FreeBlock* m_head;
};
