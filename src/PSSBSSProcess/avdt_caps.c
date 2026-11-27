/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"
#include "byteorder.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int avdt_cmdSend(struct avdt_conn *c) __asm__("FUN_0821d1d0");

void avdt_capsEncode(struct avdt_buf *b, struct avdt_sep *s, unsigned char sig) __asm__("FUN_0821d4e0");
int avdt_reconfigCmd(struct avdt_conn *c, struct avdt_sep *s, struct avdt_d8 *m, struct avdt_cap *cap) __asm__("FUN_0821d698");
int avdt_setConfigCmd(struct avdt_conn *c, struct avdt_sep *s, struct avdt_d8 *m, struct avdt_cap *cap) __asm__("FUN_0821d7b8");

void avdt_capsEncode(struct avdt_buf *b, struct avdt_sep *s, unsigned char sig)
{
    struct avdt_d8 *m;
    struct avdt_cap *x;

    if (sig != 5) {
        b->p[b->len] = 1;
        b->p[b->len + 1] = 0;
        b->len += 2;
    }
    if (sig == 3 || sig == 5)
        m = &s->d3;
    else if (sig == 4)
        m = &s->d2;
    else
        m = s->codec;
    b->p[b->len] = 7;
    b->p[b->len + 1] = m->len + 2;
    b->p[b->len + 2] = s->f8 << 4;
    b->p[b->len + 3] = m->type;
    bt_memcpy(b->p + b->len + 4, m->p, m->len);
    b->len += m->len + 4;
    if ((unsigned)(sig - 3) <= 2) {
        if (sig == 4)
            x = &s->d1;
        else
            x = &s->d4;
        if (x->id != 0) {
            b->p[b->len] = 4;
            b->p[b->len + 1] = x->len + 2;
            le16_put(b->p + b->len + 2, x->id);
            bt_memcpy(b->p + b->len + 4, x->p, x->len);
            b->len += x->len + 4;
        }
    } else {
        for (x = (struct avdt_cap *)s->caps.next; &x->link != &s->caps; x = (struct avdt_cap *)x->link.next) {
            b->p[b->len] = 4;
            b->p[b->len + 1] = x->len + 2;
            le16_put(b->p + b->len + 2, x->id);
            bt_memcpy(b->p + b->len + 4, x->p, x->len);
            b->len += x->len + 4;
        }
    }
}

int avdt_reconfigCmd(struct avdt_conn *c, struct avdt_sep *s, struct avdt_d8 *m, struct avdt_cap *cap)
{
    int ret = 12;

    if (avdt_free.next != &avdt_free) {
        c->cmd = (struct avdt_buf *)dl_removeHead(&avdt_free);
        c->cmd->p[0] = s->fb << 2;
        c->cmd->len = 1;
        c->cmd->type = 0;
        c->cmd->fa = 0;
        c->cmd->f15 = 1;
        c->cmd->sig = 5;
        if (cap != 0) {
            s->d4.id = cap->id;
            s->d4.len = cap->len > 10 ? 10 : cap->len;
            bt_memcpy(s->d4.p, cap->p, cap->len);
        } else {
            s->d4.id = 0;
            s->d4.len = 0;
        }
        s->d3.type = m->type;
        s->d3.len = m->len > 6 ? 6 : m->len;
        bt_memcpy(s->d3.p, m->p, m->len);
        avdt_capsEncode(c->cmd, s, 5);
        c->sep = s;
        ret = avdt_cmdSend(c);
        if (ret != 2)
            dl_insertTail(&avdt_free, &c->cmd->link);
    }
    return ret;
}

int avdt_setConfigCmd(struct avdt_conn *c, struct avdt_sep *s, struct avdt_d8 *m, struct avdt_cap *cap)
{
    int ret = 12;

    if (avdt_free.next != &avdt_free) {
        c->cmd = (struct avdt_buf *)dl_removeHead(&avdt_free);
        c->cmd->p[0] = s->fb << 2;
        c->cmd->p[1] = s->seid << 2;
        c->cmd->len = 2;
        c->cmd->type = 0;
        c->cmd->fa = 0;
        c->cmd->f15 = 1;
        c->cmd->sig = 3;
        if (cap != 0) {
            s->d4.id = cap->id;
            s->d4.len = cap->len > 10 ? 10 : cap->len;
            bt_memcpy(s->d4.p, cap->p, cap->len);
        } else {
            s->d4.id = 0;
            s->d4.len = 0;
        }
        s->d3.type = m->type;
        s->d3.len = m->len > 6 ? 6 : m->len;
        bt_memcpy(s->d3.p, m->p, m->len);
        s->conn = c;
        avdt_capsEncode(c->cmd, s, 3);
        c->sep = s;
        ret = avdt_cmdSend(c);
        if (ret != 2)
            dl_insertTail(&avdt_free, &c->cmd->link);
    }
    return ret;
}
