/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

unsigned char avdt_connSend(struct avdt_conn *c, int op, void *a, int b) __asm__("FUN_0821d230");
unsigned char avdt_connConfig(struct avdt_conn *c, struct avdt_sep *s, void *cfg, struct avdt_cap *cap) __asm__("FUN_0821d7b8");
struct avdt_cap *avdt_capFind(struct avdt_sep *s, unsigned short id) __asm__("FUN_0821be64");
int avdt_chSend(void *ch, struct avdt_buf *b) __asm__("FUN_08222ee0");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

int avdt_sepRemove(struct avdt_sep *s) __asm__("FUN_0821c2cc");
int avdt_suspend(struct avdt_conn *c) __asm__("FUN_0821c338");
int avdt_abort(struct avdt_conn *c, unsigned char e) __asm__("FUN_0821c38c");
int avdt_setConfig(struct avdt_conn *c, struct avdt_sep *s, unsigned char rseid, void *cfg, struct avdt_cap *cap) __asm__("FUN_0821c3e4");
int avdt_setConfigRsp(struct avdt_conn *c, struct avdt_sep *s, unsigned char err, unsigned char cat) __asm__("FUN_0821c4c0");

int avdt_sepRemove(struct avdt_sep *s)
{
    int ret = 0;

    if (s == 0)
        return 18;
    if (dl_contains(&avdt.seps, &s->link) != 0) {
        if (s->used == 0) {
            s->caps.next = s->caps.prev = &s->caps;
            dl_unlink(&s->link);
            avdt.nseps--;
        } else
            ret = 11;
    } else {
        ret = 13;
    }
    return ret;
}

int avdt_suspend(struct avdt_conn *c)
{
    if (c == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) == 0)
        return 13;
    if (avdt_lnkBusy(&c->lnk) == 0)
        return 17;
    return avdt_connSend(c, 1, 0, 0);
}

int avdt_abort(struct avdt_conn *c, unsigned char e)
{
    if (c == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) == 0)
        return 13;
    if (avdt_lnkBusy(&c->lnk) == 0)
        return 17;
    return avdt_connSend(c, 2, 0, e);
}

int avdt_setConfig(struct avdt_conn *c, struct avdt_sep *s, unsigned char rseid, void *cfg, struct avdt_cap *cap)
{
    if (c == 0)
        return 18;
    if (s == 0)
        return 18;
    if (cfg == 0)
        return 18;
    if (dl_contains(&avdt.conns, &c->link) == 0)
        return 13;
    if (dl_contains(&avdt.seps, &s->link) == 0)
        return 13;
    if (avdt_lnkBusy(&c->lnk) == 0)
        return 17;
    if (s->used == 0) {
        s->fb = rseid;
        if (cap != 0 && avdt_capFind(s, cap->id) == 0)
            return 18;
        return avdt_connConfig(c, s, cfg, cap);
    }
    if (s->used == 1)
        return avdt_connSend(c, 6, s, s->fb);
    return 5;
}

int avdt_setConfigRsp(struct avdt_conn *c, struct avdt_sep *s, unsigned char err, unsigned char cat)
{
    int ret;

    if (c == 0)
        return 18;
    if (s == 0)
        return 18;
    ret = 17;
    if (s->conn == 0)
        goto out;
    ret = 13;
    if (dl_contains(&avdt_conns, &c->link) == 0)
        goto out;
    if (dl_contains(&c->q, &s->link) == 0)
        goto out;
    ret = 5;
    if (s->used == 0)
        goto out;
    c->sep = s;
    if (err == 0) {
        ret = 12;
        if (avdt_free.next == &avdt_free)
            goto out;
        c->rsp = (struct avdt_buf *)dl_removeHead(&avdt_free);
        s->d1.id = s->d4.id;
        s->d1.len = s->d4.len;
        bt_memcpy(s->d1.p, s->d4.p, s->d4.len);
        s->d2.type = s->d3.type;
        s->d2.len = s->d3.len;
        bt_memcpy(s->d2.p, s->d3.p, s->d3.len);
        c->rsp->type = 2;
        c->rsp->f15 = 1;
        c->rsp->sig = 3;
        c->rsp->len = err;
        c->rsp->label = c->rlabel;
        ret = avdt_chSend(c->ch, c->rsp);
        if (ret == 2)
            s->used = 1;
        else
            dl_insertTail(&avdt_free, &c->rsp->link);
    } else {
        ret = 12;
        if (avdt_free.next == &avdt_free)
            goto out;
        c->rsp = (struct avdt_buf *)dl_removeHead(&avdt_free);
        c->rsp->type = 3;
        c->rsp->f15 = 1;
        c->rsp->sig = 3;
        c->rsp->p[0] = cat;
        c->rsp->p[1] = err;
        c->rsp->len = 2;
        c->rsp->label = c->rlabel;
        ret = avdt_chSend(c->ch, c->rsp);
        if (ret != 2)
            dl_insertTail(&avdt_free, &c->rsp->link);
    }
out:
    return ret;
}
