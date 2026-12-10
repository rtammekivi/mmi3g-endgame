#include "scp.h"

typedef struct NameFmtOwner {
    int a[5];
    void *text;
} NameFmtOwner;

int dynstring_reset(void *ds);
int dynstring_sprintf(void *ds, const char *format, ...);
int sNameFmt_Set(NameFmtOwner *o, const char *name, unsigned short n, int sub) __asm__("FUN_00023174");

int sNameFmt_Set(NameFmtOwner *o, const char *name, unsigned short n, int sub)
{
    int ret = 0;

    if (o == NULL) {
        ret = 3;
    } else if (dynstring_reset(o->text) != 0) {
        ret = 1;
    } else if (sub == 0) {
        if (dynstring_sprintf(o->text, "%s%d", name, n) != 0) {
            ret = 1;
        }
    } else {
        if (dynstring_sprintf(o->text, "%s%d_%d", name, n, sub) != 0) {
            ret = 1;
        }
    }
    return ret;
}
