#include <new>
#include <yvals.h>

_STD_BEGIN
new_handler _New_hand;

new_handler set_new_handler(new_handler pnew) _THROW0()
	{
	_Lockit lock(_LOCK_MALLOC);
	new_handler pold = _New_hand;
	_New_hand = pnew;
	return (pold);
	}
_STD_END
