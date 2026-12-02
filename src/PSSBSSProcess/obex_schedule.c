/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "dlist.h"

struct obex_rr {
    int f0;
    struct dl clients;
    struct dl servers;
    struct dl *curC;
    struct dl *curS;
};

extern struct obex_rr obex_rr __asm__("d_083d5410");
extern struct dl obex_lists[2] __asm__("d_083d5414");
extern struct dl obex_pool __asm__("d_083d4e5c");

void obex_service(void *o) __asm__("FUN_081e48d8");
void obex_kick(struct obex *o) __asm__("FUN_081e4a9c");

void obex_schedule(struct obex *o, struct dl *buf) __asm__("FUN_081e6074");

void obex_schedule(struct obex *o, struct dl *buf)
{
    struct dl *firstC = obex_rr.curC;
    struct dl *firstS = obex_rr.curS;
    int doneC = 0;
    int doneS = 0;
    struct dl *cur;

    dl_insertTail(&obex_pool, buf);
    do {
        struct dl *h = obex_lists;

        if (h->next == h && h[1].next == &h[1]) {
            obex_service(o);
            break;
        }
        if (o->ch.flags & 1) {
            if ((obex_lists + 1)->next != obex_lists + 1 && !doneS) {
                if (obex_rr.curS == obex_lists + 1)
                    obex_rr.curS = (obex_lists + 1)->next;
                cur = obex_rr.curS;
                if ((obex_rr.curS = cur->next) == firstS)
                    doneS = 1;
            } else if (obex_lists->next != obex_lists && !doneC) {
                if (obex_rr.curC == obex_lists)
                    obex_rr.curC = obex_lists->next;
                cur = obex_rr.curC;
                if ((obex_rr.curC = cur->next) == firstC)
                    doneC = 1;
            } else
                break;
        } else {
            if (obex_lists->next != obex_lists && !doneC) {
                if (obex_rr.curC == obex_lists)
                    obex_rr.curC = obex_lists->next;
                cur = obex_rr.curC;
                if ((obex_rr.curC = cur->next) == firstC)
                    doneC = 1;
            } else if ((obex_lists + 1)->next != obex_lists + 1 && !doneS) {
                if (obex_rr.curS == obex_lists + 1)
                    obex_rr.curS = (obex_lists + 1)->next;
                cur = obex_rr.curS;
                if ((obex_rr.curS = cur->next) == firstS)
                    doneS = 1;
            } else
                break;
        }
        obex_service(cur);
    } while (obex_pool.next != &obex_pool && (!doneS || !doneC));
    obex_kick(o);
}
