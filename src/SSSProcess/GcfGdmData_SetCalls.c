/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

int GcfGdm_Hash(const char *name) __asm__("FUN_0804dc84");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);

extern const char str_regf2[] __asm__("s_0811c0ec");

int GcfGdmData_SetCalls(struct GdmData *d, struct GdmCall *calls) __asm__("FUN_0804f198");

int GcfGdmData_SetCalls(struct GdmData *d, struct GdmCall *calls)
{
    int ret = 0;

    if (d == 0 || calls == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait(d->mutex);
        d->calls = calls;
        while (StarRec_PAL_strncmp(str_regf2, calls->name, 4) != 0) {
            calls->id = GcfGdm_Hash(calls->name);
            calls++;
        }
        StarRec_PAL_MutexSignal(d->mutex);
    }
    return ret;
}
