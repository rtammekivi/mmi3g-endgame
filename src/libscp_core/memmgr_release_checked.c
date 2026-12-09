#include "scp.h"

int sMemMgr_Release(void *o, char *data) __asm__("FUN_00009288");
int sMemMgr_ReleaseChecked(void *o, char *data) __asm__("FUN_0000b04c");

int sMemMgr_ReleaseChecked(void *o, char *data)
{
    int ret;

    if (o == NULL) {
        ret = 1;
    } else if (data == NULL) {
        ret = 2;
    } else {
        ret = sMemMgr_Release(o, data);
    }
    return ret;
}
