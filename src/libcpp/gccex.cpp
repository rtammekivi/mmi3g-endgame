#include <exception>

_STD_BEGIN
_Prhand exception::_Set_raise_handler(_Prhand pnew)
	{
	const _Prhand pold = _Raise_handler;
	_Raise_handler = pnew;
	return (pold);
	}

exception::~exception()
	{
	}

const char *exception::what() const _THROW0()
	{
	return ("");
	}
_STD_END
