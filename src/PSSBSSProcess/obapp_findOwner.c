/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

void *obex_serverCurReq(void *o) __asm__("FUN_081e4f20");
void obapp_findOwner(void *o) __asm__("FUN_08224000");

void obapp_findOwner(void *o)
{
    struct obapp_ent1 *e = o;
    unsigned char i, j;

    for (i = 0; i < 7; i++) {
        if (e->h[i] == 0)
            continue;
        for (j = 0; j < e->h[i]->nitem; j++) {
            if (e->h[i]->item[j] == obex_serverCurReq(o)) {
                e->owner = e->h[i];
                return;
            }
        }
        if (e->h[i]->nitem == 0 && obex_serverCurReq(o) == 0) {
            e->owner = e->h[i];
            return;
        }
    }
}
