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

_STD_BEGIN
 #if !_HAS_EXCEPTIONS
void exception::_Raise() const
	{
	if (_Raise_handler != 0)
		(*_Raise_handler)(*this);
	_Doraise();
	_RAISE(*this);
	}

void exception::_Doraise() const
	{
	}
 #endif
_STD_END
