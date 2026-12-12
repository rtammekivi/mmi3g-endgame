#include <stdio.h>
#include <cstdlib>
#include <exception>

_STD_BEGIN
 #if !_HAS_EXCEPTIONS
static void _Throwprnt(const char *s1, const char *s2)
	{
	fflush(0);
	fputs(s1, stderr);
	fputs(s2 != 0 ? s2 : "unknown", stderr);
	fputs("\n", stderr);
	_CSTD abort();
	}

void _Throw(const exception& ex)
	{
	_Throwprnt("exception: ", ex.what());
	}
 #endif
_STD_END
