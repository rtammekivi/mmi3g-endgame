#include "mediabt.h"

void addDevice(char *name, int type)
{
	typeRes = internStarRec_PAL_malloc(sizeof(*typeRes));
	typeRes->name = name;
	typeRes->type = type;
	typeRes->next = 0;
	typeRes->prev = lastDevice;
	lastDevice->next = typeRes;
	lastDevice = typeRes;
}

int timerCallback(void) __asm__("FUN_00009758");
__asm__("\t.hidden\tFUN_00009758");

int timerCallback(void)
{
	timeOutFlalg = 1;
	thread_shutdown = 0;
	return 0;
}

#define COND(t) ((t).name != 0 && ret == 5)

int string2Enum(const char *name, int *value, const struct enum_name *table)
{
	int ret = 5;
	int i = 0;

	if (name == 0 || value == 0 || table == 0) {
		ret = 4;
	} else {
		if (__builtin_expect(COND(table[i]), 1)) do {
			if (StarRec_PAL_strcmp(name, table[i].name) == 0) {
				*value = table[i].value;
				ret = 3;
			} else {
				i++;
			}
		} while (COND(table[i]));
	}
	return ret;
}
