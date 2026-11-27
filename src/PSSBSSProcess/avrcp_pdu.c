/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avctp.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_putBE16(unsigned char *p, unsigned short v) __asm__("FUN_081ea0d2");
void bt_putBE32(unsigned char *p, unsigned v) __asm__("FUN_081ea0ec");
int avctp_cmd(struct avctp *c, struct avctp_req *r) __asm__("FUN_082216f8");

int avrcp_getCapabilities(struct avctp *c, unsigned char id) __asm__("FUN_082222b8");
int avrcp_listAttrs(struct avctp *c) __asm__("FUN_082222f4");
int avrcp_getCurrentValues(struct avctp *c, unsigned char mask) __asm__("FUN_08222328");
int avrcp_setValues(struct avctp *c, unsigned char n, unsigned char *pairs) __asm__("FUN_0822239c");
int avrcp_getAttrText(struct avctp *c, unsigned char mask) __asm__("FUN_08222430");
int avrcp_getValueText(struct avctp *c, unsigned char attr) __asm__("FUN_082224a4");
int avrcp_informCharset(struct avctp *c, unsigned char n, unsigned short *sets) __asm__("FUN_0822251c");
int avrcp_informBattery(struct avctp *c, unsigned char status) __asm__("FUN_082225a8");
int avrcp_getElementAttrs(struct avctp *c, unsigned char mask) __asm__("FUN_082225e4");
int avrcp_getPlayStatus(struct avctp *c) __asm__("FUN_08222690");
int avrcp_registerEvent(struct avctp *c, unsigned char event, unsigned interval) __asm__("FUN_082226c4");

int avrcp_getCapabilities(struct avctp *c, unsigned char id)
{
    struct avctp_req *r = &c->req;

    if (c == 0)
        return 18;
    r->pdu = 0x10;
    *r->data = id;
    r->len = 1;
    return avctp_cmd(c, r);
}

int avrcp_listAttrs(struct avctp *c)
{
    struct avctp_req *r = &c->req;

    if (c == 0)
        return 18;
    r->pdu = 0x11;
    r->len = 0;
    return avctp_cmd(c, r);
}

int avrcp_getCurrentValues(struct avctp *c, unsigned char mask)
{
    unsigned char n = 0;
    struct avctp_req *r = &c->req;
    unsigned char i;

    if (c == 0)
        return 18;
    r->pdu = 0x13;
    for (i = 0; i < 4; i++) {
        if ((mask >> i) & 1) {
            r->data[n + 1] = i + 1;
            n++;
        }
    }
    r->data[0] = n;
    r->len = n + 1;
    return avctp_cmd(c, r);
}

int avrcp_setValues(struct avctp *c, unsigned char n, unsigned char *pairs)
{
    unsigned char k = 0;
    struct avctp_req *r = &c->req;
    int ret = 18;
    unsigned char len, i;

    if (c == 0)
        return 18;
    if (pairs == 0)
        return 18;
    if (n <= 4) {
        r->pdu = 0x14;
        len = 1;
        for (i = 0; i < n; i++) {
            r->data[len++] = pairs[i * 2];
            r->data[len++] = pairs[i * 2 + 1];
            k++;
        }
        r->data[0] = k;
        r->len = len;
        ret = avctp_cmd(c, r);
    }
    return ret;
}

int avrcp_getAttrText(struct avctp *c, unsigned char mask)
{
    unsigned char n = 0;
    struct avctp_req *r = &c->req;
    unsigned char i;

    if (c == 0)
        return 18;
    r->pdu = 0x15;
    for (i = 0; i < 4; i++) {
        if ((mask >> i) & 1) {
            r->data[n + 1] = i + 1;
            n++;
        }
    }
    r->data[0] = n;
    r->len = n + 1;
    return avctp_cmd(c, r);
}

int avrcp_getValueText(struct avctp *c, unsigned char attr)
{
    unsigned char n = 0;
    struct avctp_req *r = &c->req;
    unsigned char i;

    if (c == 0)
        return 18;
    r->pdu = 0x16;
    r->data[0] = attr;
    switch (attr) {
    case 1:
        n = 2;
        break;
    case 2:
        n = 4;
        break;
    case 3:
    case 4:
        n = 3;
        break;
    }
    r->data[1] = n;
    for (i = 1; i <= n; i++)
        r->data[i + 1] = i;
    r->len = n + 2;
    return avctp_cmd(c, r);
}

int avrcp_informCharset(struct avctp *c, unsigned char n, unsigned short *sets)
{
    struct avctp_req *r = &c->req;
    unsigned char i;

    if (c == 0)
        return 18;
    if (sets == 0)
        return 18;
    r->pdu = 0x17;
    r->data[0] = n;
    for (i = 0; i < n; i++)
        bt_putBE16(&r->data[i * 2 + 1], sets[i]);
    r->len = n * 2 + 1;
    return avctp_cmd(c, r);
}

int avrcp_informBattery(struct avctp *c, unsigned char status)
{
    struct avctp_req *r = &c->req;

    if (c == 0)
        return 18;
    r->pdu = 0x18;
    *r->data = status;
    r->len = 1;
    return avctp_cmd(c, r);
}

int avrcp_getElementAttrs(struct avctp *c, unsigned char mask)
{
    unsigned char n = 0;
    struct avctp_req *r = &c->req;
    unsigned char i;

    if (c == 0)
        return 18;
    r->pdu = 0x20;
    bt_memset(r->data, 0, 8);
    for (i = 0; i < 7; i++) {
        if ((mask >> i) & 1) {
            bt_putBE32(&r->data[n * 4 + 9], i + 1);
            n++;
        }
    }
    r->data[8] = n;
    r->len = n * 4 + 9;
    return avctp_cmd(c, r);
}

int avrcp_getPlayStatus(struct avctp *c)
{
    struct avctp_req *r = &c->req;

    if (c == 0)
        return 18;
    r->pdu = 0x30;
    r->len = 0;
    return avctp_cmd(c, r);
}

int avrcp_registerEvent(struct avctp *c, unsigned char event, unsigned interval)
{
    struct avctp_req *r = &c->req;

    if (c == 0)
        return 18;
    r->pdu = 0x31;
    *r->data = event;
    bt_putBE32(r->data + 1, interval);
    r->len = 5;
    return avctp_cmd(c, r);
}
