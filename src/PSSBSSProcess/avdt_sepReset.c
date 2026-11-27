/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

void avdt_sepReset(struct avdt_sep *s, unsigned char err, void *p, unsigned short len, void *data) __asm__("FUN_0821deb4");

void avdt_sepReset(struct avdt_sep *s, unsigned char err, void *p, unsigned short len, void *data)
{
    struct avdt_cev ev;

    s->used = 0;
    bt_memset(&s->d1, 0, sizeof(s->d1));
    bt_memset(&s->d2, 0, sizeof(s->d2));
    s->d1.p = s->b1;
    s->d2.p = s->b2;
    bt_memset(&s->d3, 0, 24);
    s->d4.p = s->b4;
    s->d3.p = s->b3;
    s->f80 = 0;
    ev.c = s->conn;
    ev.type = 13;
    ev.data = data;
    ev.f14 = err;
    ev.sep = s;
    ev.p = p;
    ev.len = len;
    if (s->conn != 0) {
        s->conn->cb(s->conn, &ev);
        s->conn = 0;
    }
}
