/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obapp.h"

int obex_serverRespond(void *o, unsigned char op) __asm__("FUN_081e4d70");
void obex_serverFinish(void *o) __asm__("FUN_081e5008");
void obapp_findOwner(void *o) __asm__("FUN_08224000");
void obapp_setState(void *o, unsigned char st) __asm__("FUN_082240b0");

void obapp_setState(void *o, unsigned char st)
{
    struct obapp_ent1 *e = o;

    if (e->active == 3 || e->active == 5)
        e->f2a4 = e->f14a < 0;
    if ((unsigned char)(st - 13) > 1 && e->state == 0) {
        obapp_findOwner(e);
        if (st != 1 && e->owner != 0) {
            e->state = 1;
            e->owner->cb(&e->state);
        }
    }
    e->state = st;
    if (e->owner != 0)
        e->owner->cb(&e->state);
    else if (st == 2) {
        obex_serverRespond(o, 0x53);
        obex_serverFinish(e);
    }
}
