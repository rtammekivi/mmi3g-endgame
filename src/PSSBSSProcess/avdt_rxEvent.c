/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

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

struct avdt_info {
    unsigned char seid;
    int inuse;
    unsigned char media;
    unsigned char tsep;
};

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int avdt_chSend(void *ch, struct avdt_buf *b) __asm__("FUN_08222ee0");
int avdt_connSend(struct avdt_conn *c, unsigned char op, struct avdt_sep *s, unsigned char seid) __asm__("FUN_0821d230");
void avdt_capsEncode(struct avdt_buf *b, struct avdt_sep *s, unsigned char sig) __asm__("FUN_0821d4e0");
struct avdt_sep *avdt_sepFind(struct avdt_conn *c, unsigned char seid) __asm__("FUN_0821d8ec");
void avdt_rxParse(struct avdt_conn *c, struct avdt_rxev *e, int rsp) __asm__("FUN_0821d958");
int avdt_rxConfig(struct avdt_conn *c, struct avdt_sep *s, struct avdt_rxev *e, int reconf) __asm__("FUN_0821daf8");
void avdt_sepReset(struct avdt_sep *s, unsigned char err, void *p, unsigned short len, void *data) __asm__("FUN_0821deb4");
void avdt_rejected(struct avdt_conn *c, struct avdt_rxev *e) __asm__("FUN_0821df64");
void avdt_timeout(struct avdt_conn *c, struct avdt_rxev *e) __asm__("FUN_0821e0b4");
int avdt_lnkClose(struct avdt_lnk *l) __asm__("FUN_0821d0ac");
int avdt_lnkConnect(struct avdt_lnk *l, void *addr, int b) __asm__("FUN_0821d0e0");
void avdt_sepInsert(struct avdt_sep *s) __asm__("FUN_0821d174");

void avdt_rxEvent(void *ch, struct avdt_rxev *e) __asm__("FUN_0821e1a8");

#define CSEP(c) (*(struct avdt_sep **)&(c)->fac)

static inline int avdt_rxStart(struct avdt_conn *c, struct avdt_rxev *e)
{
    unsigned char i = 0;
    unsigned short n;
    struct avdt_rev ev;

    n = e->len;
    c->rp = e->p;
    c->pend = 0;
    c->rsp->type = 0;
    c->pend = e->len;
    while (n-- != 0) {
        ev.data = e->data;
        ev.err = 0;
        ev.type = 14;
        ev.c = c;
        ev.sep = avdt_sepFind(c, e->p[i++] >> 2);
        if (ev.sep == 0) {
            c->rsp->p[0] = e->p[i - 1];
            c->rsp->p[1] = 18;
            c->rsp->len = 2;
            c->pend = 0;
            return 0;
        }
        if (ev.sep->used != 2) {
            c->rsp->p[0] = e->p[i - 1];
            c->rsp->p[1] = 49;
            c->rsp->len = 2;
            c->pend = 0;
            return 0;
        }
        ev.len = 0;
        c->cb(c, (struct avdt_cev *)&ev);
    }
    return 1;
}

static inline int avdt_rxSuspend(struct avdt_conn *c, struct avdt_rxev *e)
{
    unsigned char i = 0;
    unsigned short n;
    struct avdt_rev ev;

    n = e->len;
    c->rp = e->p;
    while (n-- != 0) {
        ev.sep = avdt_sepFind(c, e->p[i++] >> 2);
        if (ev.sep == 0) {
            c->rsp->p[0] = e->p[i - 1];
            c->rsp->p[1] = 18;
            c->rsp->len = 2;
            return 0;
        }
        if (ev.sep->used != 3) {
            c->rsp->p[0] = e->p[i - 1];
            c->rsp->p[1] = 49;
            c->rsp->len = 2;
            return 0;
        }
        ev.sep->used = 2;
        ev.type = 16;
        ev.err = 0;
        ev.len = 0;
        ev.c = c;
        c->cb(c, (struct avdt_cev *)&ev);
    }
    return 1;
}

