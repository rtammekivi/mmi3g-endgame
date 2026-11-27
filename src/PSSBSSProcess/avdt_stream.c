/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

unsigned char avdt_connSend(struct avdt_conn *c, int op, void *a, int b) __asm__("FUN_0821d230");
unsigned char avdt_connReconfig(struct avdt_conn *c, struct avdt_sep *s, void *cfg, struct avdt_cap *cap) __asm__("FUN_0821d698");
unsigned char avdt_connSecurity(struct avdt_conn *c, struct avdt_sep *s, unsigned char a, unsigned char b) __asm__("FUN_0821d2dc");
unsigned char avdt_connDelay(struct avdt_conn *c, struct avdt_sep *s, unsigned char d) __asm__("FUN_0821d3e8");
unsigned char bt_l2Write(unsigned short cid, struct avdt_pkt *p) __asm__("FUN_08227e14");
struct avdt_cap *avdt_capFind(struct avdt_sep *s, unsigned short id) __asm__("FUN_0821be64");

int avdt_close(struct avdt_sep *s) __asm__("FUN_0821c658");
int avdt_reconfig(struct avdt_sep *s, void *cfg, struct avdt_cap *cap) __asm__("FUN_0821c6e0");
int avdt_security(struct avdt_sep *s, unsigned char a, unsigned char b) __asm__("FUN_0821c784");
int avdt_start(struct avdt_sep *s) __asm__("FUN_0821c804");
int avdt_delayReport(struct avdt_sep *s, unsigned char d) __asm__("FUN_0821c87c");
int avdt_suspendSep(struct avdt_sep *s) __asm__("FUN_0821c8f4");
int avdt_write(struct avdt_sep *s, struct avdt_pkt *p) __asm__("FUN_0821c96c");
void *avdt_connAddr(struct avdt_conn *c) __asm__("FUN_0821c9f0");
int avdt_connOpen(struct avdt_conn *c) __asm__("FUN_0821ca34");
int avdt_sepState(struct avdt_sep *s) __asm__("FUN_0821ca70");

int avdt_close(struct avdt_sep *s)
{
    int ret;

    if (s == 0)
        return 18;
    if (s->conn == 0)
        return 17;
    if (dl_contains(&avdt.conns, &s->conn->link) == 0)
        return 13;
    if (dl_contains(&s->conn->q, &s->link) == 0)
        return 13;
    if ((unsigned char)(s->used - 2) > 1)
        return 1;
    ret = avdt_connSend(s->conn, 8, s, s->fb);
    if (ret == 2)
        s->used = 4;
    return ret;
}

int avdt_reconfig(struct avdt_sep *s, void *cfg, struct avdt_cap *cap)
{
    if (s == 0)
        return 18;
    if (cfg == 0)
        return 18;
    if (s->conn == 0)
        return 17;
    if (dl_contains(&avdt.conns, &s->conn->link) == 0)
        return 13;
    if (dl_contains(&s->conn->q, &s->link) == 0)
        return 13;
    if (s->used != 2)
        return 1;
    if (cap != 0 && avdt_capFind(s, cap->id) == 0)
        return 18;
    return avdt_connReconfig(s->conn, s, cfg, cap);
}

int avdt_security(struct avdt_sep *s, unsigned char a, unsigned char b)
{
    if (s == 0)
        return 18;
    if (s->conn == 0)
        return 17;
    if (dl_contains(&avdt.conns, &s->conn->link) == 0)
        return 13;
    if (dl_contains(&s->conn->q, &s->link) == 0)
        return 13;
    if (s->used != 2)
        return 1;
    return avdt_connSecurity(s->conn, s, a, b);
}

int avdt_start(struct avdt_sep *s)
{
    if (s == 0)
        return 18;
    if (s->conn == 0)
        return 17;
    if (dl_contains(&avdt.conns, &s->conn->link) == 0)
        return 13;
    if (dl_contains(&s->conn->q, &s->link) == 0)
        return 13;
    if (s->used != 2)
        return 1;
    return avdt_connSend(s->conn, 7, s, s->fb);
}

int avdt_delayReport(struct avdt_sep *s, unsigned char d)
{
    if (s == 0)
        return 18;
    if (s->conn == 0)
        return 17;
    if (dl_contains(&avdt.conns, &s->conn->link) == 0)
        return 13;
    if (dl_contains(&s->conn->q, &s->link) == 0)
        return 13;
    if (s->used != 2)
        return 1;
    return avdt_connDelay(s->conn, s, d);
}

int avdt_suspendSep(struct avdt_sep *s)
{
    if (s == 0)
        return 18;
    if (s->conn == 0)
        return 17;
    if (dl_contains(&avdt.conns, &s->conn->link) == 0)
        return 13;
    if (dl_contains(&s->conn->q, &s->link) == 0)
        return 13;
    if (s->used != 3)
        return 1;
    return avdt_connSend(s->conn, 9, s, s->fb);
}

int avdt_write(struct avdt_sep *s, struct avdt_pkt *p)
{
    if (s == 0)
        return 18;
    if (p == 0)
        return 18;
    if (p->data == 0)
        return 18;
    if (s->conn == 0)
        return 17;
    if (dl_contains(&avdt.conns, &s->conn->link) == 0)
        return 13;
    if (dl_contains(&s->conn->q, &s->link) == 0)
        return 13;
    if (s->used != 3)
        return 1;
    return bt_l2Write(s->lnk.cid, p);
}

void *avdt_connAddr(struct avdt_conn *c)
{
    void *ret = 0;

    if (c != 0 && dl_contains(&avdt.conns, &c->link) != 0 && c->lnk.state != 0)
        ret = c->lnk.f8;
    return ret;
}

int avdt_connOpen(struct avdt_conn *c)
{
    int ret = 0;

    if (c != 0 && dl_contains(&avdt.conns, &c->link) != 0)
        ret = c->lnk.state == 5;
    return ret;
}

int avdt_sepState(struct avdt_sep *s)
{
    int ret = 0;

    if (s != 0 && s->conn != 0 && dl_contains(&s->conn->q, &s->link) != 0)
        ret = s->used;
    return ret;
}
