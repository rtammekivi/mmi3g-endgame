/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"
#include "byteorder.h"

struct avdt_rxev {
    unsigned char type;
    unsigned char f1[3];
    void *data;
    unsigned char label;
    unsigned char mtype;
    unsigned char fa[2];
    unsigned short sig;
    unsigned char more;
    unsigned char ff;
    unsigned short len;
    unsigned char f12[2];
    struct avdt_buf *buf;
    unsigned char *p;
};

struct avdt_rev {
    unsigned char type;
    unsigned char f1[3];
    struct avdt_conn *c;
    struct avdt_sep *sep;
    unsigned short len;
    unsigned char fe[2];
    void *data;
    unsigned char err;
    unsigned char f15[3];
    union {
        void *p;
    };
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");

int avdt_rxConfig(struct avdt_conn *c, struct avdt_sep *s, struct avdt_rxev *e, int reconf) __asm__("FUN_0821daf8");

int avdt_rxConfig(struct avdt_conn *c, struct avdt_sep *s, struct avdt_rxev *e, int reconf)
{
    struct avdt_rev ev;
    unsigned short left = e->len;
    unsigned short n;
    unsigned char i;
    struct dl *x;
    unsigned short id;

    c->rp = e->p;
    ev.err = 0;
    ev.data = e->data;
    ev.c = c;
    ev.sep = s;
    s->d4.id = 0;
    s->d4.len = 0;
    while (left != 0) {
        n = (unsigned short)(c->need - c->have) < left ? (unsigned short)(c->need - c->have) : left;
        i = c->have;
        while (n != 0) {
            c->buf[i] = *c->rp++;
            left--;
            c->have++;
            n--;
            i++;
        }
        if (c->have != c->need)
            continue;
        switch (c->state) {
        case 0:
            if (reconf == 0)
                s->fb = c->buf[1] >> 2;
            else
                c->need = 2;
            c->state++;
            break;
        case 1:
            c->need = c->buf[1];
            c->tlv.cat = c->buf[0];
            c->state++;
            if (c->need != 0)
                break;
        case 2:
            switch (c->tlv.cat) {
            case 1:
                if (reconf != 0) {
                    c->rsp->p[0] = c->tlv.cat;
                    c->rsp->p[1] = 26;
                    c->rsp->len = 2;
                    c->have = 0;
                    c->state = 0;
                    return 0;
                }
                if (c->need != 0) {
                    c->rsp->p[0] = c->tlv.cat;
                    c->rsp->p[1] = 35;
                    c->rsp->len = 2;
                    c->have = 0;
                    c->state = 0;
                    return 0;
                }
                break;
            case 7:
                if (s->codec->type == c->buf[1]) {
                    s->d3.type = c->buf[1];
                    s->d3.len = c->need - 2 > 6 ? 6 : c->need - 2;
                    bt_memcpy(s->d3.p, &c->buf[2], s->d3.len);
                } else {
                    c->rsp->p[0] = c->tlv.cat;
                    c->rsp->p[1] = 0xc2;
                    c->rsp->len = 2;
                    c->have = 0;
                    c->state = 0;
                    return 0;
                }
                break;
            case 4:
                id = le16_get(c->buf);
                if (c->need > 1 && (unsigned short)(id - 1) <= 1) {
                    for (x = s->caps.next; x != &s->caps; x = x->next) {
                        if (((struct avdt_cap *)x)->id == id) {
                            s->d4.id = le16_get(c->buf);
                            s->d4.len = c->need - 2 > 10 ? 10 : c->need - 2;
                            bt_memcpy(s->d4.p, &c->buf[2], s->d4.len);
                            break;
                        }
                    }
                    if (x == &s->caps) {
                        c->rsp->p[0] = c->tlv.cat;
                        c->rsp->p[1] = 41;
                        c->rsp->len = 2;
                        c->have = 0;
                        c->state = 0;
                        return 0;
                    }
                    break;
                } else {
                    c->rsp->p[0] = c->tlv.cat;
                    c->rsp->p[1] = 39;
                    c->rsp->len = 2;
                    c->have = 0;
                    c->state = 0;
                    return 0;
                }
            case 2:
            case 3:
            case 5:
            case 6:
                c->rsp->p[0] = c->tlv.cat;
                c->rsp->p[1] = 41;
                c->rsp->len = 2;
                c->have = 0;
                c->state = 0;
                return 0;
            default:
                c->rsp->p[0] = c->tlv.cat;
                c->rsp->p[1] = 23;
                c->rsp->len = 2;
                c->have = 0;
                c->state = 0;
                return 0;
            }
            c->state = 1;
            c->need = 2;
            break;
        }
        c->have = 0;
    }
    if (e->more == 0) {
        if (c->state != 1) {
            c->rsp->p[0] = c->tlv.cat;
            if (c->tlv.cat == 1)
                c->rsp->p[1] = 35;
            else
                c->rsp->p[1] = 17;
            c->rsp->len = 2;
            c->have = 0;
            c->state = 0;
            return 0;
        }
        c->state = 0;
        if (reconf != 0)
            ev.type = 17;
        else {
            ev.type = 10;
            s->used = 1;
            s->conn = c;
            dl_unlink(&s->link);
            dl_insertTail(&c->q, &s->link);
        }
        ev.len = 24;
        ev.p = &s->d3;
        c->cb(c, (struct avdt_cev *)&ev);
    }
    return 1;
}