static inline void avdt_rxCmd(struct avdt_conn *c, struct avdt_rxev *e)
{
    struct avdt_sep *s = 0;
    int rtype = 3;
    int send = 1;
    unsigned char i = 0;
    struct avdt_buf *b;
    struct avdt_rev ev;
    struct dl *x;

    if (avdt_free.next == &avdt_free)
        return;
    b = (struct avdt_buf *)dl_removeHead(&avdt_free);
    c->rsp = b;
    if (c->busy == 1 && e->sig == 0) {
        c->busy = 0;
        send = 0;
    } else {
        if (e->sig == 1)
            s = (struct avdt_sep *)avdt.seps.next;
        else if (c->fb8 == 0) {
            s = avdt_sepFind(c, e->p[0] >> 2);
            CSEP(c) = s;
        } else
            s = CSEP(c);
        ev.data = e->data;
        switch (e->sig) {
        case 1:
            if (e->len != 0) {
                b->p[0] = 17;
                b->len = 1;
                break;
            }
            b->len = 0;
            for (; &s->link != &avdt.seps; s = (struct avdt_sep *)s->link.next) {
                b->p[i] = s->seid << 2;
                if (s->used != 0)
                    b->p[i] |= 2;
                b->p[i + 1] = s->f8 << 4;
                b->p[i + 1] |= s->f9 << 3;
                b->len += 2;
                rtype = 2;
                i += 2;
            }
            for (x = avdt_conns.next; x != &avdt_conns; x = x->next) {
                for (s = (struct avdt_sep *)((struct avdt_conn *)x)->q.next; &s->link != &((struct avdt_conn *)x)->q;
                     s = (struct avdt_sep *)s->link.next) {
                    b->p[i] = s->seid << 2;
                    if (s->used != 0)
                        b->p[i] |= 2;
                    b->p[i + 1] = s->f8 << 4;
                    b->p[i + 1] |= s->f9 << 3;
                    b->len += 2;
                    rtype = 2;
                    i += 2;
                }
            }
            if (rtype == 3) {
                b->p[0] = 0xc0;
                b->len = 1;
            }
            break;
        case 2:
            if (s == 0) {
                b->p[0] = 18;
                b->len = 1;
            } else if (e->len != 1) {
                b->p[0] = 17;
                b->len = 1;
            } else {
                b->len = 0;
                avdt_capsEncode(b, s, 2);
                rtype = 2;
            }
            break;
        case 4:
            if (s == 0) {
                b->p[0] = 18;
                b->len = 1;
            } else if (e->len != 1) {
                b->p[0] = 17;
                b->len = 1;
            } else {
                b->len = 0;
                avdt_capsEncode(b, s, 4);
                rtype = 2;
            }
            break;
        case 5:
            if (s != 0) {
                if (s->used == 2) {
                    if (c->fb8 == 0) {
                        c->state = 0;
                        c->need = 1;
                        s->d3.type = s->d2.type;
                        s->d3.len = s->d2.len;
                        bt_memcpy(s->d3.p, s->d2.p, s->d2.len);
                        s->d4.id = s->d1.id;
                        s->d4.len = s->d1.len;
                        bt_memcpy(s->d4.p, s->d4.p, s->d1.len);
                    }
                    if (avdt_rxConfig(c, s, e, 1) != 0)
                        send = 0;
                } else {
                    b->p[0] = e->p[1];
                    b->p[1] = 20;
                    b->len = 2;
                }
            } else {
                b->p[0] = e->p[1];
                b->p[1] = 18;
                b->len = 2;
            }
            break;
        case 3:
            if (s != 0) {
                if (s->used == 0) {
                    if (c->fb8 == 0) {
                        c->state = 0;
                        c->need = 2;
                        s->d3.type = s->d2.type;
                        s->d3.len = s->d2.len;
                        bt_memcpy(s->d3.p, s->d2.p, s->d2.len);
                        s->d4.id = s->d1.id;
                        s->d4.len = s->d1.len;
                        bt_memcpy(s->d4.p, s->d4.p, s->d1.len);
                    }
                    if (avdt_rxConfig(c, s, e, 0) != 0)
                        send = 0;
                } else {
                    b->p[0] = e->p[2];
                    b->p[1] = 19;
                    b->len = 2;
                }
            } else {
                b->p[0] = e->p[2];
                b->p[1] = 18;
                b->len = 2;
            }
            break;
        case 6:
            if (s == 0) {
                b->p[0] = 18;
                b->len = 1;
            } else if (e->len != 1) {
                b->p[0] = 17;
                b->len = 1;
            } else if (s->used == 1) {
                rtype = 2;
                b->len = 0;
                s->used = 2;
            } else {
                b->p[0] = 49;
                b->len = 1;
            }
            break;
        case 7:
            if (avdt_rxStart(c, e))
                send = 0;
            break;
        case 8:
            if (s == 0) {
                b->p[0] = 18;
                b->len = 1;
            } else if (e->len != 1) {
                b->p[0] = 17;
                b->len = 1;
            } else if ((unsigned char)(s->used - 2) <= 1) {
                ev.type = 12;
                rtype = 2;
                ev.err = 0;
                ev.len = 0;
                ev.c = c;
                ev.sep = s;
                c->cb(c, (struct avdt_cev *)&ev);
                b->len = 0;
            } else {
                b->p[0] = 49;
                b->len = 1;
            }
            break;
        case 9:
            if (avdt_rxSuspend(c, e)) {
                rtype = 2;
                b->len = 0;
            }
            break;
        case 10:
            if (s == 0) {
                b->p[0] = 18;
                b->len = 1;
            } else if (e->len != 1)
                send = 0;
            else {
                unsigned char st = s->used;

                if (st == 1) {
                    dl_unlink(&s->link);
                    avdt_sepInsert(s);
                }
                rtype = 2;
                b->len = 0;
                s->used = 5;
                ev.type = 21;
                ev.err = 0;
                ev.len = 0;
                ev.c = c;
                ev.sep = s;
                c->cb(c, (struct avdt_cev *)&ev);
                if (st == 1)
                    avdt_sepReset(ev.sep, ev.sep->f80, 0, 0, e->data);
            }
            break;
        case 11:
            if (s != 0) {
                if ((unsigned char)(s->used - 1) <= 2) {
                    send = 0;
                    ev.err = 0;
                    ev.p = e->p;
                    ev.len = e->len;
                    ev.type = 19;
                    ev.c = c;
                    ev.sep = s;
                    c->cb(c, (struct avdt_cev *)&ev);
                } else {
                    b->p[0] = 49;
                    b->len = 1;
                }
            } else {
                b->p[0] = 18;
                b->len = 1;
            }
            break;
        default:
            rtype = 0;
            b->len = 0;
            e->sig = 0;
            break;
        }
    }
    if (send != 0) {
        b->type = rtype;
        b->fa = 0;
        b->f15 = 1;
        b->sig = e->sig;
        if (rtype == 3 && e->more != 0) {
            c->fb8 = 2;
            return;
        }
        c->sep = s;
        b->label = c->rlabel;
        if (avdt_chSend(c->ch, b) == 2)
            return;
    }
    dl_insertTail(&avdt_free, &b->link);
}

