/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

struct avctp_cev {
    unsigned char type;
    unsigned char f1[3];
    struct avctp *c;
    int status;
    unsigned char pdu;
    unsigned char fd[3];
    union {
        struct {
            unsigned char n;
            unsigned char f1;
            unsigned short cs[10];
        } cs;
        unsigned char batt;
    } u;
    unsigned char f28[0x68 - 0x28];
};

extern const unsigned char avctp_btsig[3] __asm__("d_08390c4c");

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
unsigned int bt_getBE32(unsigned char *p) __asm__("FUN_081ea03e");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
void bt_putBE32(unsigned char *p, unsigned v) __asm__("FUN_081ea0ec");
int avctp_vendor(struct avctp *c, struct avctp_req *r, unsigned char pdu, unsigned char arg, unsigned char type) __asm__("FUN_0821ff54");
int a2dp_absvol_register(struct avctp *c, unsigned char label);
int a2dp_absvol_set(int v);

static __inline__ int avctp_cmdCaps(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 12;
    unsigned char err = 0;
    unsigned short n = 0;
    unsigned char cnt;
    unsigned char j;

    if (q->len != 0) {
        if (q->len == 1 && q->data[0] == 2) {
            cnt = 1;
            c->rsp.data[0] = 2;
            bt_memcpy(c->rsp.data + 2, avctp_btsig, 3);
            c->rsp.data[1] = cnt;
            c->rsp.len = 5;
        } else if (q->len == 1 && q->data[0] == 3) {
            c->rsp.data[n++] = 3;
            n++;
            cnt = 0;
            for (j = 0; j < 8; j++) {
                if ((c->nattr >> j) & 1) {
                    c->rsp.data[n++] = j + 1;
                    cnt++;
                }
            }
            c->rsp.data[n++] = 0x0d;
            cnt++;
            c->rsp.data[1] = cnt;
            c->rsp.len = n;
        } else {
            rcode = 2;
            err = 3;
        }
    } else {
        rcode = 10;
        err = 3;
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

static __inline__ int avctp_cmdAttrs(struct avctp *c)
{
    unsigned short n;
    unsigned char cnt = 0;
    unsigned char j;

    n = 1;
    for (j = 0; j < 4; j++) {
        if ((c->f28d >> j) & 1) {
            c->rsp.data[n++] = c->attr[j].id;
            cnt++;
        }
    }
    c->rsp.data[0] = cnt;
    c->rsp.len = n;
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, 12, 0, c->label);
}

static __inline__ int avctp_cmdVals(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 12;
    unsigned char err = 0;
    unsigned short n;
    unsigned char cnt = 0;

    if (q->len == 0) {
        rcode = 10;
        err = 3;
    } else {
        n = 1;
        switch (q->data[0]) {
        case 1:
            if (c->f28d & 1) {
                c->rsp.data[n++] = 1;
                c->rsp.data[n++] = 2;
                cnt = 2;
            }
            break;
        case 2:
            if (c->f28d & 2) {
                c->rsp.data[n++] = 1;
                c->rsp.data[n++] = 2;
                c->rsp.data[n++] = 3;
                c->rsp.data[n++] = 4;
                cnt = 4;
            }
            break;
        case 3:
            if (c->f28d & 4) {
                c->rsp.data[n++] = 1;
                c->rsp.data[n++] = 2;
                c->rsp.data[n++] = 3;
                cnt = 3;
            }
            break;
        case 4:
            if (c->f28d & 8) {
                c->rsp.data[n++] = 1;
                c->rsp.data[n++] = 2;
                c->rsp.data[n++] = 3;
                cnt = 3;
            }
            break;
        }
        if (cnt != 0) {
            c->rsp.data[0] = cnt;
            c->rsp.len = n;
        } else {
            rcode = 10;
            err = 2;
        }
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

static __inline__ int avctp_cmdCur(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 12;
    unsigned char err = 0;
    unsigned short n;
    unsigned char cnt = 0;
    unsigned char i;

    if (q->len == 0) {
        rcode = 10;
        err = 3;
    } else if (q->data[0] == 0 || q->len != q->data[0] + 1) {
        rcode = 10;
        err = 2;
    } else {
        n = 1;
        for (i = 1; i < q->data[0] + 1; i++) {
            int v = q->data[i];
            if (v >= 1 && v <= 4 && ((c->f28d >> (v - 1)) & 1)) {
                c->rsp.data[n] = q->data[i];
                c->rsp.data[n + 1] = c->attr[q->data[i] - 1].type;
                n += 2;
                cnt++;
            }
        }
        if (cnt != 0) {
            c->rsp.data[0] = cnt;
            c->rsp.len = n;
        } else {
            rcode = 10;
            err = 2;
        }
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

static __inline__ int avctp_cmdSet(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 9;
    unsigned char err = 0;
    unsigned char cnt = 0;
    unsigned char i;

    if (q->len != 0) {
        if (q->data[0] == 0 || q->len != q->data[0] * 2 + 1) {
            rcode = 10;
            err = 2;
        } else {
            for (i = 0; i < q->data[0] * 2; i += 2) {
                int v = q->data[i + 1];
                if (v >= 1 && v <= 4 && ((c->f28d >> (v - 1)) & 1)) {
                    c->attr[v - 1].type = q->data[i + 2];
                    cnt++;
                }
            }
            if (cnt != 0) {
                c->rsp.len = 0;
            } else {
                rcode = 10;
                err = 2;
            }
        }
    } else {
        rcode = 10;
        err = 3;
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

static __inline__ int avctp_cmdAttrText(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 12;
    unsigned char err = 0;
    unsigned char cnt = 0;
    unsigned short pos;
    unsigned char i;

    if (q->len != 0) {
        if (q->data[0] >= 1 && q->data[0] <= 4 && q->len == q->data[0] + 1) {
            pos = 1;
            for (i = 1; i < q->data[0] + 1; i++) {
                int v = q->data[i];
                if (v >= 1 && v <= 4 && ((c->f28d >> (v - 1)) & 1)
                    && c->pas[v - 1].nlen + pos + 4 <= c->rsize) {
                    c->rsp.data[pos++] = q->data[i];
                    bt_putBE16(c->rsp.data + pos, c->f386);
                    pos += 2;
                    c->rsp.data[pos++] = c->pas[q->data[i] - 1].nlen;
                    bt_memcpy(c->rsp.data + pos, c->pas[q->data[i] - 1].name, c->pas[q->data[i] - 1].nlen);
                    pos += c->pas[q->data[i] - 1].nlen;
                    cnt++;
                }
            }
            if (cnt != 0) {
                c->rsp.data[0] = cnt;
                c->rsp.len = pos;
            } else {
                rcode = 10;
                err = 2;
            }
        } else {
            rcode = 10;
            err = 2;
        }
    } else {
        rcode = 10;
        err = 3;
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

static __inline__ int avctp_cmdValText(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 12;
    unsigned char err = 0;
    unsigned short pos = 1;
    unsigned char n = 0;
    unsigned char max = 0;
    const char **vals = 0;
    unsigned char *lens = 0;
    unsigned char i;

    if (q->len != 0) {
        if (q->data[1] != 0 && q->len == q->data[1] + 2) {
            switch (q->data[0]) {
            case 1:
                if ((c->f28d & 1) && q->data[1] <= 2) {
                    vals = c->pas[q->data[0] - 1].u.a2.v;
                    lens = c->pas[q->data[0] - 1].u.a2.len;
                    n = q->data[1];
                    max = 2;
                }
                break;
            case 2:
                if ((c->f28d & 2) && q->data[1] <= 4) {
                    vals = c->pas[q->data[0] - 1].u.a4.v;
                    lens = c->pas[q->data[0] - 1].u.a4.len;
                    n = q->data[1];
                    max = 4;
                }
                break;
            case 3:
                if ((c->f28d & 4) && q->data[1] <= 3) {
                    vals = c->pas[q->data[0] - 1].u.a3.v;
                    lens = c->pas[q->data[0] - 1].u.a3.len;
                    n = q->data[1];
                    max = 3;
                }
                break;
            case 4:
                if ((c->f28d & 8) && q->data[1] <= 3) {
                    vals = c->pas[q->data[0] - 1].u.a3.v;
                    lens = c->pas[q->data[0] - 1].u.a3.len;
                    n = q->data[1];
                    max = 3;
                }
                break;
            }
            for (i = 0; i < n; i++) {
                if (lens[q->data[i + 2] - 1] + pos + 4 <= c->rsize && q->data[i + 2] <= max) {
                    c->rsp.data[pos++] = q->data[i + 2];
                    bt_putBE16(c->rsp.data + pos, c->f386);
                    pos += 2;
                    c->rsp.data[pos++] = lens[q->data[i + 2] - 1];
                    bt_memcpy(c->rsp.data + pos, vals[q->data[i + 2] - 1], lens[q->data[i + 2] - 1]);
                    pos += lens[q->data[i + 2] - 1];
                }
            }
            if (n != 0) {
                c->rsp.data[0] = n;
                c->rsp.len = pos;
        } else {
            rcode = 10;
            err = 2;
        }
        } else {
            rcode = 10;
            err = 2;
        }
    } else {
        rcode = 10;
        err = 3;
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

static __inline__ int avctp_cmdCharset(struct avctp *c, struct avctp_req *q, struct avctp_req *r)
{
    struct avctp_cev ev;
    unsigned char i;
    int ret;

    c->rsp.cont = 0;
    if (q->len != 0) {
        if (q->data[0] != 0 && q->len == q->data[0] * 2 + 1) {
            c->rsp.len = 0;
            ret = avctp_vendor(c, r, 9, 0, c->label);
            ev.u.cs.n = q->data[0] > 10 ? 10 : q->data[0];
            for (i = 0; i < 10; i++)
                ev.u.cs.cs[i] = bt_getBE16(q->data + i * 2 + 1);
            ev.pdu = q->pdu;
            ev.type = 14;
            ev.c = c;
            c->cb(c, (struct avctp_ev *)&ev);
        } else
            ret = avctp_vendor(c, &c->rsp, 10, 2, c->label);
    } else
        ret = avctp_vendor(c, r, 10, 3, c->label);
    return ret;
}

static __inline__ int avctp_cmdBattery(struct avctp *c, struct avctp_req *q, struct avctp_req *r)
{
    struct avctp_cev ev;
    int ret;

    c->rsp.cont = 0;
    if (q->len != 0) {
        if (q->data[0] <= 4) {
            c->rsp.len = 0;
            ret = avctp_vendor(c, r, 9, 0, c->label);
            ev.pdu = q->pdu;
            ev.u.batt = q->data[0];
            ev.type = 14;
            ev.c = c;
            c->cb(c, (struct avctp_ev *)&ev);
        } else
            ret = avctp_vendor(c, r, 10, 2, c->label);
    } else
        ret = avctp_vendor(c, r, 10, 3, c->label);
    return ret;
}

static __inline__ int avctp_cmdElem(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 12;
    unsigned char err = 0;
    unsigned char cnt = 0;
    unsigned short pos;
    unsigned char i;

    if (q->len != 0) {
        if (q->data[8] >= 1 && q->data[8] <= 7 && q->len == q->data[8] * 4 + 9) {
            pos = 1;
            for (i = 0; i < q->data[8] * 4; i += 4) {
                unsigned int id = bt_getBE32(q->data + i + 9);
                if (id >= 1 && id <= 7 && ((c->f28e >> (id - 1)) & 1)
                    && c->elem[id - 1].len + pos + 8 <= c->rsize) {
                    bt_putBE32(c->rsp.data + pos, id);
                    pos += 4;
                    bt_putBE16(c->rsp.data + pos, c->f386);
                    pos += 2;
                    bt_putBE16(c->rsp.data + pos, c->elem[id - 1].len);
                    pos += 2;
                    bt_memcpy(c->rsp.data + pos, c->elem[id - 1].text, c->elem[id - 1].len);
                    pos += c->elem[id - 1].len;
                    cnt++;
                }
            }
            if (cnt != 0) {
                c->rsp.data[0] = cnt;
                c->rsp.len = pos;
        } else {
            rcode = 10;
            err = 2;
        }
        } else {
            rcode = 10;
            err = 2;
        }
    } else {
        rcode = 10;
        err = 3;
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

static __inline__ int avctp_cmdStatus(struct avctp *c, struct avctp_req *r)
{
    unsigned short n = 0;

    bt_putBE32(c->rsp.data + n, c->f35c);
    n += 4;
    bt_putBE32(c->rsp.data + n, c->f360);
    n += 4;
    c->rsp.data[n++] = c->f364;
    c->rsp.len = n;
    c->rsp.cont = 0;
    return avctp_vendor(c, r, 12, 0, c->label);
}

static __inline__ int avctp_cmdNotify(struct avctp *c, struct avctp_req *q)
{
    unsigned char rcode = 15;
    unsigned char err = 0;
    unsigned char cnt = 0;
    unsigned short pos;
    unsigned k;
    unsigned char j;
    int v;

    if (q->len != 0) {
        if (q->len == 5) {
            c->rsp.data[0] = q->data[0];
            pos = 1;
            k = c->f388;
            if (q->data[0] == 0x0d) {
                v = a2dp_absvol_register(c, c->label);
                if (v >= 0)
                    c->rsp.data[pos++] = v;
                else {
                    rcode = 10;
                    err = 2;
                }
                c->rsp.len = pos;
            } else if (k > 14 || c->used[c->label] != 0) {
                rcode = 10;
                err = 1;
            } else {
                c->f388 = k + 1;
                switch (q->data[0]) {
                case 1:
                    c->rsp.data[pos++] = c->f364;
                    c->used[c->label] = 1;
                    break;
                case 2:
                    bt_putBE32(c->rsp.data + pos, c->f36c);
                    pos += 4;
                    c->used[c->label] = 2;
                    break;
                case 3:
                    c->used[c->label] = 3;
                    break;
                case 4:
                    c->used[c->label] = 4;
                    break;
                case 5:
                    bt_putBE32(c->rsp.data + pos, c->f36c);
                    pos += 4;
                    c->f38c = bt_getBE32(q->data + 1);
                    c->f390 = c->f360;
                    c->used[c->label] = 5;
                    break;
                case 6:
                    c->rsp.data[pos++] = c->f368;
                    c->used[c->label] = 6;
                    break;
                case 7:
                    c->rsp.data[pos++] = c->f369;
                    c->used[c->label] = 7;
                    break;
                case 8:
                    pos++;
                    for (j = 1; j <= 4; j++) {
                        if ((c->f28d >> (j - 1)) & 1) {
                            c->rsp.data[pos++] = j;
                            c->rsp.data[pos++] = c->attr[j - 1].type;
                            cnt++;
                        }
                    }
                    c->rsp.data[1] = cnt;
                    c->used[c->label] = 8;
                    break;
                default:
                    c->f388 = k;
                    rcode = 10;
                    err = 2;
                    break;
                }
                c->rsp.len = pos;
            }
        } else {
            rcode = 10;
            err = 2;
        }
    } else {
        rcode = 10;
        err = 3;
    }
    c->rsp.cont = 0;
    return avctp_vendor(c, &c->rsp, rcode, err, c->label);
}

int avctp_vendorCmd(struct avctp *c, unsigned char ctype) __asm__("FUN_08220100");

int avctp_vendorCmd(struct avctp *c, unsigned char ctype)
{
    struct avctp_req *q = &c->req;
    struct avctp_req *r = &c->rsp;
    int ret;
    int v;
    unsigned char err = 0;
    unsigned char rcode = 9;

    r->pdu = q->pdu;
    switch (q->pdu) {
    case 0x10:
        ret = avctp_cmdCaps(c, q);
        break;
    case 0x11:
        ret = avctp_cmdAttrs(c);
        break;
    case 0x12:
        ret = avctp_cmdVals(c, q);
        break;
    case 0x13:
        ret = avctp_cmdCur(c, q);
        break;
    case 0x14:
        ret = avctp_cmdSet(c, q);
        break;
    case 0x15:
        ret = avctp_cmdAttrText(c, q);
        break;
    case 0x16:
        ret = avctp_cmdValText(c, q);
        break;
    case 0x17:
        ret = avctp_cmdCharset(c, q, r);
        break;
    case 0x18:
        ret = avctp_cmdBattery(c, q, r);
        break;
    case 0x20:
        ret = avctp_cmdElem(c, q);
        break;
    case 0x30:
        ret = avctp_cmdStatus(c, r);
        break;
    case 0x31:
        ret = avctp_cmdNotify(c, q);
        break;
    case 0x50:
        c->rsp.cont = 0;
        if (q->len != 1)
            ret = avctp_vendor(c, &c->rsp, 10, q->len == 0 ? 3 : 2, c->label);
        else if ((v = a2dp_absvol_set(q->data[0] & 0x7f)) < 0)
            ret = avctp_vendor(c, &c->rsp, 10, 1, c->label);
        else {
            c->rsp.data[0] = v;
            c->rsp.len = 1;
            ret = avctp_vendor(c, &c->rsp, 9, 0, c->label);
        }
        break;
    case 0x40:
        if (c->rsp.cont != 0) {
            c->rsp.data += c->rsp.sent;
            c->rsp.len -= c->rsp.sent;
        } else {
            err = 1;
            rcode = 10;
        }
        ret = avctp_vendor(c, &c->rsp, rcode, err, c->label);
        break;
    case 0x41:
        c->rsp.len = 0;
        c->rsp.cont = 0;
        avctp_vendor(c, r, 9, 0, c->label);
        ret = 1;
        break;
    default:
        c->rsp.cont = 0;
        ret = avctp_vendor(c, &c->rsp, 10, 1, c->label);
        break;
    }
    return ret == 2;
}
