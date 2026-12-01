/* asmtree-cflags: -gcc=nto2.95 -qnx -O1 -fno-delayed-branch -nopad */
#include "f3s_mtd.h"

void writemem8(volatile void *ptr, F3S_BASETYPE value)
{
	*(unsigned char *)ptr = value;
}

F3S_BASETYPE readmem8(volatile void *ptr)
{
	return (*(unsigned char *)ptr);
}

void writemem16(volatile void *ptr, F3S_BASETYPE value)
{
	*(unsigned short *)ptr = value;
}

F3S_BASETYPE readmem16(volatile void *ptr)
{
	return (*(unsigned short *)ptr);
}

void writemem32(volatile void *ptr, F3S_BASETYPE value)
{
	*(unsigned int *)ptr = value;
}

F3S_BASETYPE readmem32(volatile void *ptr)
{
	return (*(unsigned int *)ptr);
}

void writemem64(volatile void *ptr, F3S_BASETYPE value)
{
	*(unsigned long long *)ptr = value;
}

F3S_BASETYPE readmem64(volatile void *ptr)
{
	return (*(unsigned long long *)ptr);
}

void write_value(volatile void *ptr, intunion_t *value)
{
	if (flashcfg.bus_width == 1)
		writemem(ptr, value->w8);
	else if (flashcfg.bus_width == 2)
		writemem(ptr, value->w16);
	else if (flashcfg.bus_width == 4)
		writemem(ptr, value->w32);
	else if (flashcfg.bus_width == 8)
		writemem(ptr, value->w64);
}

void send_command(volatile void *ptr, F3S_BASETYPE command)
{
	writemem(ptr, (F3S_BASETYPE)(command * flashcfg.device_mult));
}