static inline void avdt_rxDiscover(struct avdt_conn *c, struct avdt_rxev *e)
{
    struct avdt_rev ev;
    struct avdt_info info;
    unsigned short left = e->len;
    unsigned short n;
    unsigned char i;

    c->rp = e->p;
    ev.data = e->data;
    ev.err = 0;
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
        ev.type = 4;
        ev.c = c;
        info.seid = (c->buf[0] & 0xfc) >> 2;
        info.inuse = (c->buf[0] & 2) >> 1;
        info.media = c->buf[1] >> 4;
        info.tsep = (c->buf[1] & 8) >> 3;
        ev.p = &info;
        ev.len = 12;
        c->cb(c, (struct avdt_cev *)&ev);
        c->have = 0;
    }
    if (e->more == 0) {
        ev.type = 5;
        ev.len = 0;
        c->cb(c, (struct avdt_cev *)&ev);
    }
}

static inline void avdt_rxRsp(struct avdt_conn *c, struct avdt_rxev *e)
{
    struct avdt_rev ev;
    int r;

    ev.c = c;
    ev.sep = c->sep;
    ev.len = 0;
    ev.data = e->data;
    ev.err = 0;
    switch (e->sig) {
    case 1:
        if (c->fb8 == 0) {
            c->state = 0;
            c->need = 2;
        }
        avdt_rxDiscover(c, e);
        break;
    case 2:
        if (c->fb8 == 0) {
            c->state = 0;
            c->need = 2;
        }
        avdt_rxParse(c, e, 0);
        break;
    case 3:
        if (e->more == 0) {
            ev.sep->d1.id = ev.sep->d4.id;
            ev.sep->d1.len = ev.sep->d4.len;
            bt_memcpy(ev.sep->d1.p, ev.sep->d4.p, ev.sep->d4.len);
            ev.sep->d2.type = ev.sep->d3.type;
            ev.sep->d2.len = ev.sep->d3.len;
            bt_memcpy(ev.sep->d2.p, ev.sep->d3.p, ev.sep->d3.len);
            c->sep->used = 1;
            dl_unlink(&c->sep->link);
            dl_insertTail(&c->q, &c->sep->link);
            avdt_connSend(c, 6, c->sep, c->sep->fb);
        }
        break;
    case 4:
        if (c->fb8 == 0) {
            c->state = 0;
            c->need = 2;
        }
        avdt_rxParse(c, e, 1);
        break;
    case 5:
        if (e->more == 0) {
            ev.sep->d1.id = ev.sep->d4.id;
            ev.sep->d1.len = ev.sep->d4.len;
            bt_memcpy(ev.sep->d1.p, ev.sep->d4.p, ev.sep->d4.len);
            ev.sep->d2.type = ev.sep->d3.type;
            ev.sep->d2.len = ev.sep->d3.len;
            bt_memcpy(ev.sep->d2.p, ev.sep->d3.p, ev.sep->d3.len);
            ev.type = 18;
            ev.p = &ev.sep->d3;
            ev.len = 24;
            c->cb(c, (struct avdt_cev *)&ev);
        }
        break;
    case 6:
        if (avdt_lnkConnect(&c->sep->lnk, c->lnk.f8, 0) != 2) {
            c->sep->f80 = 0xff;
            avdt_connSend(c, 10, c->sep, c->sep->fb);
        } else
            c->sep->used = 2;
        break;
    case 8:
        c->sep->used = 4;
        if (avdt_lnkClose(&c->sep->lnk) != 2)
            avdt_lnkClose(&c->lnk);
        break;
    case 7:
        ev.type = 15;
        ev.sep->used = 3;
        c->cb(c, (struct avdt_cev *)&ev);
        break;
    case 9:
        ev.type = 16;
        ev.sep->used = 2;
        c->cb(c, (struct avdt_cev *)&ev);
        break;
    case 10:
        ev.sep->used = 5;
        ev.type = 21;
        c->cb(c, (struct avdt_cev *)&ev);
        r = avdt_lnkBusy(&c->sep->lnk);
        if (r != 0) {
            if (avdt_lnkClose(&c->sep->lnk) != 2)
                avdt_lnkClose(&c->lnk);
        } else {
            dl_unlink(&ev.sep->link);
            avdt_sepInsert(ev.sep);
            if (c->sep->f80 == 0xff)
                c->sep->f80 = 0;
            avdt_sepReset(ev.sep, ev.sep->f80, 0, 0, e->data);
        }
        break;
    case 11:
        ev.p = e->p;
        ev.len = e->len;
        ev.type = 20;
        c->cb(c, (struct avdt_cev *)&ev);
        break;
    }
}

