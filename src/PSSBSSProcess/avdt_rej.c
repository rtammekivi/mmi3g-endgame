/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

struct avdt_msg {
    unsigned char f0[4];
    void *data;
    unsigned char f8[4];
    unsigned short sig;
    unsigned char fe[6];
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
    void *p;
    unsigned char b[20];
};

void avdt_sepReset(struct avdt_sep *s, unsigned char err, void *p, unsigned short len, void *data) __asm__("FUN_0821deb4");
int avdt_connSend(struct avdt_conn *c, unsigned char op, struct avdt_sep *s, unsigned char seid) __asm__("FUN_0821d230");

void avdt_rejected(struct avdt_conn *c, struct avdt_msg *m) __asm__("FUN_0821df64");

void avdt_rejected(struct avdt_conn *c, struct avdt_msg *m)
{
    struct avdt_rev ev;

    ev.c = c;
    ev.sep = c->sep;
    ev.len = 0;
    ev.data = m->data;
    ev.err = m->p[0];
    if (ev.err == 0)
        ev.err = 25;
    switch (m->sig) {
    case 1:
        ev.type = 5;
        break;
    case 2:
        ev.type = 7;
        break;
    case 3:
        ev.b[0] = m->p[0];
        if (ev.sep->used <= 1)
            avdt_sepReset(c->sep, m->p[1], ev.b, 20, m->data);
        return;
    case 4:
        ev.type = 9;
        break;
    case 5:
        ev.b[0] = m->p[0];
        ev.type = 18;
        ev.err = m->p[1];
        if (ev.err == 0)
            ev.err = 25;
        ev.p = ev.b;
        ev.len = 20;
        goto out;
    case 6:
        ev.sep->f80 = m->p[0];
        avdt_connSend(c, 10, ev.sep, ev.sep->fb);
        return;
    case 7:
        ev.err = m->p[1];
        if (ev.err == 0)
            ev.err = 25;
        ev.type = 15;
        break;
    case 8:
        ev.data = (void *)25;
        ev.sep->used = 2;
        ev.type = 13;
        break;
    case 9:
        ev.err = m->p[1];
        if (ev.err == 0)
            ev.err = 25;
        ev.type = 16;
        break;
    case 10:
        ev.type = 21;
        break;
    case 11:
        ev.type = 20;
        break;
    default:
        goto out;
    }
out:
    c->cb(c, (struct avdt_cev *)&ev);
}

void avdt_timeout(struct avdt_conn *c, struct avdt_msg *m) __asm__("FUN_0821e0b4");

void avdt_timeout(struct avdt_conn *c, struct avdt_msg *m)
{
    struct avdt_rev ev;

    ev.c = c;
    ev.sep = c->sep;
    ev.len = 0;
    ev.data = (void *)16;
    ev.err = 0xff;
    switch (m->buf->sig) {
    case 1:
        ev.type = 5;
        break;
    case 2:
        ev.type = 7;
        break;
    case 3:
        ev.b[0] = 0xff;
        if (ev.sep->used <= 1)
            avdt_sepReset(c->sep, 0xff, ev.b, 20, m->data);
        return;
    case 4:
        ev.type = 9;
        break;
    case 5:
        ev.b[0] = 0xff;
        ev.type = 18;
        ev.p = ev.b;
        ev.len = 20;
        goto out;
    case 6:
        ev.sep->f80 = m->p[0];
        avdt_connSend(ev.sep->conn, 10, ev.sep, ev.sep->fb);
        ev.type = 11;
        return;
    case 7:
        ev.type = 15;
        break;
    case 8:
        ev.type = 13;
        break;
    case 9:
        ev.type = 16;
        break;
    case 10:
        ev.type = 21;
        break;
    case 11:
        ev.type = 20;
        break;
    default:
        goto out;
    }
out:
    c->cb(c, (struct avdt_cev *)&ev);
}
