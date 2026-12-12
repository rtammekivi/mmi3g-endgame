#include <cstdlib>
#include <new>

void *operator new(_CSTD size_t size) _THROW1(_XSTD bad_alloc)
	{
	void *p;
	while ((p = _CSTD malloc(size)) == 0)
		{
		if (_STD _New_hand == 0)
			{
			static const _XSTD bad_alloc nomem;
			_RAISE(nomem);
			}
		else
			(*_STD _New_hand)();
		}
	return (p);
	}