void avdt_rxEvent(void *ch, struct avdt_rxev *e)
{
    struct avdt_conn *c = (struct avdt_conn *)((char *)ch - 20);
    unsigned char b[20];
    struct avdt_rev ev;

    ev.data = e->data;
    switch (e->type) {
    case 0:
        dl_insertTail(&avdt_free, &e->buf->link);
        ev.c = c;
        ev.sep = c->sep;
        ev.len = 0;
        ev.err = 0;
        if (ev.sep == 0)
            return;
        switch (e->buf->sig) {
        case 7:
            if (e->buf->type == 2) {
                ev.type = 15;
                ev.sep->used = 3;
                c->cb(c, (struct avdt_cev *)&ev);
            } else if (e->buf->type == 3) {
                ev.type = 16;
                ev.sep->used = 2;
                c->cb(c, (struct avdt_cev *)&ev);
            }
            break;
        case 11:
            ev.type = 20;
            if (e->buf->type == 2)
                c->cb(c, (struct avdt_cev *)&ev);
            else if (e->buf->type == 3) {
                ev.err = e->buf->p[2];
                c->cb(c, (struct avdt_cev *)&ev);
            }
            break;
        case 5:
            ev.type = 18;
            if (e->buf->type == 2) {
                ev.p = &ev.sep->d3;
                ev.len = 24;
                c->cb(c, (struct avdt_cev *)&ev);
            } else if (e->buf->type == 3) {
                b[0] = e->buf->p[0];
                ev.p = b;
                ev.err = e->buf->p[1];
                ev.len = 20;
                c->cb(c, (struct avdt_cev *)&ev);
            }
            break;
        case 3:
            if (e->buf->type == 3) {
                dl_unlink(&ev.sep->link);
                avdt_sepInsert(ev.sep);
                avdt_sepReset(ev.sep, 0, 0, 0, 0);
            }
            break;
        }
        break;
    case 2:
        dl_insertTail(&avdt_free, &e->buf->link);
        avdt_lnkClose(&c->lnk);
        break;
    case 1:
        avdt_timeout(c, e);
        break;
    case 3:
        if (c->fb8 != 2) {
            c->rlabel = e->label;
            switch (e->mtype) {
            case 0:
                avdt_rxCmd(c, e);
                break;
            case 2:
                if (e->more == 0)
                    c->busy = 0;
                avdt_rxRsp(c, e);
                break;
            case 3:
                if (e->more == 0)
                    c->busy = 0;
                avdt_rejected(c, e);
                break;
            }
            if (e->more != 0)
                c->fb8 = 1;
            else
                c->fb8 = 0;
        } else if (e->more == 0) {
            c->fb8 = 0;
            if (e->mtype == 0) {
                c->sep = CSEP(c);
                c->rsp->label = c->rlabel;
                if (avdt_chSend(c->ch, c->rsp) != 2)
                    dl_insertTail(&avdt_free, &c->rsp->link);
            }
        }
        break;
    case 7:
        if (e->mtype == 0) {
            if (avdt_free.next != &avdt_free) {
                c->rsp = (struct avdt_buf *)dl_removeHead(&avdt_free);
                c->state = 0;
                c->have = 0;
                c->fb8 = 0;
                c->rsp->p[0] = 17;
                c->rsp->len = 1;
                c->rsp->type = 3;
                c->rsp->fa = 0;
                c->rsp->f15 = 1;
                c->rsp->sig = e->sig;
                c->sep = CSEP(c);
                c->rsp->label = c->rlabel;
                if (avdt_chSend(ch, c->rsp) != 2)
                    dl_insertTail(&avdt_free, &c->rsp->link);
            }
        } else
            avdt_lnkClose(&c->lnk);
        break;
    }
}
