/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

struct avctp_rx {
    struct dl link;
    unsigned char label;
    unsigned char ctype;
    unsigned char subunit;
    unsigned char fb;
    unsigned char opcode;
    unsigned char fd[7];
    unsigned short len;
    unsigned char f16[2];
    unsigned char *data;
    int more;
};

struct avctp_chev {
    unsigned char type;
    unsigned char f1[3];
    void *p;
    int f8;
    union {
        struct avctp_rx *rx;
        int arg;
    } u;
};

struct avctp_cev {
    unsigned char type;
    unsigned char f1[3];
    struct avctp *c;
    int f8;
    int fc;
    union {
        struct avctp_rx *rx;
        int arg;
    } u;
    unsigned char f14[0x68 - 0x14];
};

extern const unsigned char avctp_btsig[3] __asm__("d_08390c4c");
extern const unsigned char avctp_company[3] __asm__("d_08390c4c+4");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");
int obex_linkRemove(struct obex_link *l) __asm__("FUN_081e7bb8");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
void bt_timerStart(void *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
int avct_send2(struct avct_chan *c, struct avct_pkt *b) __asm__("FUN_0821b348");
int avctp_disconnect(struct avctp *c) __asm__("FUN_0821f7c0");
void avctp_keyEvent(struct avctp *c, unsigned char label, unsigned short key) __asm__("FUN_0821f93c");
void avctp_kick(struct avctp *c) __asm__("FUN_0821f988");
void avctp_event(struct avctp *c, unsigned char type) __asm__("FUN_0821fdf4");
int avctp_vendorCmd(struct avctp *c, unsigned char ctype) __asm__("FUN_08220100");
void avctp_vendorRsp(struct avctp *c, unsigned char type) __asm__("FUN_08221058");
int avctp_abortContinue(struct avctp *c, unsigned char pdu) __asm__("FUN_0822183c");
int avctp_continue(struct avctp *c, unsigned char pdu) __asm__("FUN_08221878");

static __inline__ int avctp_keyRsp(struct avctp *c, struct avctp_cev *ev)
{
    unsigned char ct = ev->u.rx->ctype;
    unsigned short key;

    if (c->label != c->pkt.f8)
        return 0;
    if (ct < 8 || ct > 10)
        ct = 10;
    switch (c->kstate) {
    case 3:
        if (ev->u.rx->ctype == 9) {
            bt_timerStart(&c->timer, 1000, 1);
            c->kstate = 2;
        } else {
            c->kstate = 5;
        }
        avctp_keyEvent(c, ct, c->keys[c->khead % 15]);
        return 1;
    case 4:
        key = c->keys[(c->khead + 1) % 15];
        c->khead = (c->khead + 2) % 15;
        c->kstate = 1;
        avctp_keyEvent(c, ct, key);
        return 1;
    }
    return 0;
}

static __inline__ int avctp_passThrough(struct avctp *c, struct avctp_cev *ev)
{
    unsigned char *p = ev->u.rx->data;
    int rel = (p[0] & 0x80) != 0;
    unsigned short key;
    struct avct_pkt *pk;

    if ((p[0] & 0x7f) == 0x7e) {
        key = 0x17e;
        if (bt_getBE16(p + 5) != 0)
            key = 0x27e;
    } else {
        key = p[0] & 0x7f;
    }
    pk = &c->tpkt;
    bt_memcpy(pk, ev->u.rx, 32);
    c->tpkt.f9 = 9;
    c->tpkt.f18 = (int)c->tbuf;
    c->tpkt.f14 = ev->u.rx->data[1] + 2;
    c->tbuf[0] = ev->u.rx->data[0];
    c->tbuf[1] = ev->u.rx->data[1];
    if (ev->u.rx->data[1] > 2) {
        c->tbuf[2] = ev->u.rx->data[2];
        c->tbuf[3] = ev->u.rx->data[3];
        c->tbuf[4] = ev->u.rx->data[4];
        c->tbuf[5] = ev->u.rx->data[5];
        c->tbuf[6] = ev->u.rx->data[6];
    }
    switch (c->kstate) {
    case 101:
        if (!rel) {
            c->trc = 9;
            c->tkey = key;
            avctp_event(c, 10);
            c->tpkt.f9 = c->trc;
            if (c->trc == 9) {
                c->kstate = 102;
                bt_timerStart(&c->timer, 300, 1);
            }
        } else if (c->tkey == key) {
            c->tkey = 0xff;
            c->tpkt.f9 = c->trc;
        } else {
            c->tkey = key;
            c->trc = 9;
            avctp_event(c, 10);
            c->tpkt.f9 = c->trc;
            if (c->trc == 9)
                avctp_event(c, 12);
        }
        c->tpkt.len = 0;
        c->tpkt.f8 = c->label;
        if (avct_send2(&c->ch, &c->tpkt) != 2)
            avctp_disconnect(c);
        break;
    case 102:
        if (c->tkey == key) {
            if (rel) {
                avctp_event(c, 12);
                bt_timerStop(&c->timer, 1);
                c->kstate = 101;
            }
            c->tpkt.len = 0;
            c->tpkt.f8 = c->label;
            if (avct_send2(&c->ch, pk) != 2)
                avctp_disconnect(c);
            break;
        }
        avctp_event(c, 12);
        bt_timerStop(&c->timer, 1);
        c->kstate = 101;
        return 0;
    case 103:
        if (c->tkey == key) {
            if (rel) {
                avctp_event(c, 12);
                c->kstate = 101;
                bt_timerStop(&c->timer, 1);
            } else {
                bt_timerStart(&c->timer, 2000, 1);
            }
            c->tpkt.len = 0;
            c->tpkt.f8 = c->label;
            if (avct_send2(&c->ch, &c->tpkt) != 2)
                avctp_disconnect(c);
            break;
        }
        avctp_event(c, 12);
        c->kstate = 101;
        bt_timerStop(&c->timer, 1);
        return 0;
    default:
        c->kstate = 101;
        return 0;
    }
    return 1;
}

static __inline__ int avctp_tgCmd(struct avctp *c, struct avctp_cev *ev)
{
    struct avctp_rx *rx = ev->u.rx;

    if (rx->subunit == 9) {
        if (c->f0 == 0x110c) {
            if (rx->ctype == 0 && rx->opcode == 0x7c && rx->len > 1) {
                if ((rx->data[0] & 0x7f) == 0x7e && rx->len == 7 && rx->data[1] == 5
                    && bt_os_memeq(rx->data + 2, 3, avctp_btsig, 3) && bt_getBE16(ev->u.rx->data + 5) > 1)
                    return 0;
                while (!avctp_passThrough(c, ev))
                    ;
                return 1;
            }
            return 0;
        }
        return 0;
    }
    if (rx->ctype == 1 && rx->subunit == 0x1f && rx->opcode == 0x30) {
        c->tpkt.f9 = 12;
        c->tpkt.fa = 0x1f;
        c->tpkt.fb = 7;
        c->tpkt.fc = 0x30;
        c->tpkt.f14 = 5;
        c->tpkt.f18 = (int)c->tbuf;
        c->tpkt.len = 0;
        c->tbuf[0] = 7;
        c->tbuf[1] = 0x48;
        bt_memcpy(&c->tbuf[2], avctp_company, 3);
        c->tpkt.f8 = c->label;
        if (avct_send2(&c->ch, &c->tpkt) != 2)
            avctp_disconnect(c);
        return 1;
    }
    if (ev->u.rx->ctype == 1 && ev->u.rx->subunit == 0x1f && ev->u.rx->opcode == 0x31) {
        c->tpkt.f9 = 12;
        c->tpkt.fa = 0x1f;
        c->tpkt.fb = 7;
        c->tpkt.fc = 0x31;
        c->tpkt.f14 = 5;
        c->tpkt.f18 = (int)c->tbuf;
        c->tpkt.len = 0;
        c->tbuf[0] = 7;
        c->tbuf[1] = 0x48;
        c->tbuf[2] = 0xff;
        c->tbuf[3] = 0xff;
        c->tbuf[4] = 0xff;
        c->tpkt.f8 = c->label;
        if (avct_send2(&c->ch, &c->tpkt) != 2)
            avctp_disconnect(c);
        return 1;
    }
    return 0;
}

void avctp_chanEvent(struct avct_chan *ch, struct avctp_chev *e) __asm__("FUN_082218b4");

void avctp_chanEvent(struct avct_chan *ch, struct avctp_chev *e)
{
    struct avctp *c = (struct avctp *)((char *)ch - 8);
    struct avctp_cev ev;
    int off;

    if (e->type == 3) {
        obex_linkClose(&c->link);
        obex_linkRemove(&c->link);
    }
    ev.f8 = e->f8;
    ev.type = e->type;
    ev.u.rx = e->u.rx;
    ev.c = c;
    switch (e->type) {
    case 1:
        c->cur = 15;
    case 3:
        bt_timerStop(&c->timer, 1);
        if (c->f0 == 0x110e) {
            c->kstate = 1;
            c->khead = 0;
            c->ktail = 0;
            c->pkt.f9 = 0;
            c->pkt.fa = 9;
            c->pkt.fb = 0;
            c->pkt.fc = 0x7c;
            c->pkt.f14 = 2;
            c->pkt.f18 = (int)&c->f280[4];
            c->f280[5] = 0;
        } else if (c->f0 == 0x110c) {
            c->kstate = 101;
            c->tkey = 0xff;
        }
        break;
    case 5:
        c->label = e->u.rx->label;
        if (avctp_keyRsp(c, &ev))
            return;
        avctp_kick(c);
        if (e->u.rx->ctype != 15)
            c->used[c->label] = 0;
        if (!bt_os_memeq(e->u.rx->data, 3, avctp_btsig, 3))
            break;
        off = 0;
        c->f620 = 0;
        switch (e->u.rx->data[4]) {
        case 0:
        case 1:
            c->rsp.pos = 0;
            c->rsp.pdu = e->u.rx->data[3];
            if (e->u.rx->data[4] != 0)
                c->rsp.cont = 1;
            else
                c->rsp.cont = 0;
            break;
        case 2:
            off = 7;
            c->rsp.cont = 1;
            break;
        case 3:
            off = 7;
            c->rsp.cont = 0;
            break;
        }
        c->rsp.len = bt_getBE16(e->u.rx->data + 5);
        if (c->rsp.pos + c->rsp.len <= c->rsize && c->f404 == 0) {
            bt_memcpy(c->rbase + c->rsp.pos, e->u.rx->data + off, e->u.rx->len - off);
        } else {
            if (c->rsp.cont != 0) {
                if (e->u.rx->more != 0) {
                    c->f620 = 1;
                    c->fa2c = 1;
                    return;
                }
                if (avctp_abortContinue(c, c->rsp.pdu) == 2) {
                    c->f620 = 0;
                    return;
                }
                c->rsp.pdu = 0x41;
            } else {
                c->rsp.pdu = 0x41;
            }
            off = 0;
            e->u.rx->len = 0;
        }
        c->rsp.pos += e->u.rx->len - off;
        c->rsp.data = c->rbase + 7;
        if (e->u.rx->more == 0) {
            if (c->rsp.cont != 0) {
                if (avctp_continue(c, c->rsp.pdu) != 2) {
                    c->rsp.pdu = 0x41;
                    avctp_vendorRsp(c, e->u.rx->ctype);
                }
            } else {
                avctp_vendorRsp(c, e->u.rx->ctype);
            }
            c->fa2c = 0;
            return;
        }
        c->fa2c = 1;
        return;
    case 9:
        if (c->fa2c != 0) {
            if (c->f620 != 0) {
                if (e->u.rx->more != 0)
                    return;
                if (avctp_abortContinue(c, c->rsp.pdu) == 2) {
                    c->f620 = 0;
                    c->fa2c = 0;
                    return;
                }
                c->rsp.pdu = 0x41;
                e->u.rx->len = 0;
            }
            bt_memcpy(c->rbase + c->rsp.pos, e->u.rx->data, e->u.rx->len);
            c->rsp.pos += e->u.rx->len;
            if (e->u.rx->more != 0)
                return;
            if (c->rsp.cont == 0) {
                avctp_vendorRsp(c, e->u.rx->ctype);
            } else if (avctp_continue(c, c->rsp.pdu) != 2) {
                c->rsp.pdu = 0x41;
                avctp_vendorRsp(c, e->u.rx->ctype);
            }
            c->fa2c = 0;
            return;
        }
        if (c->f608 == 0)
            break;
        bt_memcpy(&c->cbuf[c->req.pos], e->u.rx->data, e->u.rx->len);
        c->req.pos += e->u.rx->len;
        if (e->u.rx->more != 0)
            return;
        avctp_vendorCmd(c, e->u.rx->ctype);
        c->f608 = 0;
        return;
    case 4:
        c->label = e->u.rx->label;
        if (avctp_tgCmd(c, &ev))
            return;
        if (!bt_os_memeq(e->u.rx->data, 3, avctp_btsig, 3))
            break;
        bt_memcpy(c->cbuf, e->u.rx->data, e->u.rx->len);
        c->req.pos = e->u.rx->len;
        c->req.len = bt_getBE16(e->u.rx->data + 5);
        c->req.pdu = e->u.rx->data[3];
        c->req.data = c->cbuf + 7;
        if (e->u.rx->more == 0) {
            avctp_vendorCmd(c, e->u.rx->ctype);
            return;
        }
        c->f608 = 1;
        return;
    case 8:
        if (ev.u.rx == (struct avctp_rx *)&c->tpkt || ev.u.rx == (struct avctp_rx *)&c->pkt) {
            c->pkt.f14 = 2;
            return;
        } else if (ev.u.rx == (struct avctp_rx *)&c->cpkt) {
            c->cbusy = 0;
        } else if (ev.u.rx == (struct avctp_rx *)&c->vpkt) {
            c->busy = 0;
            if (c->rsp.cont != 0)
                return;
            c->rsp.data = c->rbase;
        }
        break;
    }
    c->cb(c, (struct avctp_ev *)&ev);
}
