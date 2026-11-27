/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

struct avctp_text {
    unsigned char id;
    unsigned short cs;
    unsigned char len;
    unsigned char *text;
};

struct avctp_attrText {
    unsigned int id;
    unsigned short cs;
    unsigned short len;
    unsigned char *text;
};

struct avctp_rev {
    unsigned char type;
    unsigned char f1[3];
    struct avctp *c;
    int status;
    unsigned char pdu;
    unsigned char fd[3];
    union {
        struct {
            unsigned char cap;
            unsigned char f1[3];
            unsigned char n;
            unsigned char f5[3];
            unsigned char *ids;
        } caps;
        unsigned char mask;
        struct {
            unsigned char n;
            unsigned char f1[3];
            unsigned char *vals;
        } vals;
        struct {
            unsigned char mask;
            unsigned char v[4];
        } cur;
        struct {
            unsigned char n;
            unsigned char f1[3];
            struct avctp_text e[7];
        } text;
        struct {
            unsigned char n;
            unsigned char f1[3];
            struct avctp_attrText e[7];
        } elem;
        struct {
            unsigned int len;
            unsigned int pos;
            unsigned char status;
        } play;
        struct {
            unsigned char id;
            unsigned char f1[3];
            union {
                unsigned char b;
                unsigned int v;
                struct {
                    unsigned char mask;
                    unsigned char v[4];
                } s;
            } u;
        } ntf;
    } u;
};

unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
unsigned int bt_getBE32(unsigned char *p) __asm__("FUN_081ea03e");

static __inline__ void avctp_rspCaps(struct avctp *c, struct avctp_req *r)
{
    struct avctp_rev e;
    unsigned char *p = r->data;
    unsigned char i;

    e.status = 0;
    e.u.caps.cap = p[0];
    if (r->len > 4 && p[0] == 2) {
        e.u.caps.n = p[1];
        e.u.caps.ids = p + 2;
    } else if (r->len > 3 && r->data[0] == 3) {
        e.u.caps.n = 0;
        for (i = 0; i < r->data[1]; i++) {
            int b = r->data[i + 2] - 1;
            if (b < 8)
                e.u.caps.n |= 1 << b;
        }
    } else {
        e.status = 1;
    }
    e.pdu = r->pdu;
    e.c = c;
    e.type = 15;
    c->cb(c, (struct avctp_ev *)&e);
}

static __inline__ void avctp_rspAttrs(struct avctp *c, struct avctp_req *r)
{
    struct avctp_rev e;
    unsigned char i;

    e.u.mask = 0;
    e.status = 0;
    for (i = 0; i < r->data[0]; i++) {
        int b = r->data[i + 1] - 1;
        if (b < 4)
            e.u.mask |= 1 << b;
    }
    e.pdu = r->pdu;
    e.c = c;
    e.type = 15;
    c->cb(c, (struct avctp_ev *)&e);
}

static __inline__ void avctp_rspVals(struct avctp *c, struct avctp_req *r)
{
    struct avctp_rev e;

    e.status = 0;
    e.u.vals.n = r->data[0];
    e.u.vals.vals = r->data + 1;
    e.pdu = r->pdu;
    e.c = c;
    e.type = 15;
    c->cb(c, (struct avctp_ev *)&e);
}

static __inline__ void avctp_rspCur(struct avctp *c, struct avctp_req *r)
{
    struct avctp_rev e;
    unsigned char i;

    e.status = 0;
    e.u.cur.mask = 0;
    for (i = 0; i < r->data[0]; i++) {
        switch (r->data[i * 2 + 1]) {
        case 1:
            e.u.cur.mask |= 1;
            e.u.cur.v[0] = r->data[i * 2 + 2];
            break;
        case 2:
            e.u.cur.mask |= 2;
            e.u.cur.v[1] = r->data[i * 2 + 2];
            break;
        case 3:
            e.u.cur.mask |= 4;
            e.u.cur.v[2] = r->data[i * 2 + 2];
            break;
        case 4:
            e.u.cur.mask |= 8;
            e.u.cur.v[3] = r->data[i * 2 + 2];
            break;
        }
    }
    e.pdu = r->pdu;
    e.c = c;
    e.type = 15;
    c->cb(c, (struct avctp_ev *)&e);
}

static __inline__ void avctp_rspText(struct avctp *c, struct avctp_req *r)
{
    struct avctp_rev e;
    unsigned char n = 0;
    unsigned short pos = 1;
    unsigned char i;
    unsigned char cnt = r->data[0];

    e.status = 0;
    for (i = 0; i < cnt; i++) {
        if (r->data[pos] >= 1 && r->data[pos] <= 4) {
            n++;
            e.u.text.e[i].id = r->data[pos++];
            e.u.text.e[i].cs = bt_getBE16(r->data + pos);
            pos += 2;
            e.u.text.e[i].len = r->data[pos++];
            e.u.text.e[i].text = r->data + pos;
            pos += e.u.text.e[i].len;
        } else {
            pos += r->data[pos + 3] + 4;
        }
    }
    e.u.text.n = n;
    e.pdu = r->pdu;
    e.c = c;
    e.type = 15;
    c->cb(c, (struct avctp_ev *)&e);
}

