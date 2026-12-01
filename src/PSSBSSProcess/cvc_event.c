/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include <string.h>
#include "cvc.h"
#include "byteorder.h"

struct cvc_hciev {
    char pad0[8];
    unsigned short len;
    unsigned char *data;
};

struct cvc_ev {
    int type;
    unsigned char *data;
    unsigned short len;
};

static void cvc_vendorEvent(struct cvc_dev *dev, struct cvc_hciev *ev)
{
    struct cvc_ev e;
    unsigned char *p, *q;
    unsigned char n;
    unsigned int len, plen;
    unsigned short op, status, v;

    memset(&e, 0, sizeof e);
    p = ev->data;
    e.type = 16;
    if (p[0] == 0xff) {
        q = p + 3;
        n = p[1] - 1;
        len = 0;
        op = 0;
        status = 0;
        if (n > 1)
            le16_get(q);
        if (n > 3)
            len = le16_get(q + 2);
        if (n > 5)
            op = le16_get(q + 4);
        if (n > 7)
            le16_get(q + 6);
        if (n > 9)
            status = le16_get(q + 8);
        switch (op) {
        case 0x6802:
            e.type = status != 0;
            break;
        case 0x6803: {
            int ok;

            if (status == 0)
                ok = 0;
            else
                ok = 1;
            e.type = 2 + ok;
            break;
        }
        case 0x6806: {
            int ok;

            if (status == 0)
                ok = 0;
            else
                ok = 1;
            e.type = 4 + ok;
            break;
        }
        case 0x6808: {
            int ok;

            if (status == 0)
                ok = 0;
            else
                ok = 1;
            e.type = 6 + ok;
            break;
        }
        case 0xff01:
        case 0xff02:
            plen = len > 4 ? (unsigned short)(len - 5) : 0;
            e.type = op == 0xff01 ? 11 : 9;
            if (plen > 5) {
                int id = le16_get(q + 10);
                v = le16_get(q + 12);
                if (id == 0x294 || id == 0x295) {
                    if (op == 0xff01) {
                        if (status == 0) {
                            e.type = 10;
                            e.data = q + 16;
                            e.len = v;
                        } else
                            e.type = 11;
                    } else {
                        int ok;

                        if (status == 0)
                            ok = 0;
                        else
                            ok = 1;
                        e.type = 8 + ok;
                    }
                }
            }
            break;
        case 0x6401: {
            int type = 16;

            if (ev->len == 15) {
                unsigned char a = ev->data[9];
                unsigned char c = ev->data[14];
                unsigned short b = le16_get(ev->data + 11);
                unsigned char d = ev->data[13];

                if (a == 1)
                    type = 12;
                else if (b != 0 && c == 2)
                    type = 13;
                else if (a == 2 && c == 1 && d == 0 && b == 0)
                    type = 14;
            }
            e.type = type;
            break;
        }
        case 0x6402:
            e.type = 15;
            break;
        }
        dev->callback(dev, &e);
    }
}

int cvc_event(void *arg)
{
    struct cvc_hciev *ev = arg;
    struct cvc_dev *dev = cvc_current;

    if (ev->data[0] == 0xff)
        cvc_vendorEvent(dev, ev);
    return 0;
}
