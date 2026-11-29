#include "mediabt.h"

int timerCallback(void) __asm__("FUN_00009758");
__asm__("\t.hidden\tFUN_00009758");

int timerCallback(void)
{
	timeOutFlalg = 1;
	thread_shutdown = 0;
	return 0;
}
