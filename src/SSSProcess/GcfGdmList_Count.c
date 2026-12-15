/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "GcfGdmList.h"

int GcfGdmList_Count(struct GdmList *l, int key, int *others)
{
    int n = 0;
    struct GdmListItem *e;
    if (l == 0 || others == 0) {
        n = -1;
    } else {
        *others = 0;
        for (e = (struct GdmListItem *)l->head; e != 0; e = e->next) {
            if (key == e->key) n++; else (*others)++;
        }
    }
    return n;
}