static __inline__ void avctp_rspElem(struct avctp *c, struct avctp_req *r)
{
    struct avctp_rev e;
    unsigned char n = 0;
    unsigned short pos = 1;
    unsigned char cnt = r->data[0];
    unsigned char i;

    e.status = 0;
    for (i = 0; i < cnt; i++) {
        unsigned char id = bt_getBE32(r->data + pos);
        if (id >= 1 && id <= 7) {
            n++;
            e.u.elem.e[i].id = bt_getBE32(r->data + pos);
            pos += 4;
            e.u.elem.e[i].cs = bt_getBE16(r->data + pos);
            pos += 2;
            e.u.elem.e[i].len = bt_getBE16(r->data + pos);
            pos += 2;
            e.u.elem.e[i].text = r->data + pos;
            pos += e.u.elem.e[i].len;
        } else {
            pos += r->data[pos + 6] + 8;
        }
    }
    e.u.elem.n = n;
    e.pdu = r->pdu;
    e.c = c;
    e.type = 15;
    c->cb(c, (struct avctp_ev *)&e);
}

static __inline__ void avctp_rspPlay(struct avctp *c, struct avctp_req *r)
{
    struct avctp_rev e;

    e.status = 0;
    e.u.play.len = bt_getBE32(r->data);
    e.u.play.pos = bt_getBE32(r->data + 4);
    e.u.play.status = r->data[8];
    e.pdu = r->pdu;
    e.c = c;
    e.type = 15;
    c->cb(c, (struct avctp_ev *)&e);
}

static __inline__ void avctp_rspNotify(struct avctp *c, struct avctp_req *r, unsigned char type)
{
    struct avctp_rev e;
    unsigned char i;

    e.status = 0;
    e.u.ntf.id = r->data[0];
    switch (r->data[0]) {
    case 2:
    case 5:
        e.u.ntf.u.v = bt_getBE32(r->data + 1);
        break;
    case 1:
    case 6:
    case 7:
        e.u.ntf.u.b = r->data[1];
        break;
    case 3:
    case 4:
        break;
    case 8:
        e.u.ntf.u.s.mask = 0;
        for (i = 0; i < r->data[1]; i++) {
            switch (r->data[i * 2 + 2]) {
            case 1:
                e.u.ntf.u.s.mask |= 1;
                e.u.ntf.u.s.v[0] = r->data[i * 2 + 3];
                break;
            case 2:
                e.u.ntf.u.s.mask |= 2;
                e.u.ntf.u.s.v[1] = r->data[i * 2 + 3];
                break;
            case 3:
                e.u.ntf.u.s.mask |= 4;
                e.u.ntf.u.s.v[2] = r->data[i * 2 + 3];
                break;
            case 4:
                e.u.ntf.u.s.mask |= 8;
                e.u.ntf.u.s.v[3] = r->data[i * 2 + 3];
                break;
            }
        }
        break;
    default:
        e.status = 1;
        break;
    }
    e.pdu = r->pdu;
    e.c = c;
    if (type == 15)
        e.type = 15;
    else
        e.type = 16;
    c->cb(c, (struct avctp_ev *)&e);
}

void avctp_vendorRsp(struct avctp *c, unsigned char type) __asm__("FUN_08221058");

void avctp_vendorRsp(struct avctp *c, unsigned char type)
{
    struct avctp_rev ev;
    struct avctp_req *r = &c->rsp;

    if (type == 9 || type == 15 || type == 12 || type == 13) {
        ev.status = 0;
        switch (r->pdu) {
        case 0x10:
            avctp_rspCaps(c, r);
            return;
        case 0x11:
            avctp_rspAttrs(c, r);
            return;
        case 0x12:
            avctp_rspVals(c, r);
            return;
        case 0x13:
            avctp_rspCur(c, r);
            return;
        case 0x15:
            avctp_rspText(c, r);
            return;
        case 0x16:
            avctp_rspText(c, r);
            return;
        case 0x20:
            avctp_rspElem(c, r);
            return;
        case 0x30:
            avctp_rspPlay(c, r);
            return;
        case 0x31:
            avctp_rspNotify(c, r, type);
            return;
        case 0x14:
        case 0x17:
        case 0x18:
        case 0x41:
            break;
        default:
            ev.status = 1;
            break;
        }
    } else {
        ev.status = 1;
    }
    ev.pdu = r->pdu;
    ev.c = c;
    ev.type = 15;
    c->cb(c, (struct avctp_ev *)&ev);
}
