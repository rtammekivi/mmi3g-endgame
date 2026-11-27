#include <cstdlib>
#include <new>

void operator delete(void *ptr) _THROW0()
	{
	if (ptr != 0)
		_CSTD free(ptr);
	}
