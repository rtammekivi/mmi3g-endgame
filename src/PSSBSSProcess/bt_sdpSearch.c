/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
int bt_sdpRecMatch(struct bt_sdpRec *r, unsigned char *p) __asm__("FUN_081f8f64");

unsigned short bt_sdpSearch(struct bt_sdpSrv *s, unsigned char *p) __asm__("FUN_081f8fd8");

unsigned short bt_sdpSearch(struct bt_sdpSrv *s, unsigned char *p)
{
    unsigned short cnt = 0;
    struct dl *q;
    unsigned short hl;
    unsigned char *e;
    unsigned char *end;
    int n;

    for (q = (&bt_glob.sdp.recs)->next; q != &bt_glob.sdp.recs; q = q->next) {
        ((struct bt_sdpRec *)q)->mask &= ~s->conn->mask;
        n = sdp_deLen(p, &hl);
        e = p + hl;
        end = e + n;
        for (; e < end; e += hl)
            if (!bt_sdpRecMatch((struct bt_sdpRec *)q, e))
                break;
            else
                e += sdp_deLen(e, &hl);
        if (e == end) {
            ((struct bt_sdpRec *)q)->mask |= s->conn->mask;
            cnt++;
        }
    }
    return cnt;
}
