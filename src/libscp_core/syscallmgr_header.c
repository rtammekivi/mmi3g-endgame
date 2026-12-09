#include "scp.h"

int sSysCallMgr_CreateHeader(void *a, void *b, void *c, int type, void *d) __asm__("FUN_00035208");

int SysCallMgr_CreateAbrtHeader(void *a, void *b, void *c, void *d)
{
    return sSysCallMgr_CreateHeader(a, b, c, 3, d);
}

int SysCallMgr_CreateCallHeader(void *a, void *b, void *c, void *d)
{
    return sSysCallMgr_CreateHeader(a, b, c, 1, d);
}
