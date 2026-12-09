#include "scp.h"

typedef struct StrHolder {
    int a[6];
    char **list;
    int count;
} StrHolder;

int sStrHolder_Reset(StrHolder *h) __asm__("FUN_00031918");

int sStrHolder_Reset(StrHolder *h)
{
    int ret = 0;
    char **p;

    if (h == NULL) {
        ret = 1;
    } else {
        if (h->list != NULL) {
            for (p = h->list; *p != NULL; p++) {
                internStarRec_PAL_free(*p);
            }
            internStarRec_PAL_free(h->list);
            h->list = NULL;
        }
        h->count = 0;
    }
    return ret;
}
