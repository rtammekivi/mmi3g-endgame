#include "scp.h"

int sGCFRouter_Query(GCFRouterIf *r, void *b, int *out) __asm__("FUN_000093c0");
int sGCFRouter_Check(GCFRouterIf *r, void *b, int *out) __asm__("FUN_0000b008");

int sGCFRouter_Check(GCFRouterIf *r, void *b, int *out)
{
    int ret = 0;

    if (r == NULL) {
        ret = 1;
    } else if (b == NULL) {
        ret = 2;
    } else if (out == NULL) {
        ret = 2;
    } else if (r->data == NULL) {
        ret = 2;
    } else {
        *out = 0;
        ret = sGCFRouter_Query(r, b, out);
    }
    return ret;
}
