#include <iostream>

#include "allocator.h"

int main() {
	// case 1:
	// void* a = pool.allocate(40);
	// void* b = pool.allocate(28);
	// try {
	//     void* c = pool.allocate(1);
	// } catch (std::runtime_error& e) {
	//     std::cout << e.what() << "\n";
	// }

	// case 2:
	// void* a = pool.allocate(20);
	// void* b = pool.allocate(40);
	// void* c = pool.allocate(60);

	// std::cout << a << " " << b << " " << c << " ";

	// pool.deallocate(c);
	// pool.deallocate(b);
	// pool.deallocate(a);

	// void* d = pool.allocate(20);
	// std::cout << d << "\n";

	// case 3:
	MemoryPool pool(240);
	void* a = pool.allocate(20);
	void* b = pool.allocate(40);
	void* c = pool.allocate(60);

	std::cout << a << " " << b << " " << c << " ";

	pool.deallocate(b);

	void* d = pool.allocate(20);
	std::cout << d << "\n";

	// case 4:
	// void* a = pool.allocate(20);
	// void* b = pool.allocate(40);
	// void* c = pool.allocate(60);
	// std::cout << a << " " << b << " " << c << " ";

	// pool.deallocate(a);
	// pool.deallocate(b);

	// void* d = pool.allocate(50);
	// std::cout << d << "\n";

	// case 6:
	// void* a = pool.allocate(20);
	// void* b = pool.allocate(10);
	// void* c = pool.allocate(20);
	// void* d = pool.allocate(10);

	// std::cout << a << " " << b << " " << c << " " << d << "\n";

	// pool.deallocate(b);
	// pool.deallocate(d);
	// pool.deallocate(a);
	// pool.deallocate(c);

	// a = pool.allocate(20);
	// b = pool.allocate(10);
	// c = pool.allocate(20);
	// d = pool.allocate(10);

	// std::cout << a << " " << b << " " << c << " " << d << "\n";
}
