#include <new>

void operator delete[](void *ptr) _THROW0()
	{
	operator delete(ptr);
	}
