/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

int StarRec_PAL_memcmp(const void *a, const void *b, int n) __asm__("FUN_080492ec");

int sdap_uuidCmp(struct sdap_uuid *a, struct sdap_uuid *b) __asm__("FUN_081df090");

int sdap_uuidCmp(struct sdap_uuid *a, struct sdap_uuid *b)
{
    int ret = 1;

    if (a && b && a->type == b->type) {
        switch (a->type) {
        case 0:
            if (a->u.s == b->u.s)
                ret = 0;
            break;
        case 1:
            if (a->u.l == b->u.l)
                ret = 0;
            break;
        case 2:
            if (StarRec_PAL_memcmp(a->u.b, b->u.b, 16) == 0)
                ret = 0;
            break;
        }
    }
    return ret;
}
