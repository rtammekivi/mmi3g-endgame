#include "scp.h"

typedef struct Found2 {
    int a[2];
    struct Found2 *inner;
} Found2;

int sCfg_Find2(void *a, const char *name, Found2 **found) __asm__("FUN_0000bf54");
int sCfg_Lookup2(void *a, const char *name, int *out) __asm__("FUN_0000c438");

int sCfg_Lookup2(void *a, const char *name, int *out)
{
    int ret = 0;
    Found2 *found = NULL;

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
        ret = sCfg_Find2(a, name, &found);
        if (ret == 0) {
            *out = *(int *)((char *)found->inner + 8);
        }
    }
    return ret;
}
