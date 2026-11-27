#include <new>

void *operator new[](_CSTD size_t count) _THROW1(_XSTD bad_alloc)
	{
	return (operator new(count));
	}
