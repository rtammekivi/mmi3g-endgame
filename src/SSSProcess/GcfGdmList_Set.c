/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "GcfGdmList.h"

void GcfGdmList_Set(struct GdmList *l, struct GdmListItem *head, int f12) __asm__("FUN_0804f2bc");

void GcfGdmList_Set(struct GdmList *l, struct GdmListItem *head, int f12)
{
    if (l != 0) {
        l->head = (int)head;
        l->f12 = f12;
    }
}
