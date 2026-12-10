#include "scp.h"

typedef struct Found {
    int a[2];
    int value;
} Found;

int sCfg_Find(void *a, const char *name, Found **found) __asm__("FUN_0000beac");
int sCfg_Lookup(void *a, const char *name, int *out) __asm__("FUN_0000c1d8");

int sCfg_Lookup(void *a, const char *name, int *out)
{
    int ret = 0;
    Found *found = NULL;

    if (a == NULL) {
        ret = 2;
    } else if (name == NULL) {
        ret = 2;
    } else if (*name == 0) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else {
        *out = ret;
        ret = sCfg_Find(a, name, &found);
        if (ret == 0) {
            *out = found->value;
        }
    }
    return ret;
}
