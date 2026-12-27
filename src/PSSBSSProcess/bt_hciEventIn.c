/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btcore.h"
#include "byteorder.h"

struct bt_hciRx {
    struct dl dl;
    unsigned short len;
    char pada[2];
    unsigned char *data;
};

struct bt_hciEvInfo {
    unsigned char code;
    unsigned char len;
    unsigned char *params;
};

struct bt_hciEvArg {
    int status;
    int f4;
    struct bt_hciEvInfo *info;
};

unsigned short bt_connFind(unsigned short h) __asm__("FUN_081eb864");
unsigned short bt_connAdd(unsigned short h, unsigned char type) __asm__("FUN_081eb924");
int bt_aclFlushHandle(unsigned short h) __asm__("FUN_081eba18");
void bt_coreKickLater(void) __asm__("FUN_081eab98");

void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
void bt_hciEventIn(struct bt_hciRx *p) __asm__("FUN_081ea838");

static __inline__ void bt_hciBufferSize(const unsigned char *q)
{
    const unsigned char *r = q + 3;
    struct bt_hciBufInfo *buf;
    const unsigned char *v;

    if (*r == 0) {
        bt_glob.buf.aclMtu = le16_get(r + 1);
        buf = &bt_glob.buf;
        v = q;
        __asm__ ("" : : "X" (0));
        v += 6;
        buf->scoMtu = *v;
        if (bt_glob.buf.aclMtu > 0x104)
            bt_glob.buf.aclMtu = 0x100;
        bt_glob.buf.acl = le16_get(r + 4);
        bt_glob.buf.sco = le16_get(r + 6);
        le16_put(&bt_glob.bufCmd.data[0], 0x320);
        bt_glob.bufCmd.data[2] = 0xff;
        le16_put(&bt_glob.bufCmd.data[3], 8);
        le16_put(&bt_glob.bufCmd.data[5], 8);
        bt_coreQueue(0xc33, 7, (struct bt_coreMsg *)&bt_glob.bufCmd, 1);
    } else
        bt_coreKickLater();
}

void bt_hciEventIn(struct bt_hciRx *p)
{
    unsigned char *data = p->data;
    unsigned char *q = data + 2;
    unsigned char ev = data[0];
    unsigned char len = data[1];
    struct bt_hciEvInfo info;
    struct bt_hciEvArg arg;
    unsigned int i;
    unsigned int n;
    unsigned int j;

    if (len != p->len - 2 && le16_get(data + 3) != 0xc35)
        bt_coreKickLater();
    switch (ev) {
    case 19:
        n = *q++;
        for (j = 0; j < n; j++) {
            unsigned short cnt;

            i = bt_connFind(le16_get(q + j * 4));
            if (i == 0xffff)
                continue;
            cnt = le16_get(q + j * 4 + 2);
            if (bt_glob.conn[i].flags & 4)
                bt_glob.buf.acl += cnt;
            bt_glob.conn[i].f1a -= cnt;
        }
        return;
    case 3:
    case 44:
        if (bt_glob.f241c != 4)
            break;
        if (bt_glob.f241e != 0)
            bt_glob.f241e--;
        if (q[0] == 0)
            bt_connAdd(le16_get(q + 1) & 0xfff, q[9]);
        break;
    case 5:
        if (bt_glob.f241c != 4 && bt_glob.f241c != 2)
            break;
        if (q[0] == 0)
            bt_aclFlushHandle(le16_get(q + 1));
        break;
    case 15:
        q++;
    case 14:
        bt_coreUp = q[0];
        if ((le16_get(q + 1) == 0 || le16_get(q + 1) == 0xc35) && ev != 15)
            return;
        if (bt_glob.f241c != 1)
            break;
        if (ev == 14) {
            switch (le16_get(q + 1)) {
            case 0xc03:
                if (q[3] != 0)
                    bt_coreKickLater();
                break;
            case 0x1005:
                bt_hciBufferSize(q);
                break;
            case 0xc33:
                bt_timerStop(&bt_coreTmr, 1);
                bt_stackFail(0);
                break;
            }
        }
        if (bt_coreTimer.f2c == 0)
            return;
        break;
    case 16:
    case 26:
        bt_coreKickLater();
        break;
    case 0xff:
        bt_coreUp = 1;
        break;
    }
    arg.status = 0;
    info.code = ev;
    info.len = len;
    info.params = q - (ev == 15);
    arg.info = &info;
    if (bt_coreTimer.f2c != 0) {
        bt_timerStop(&bt_coreTmr, 1);
        bt_coreTimer.cb = 0;
        bt_coreTimer.f2c(1, &arg);
    } else
        bt_coreNotify(1, (struct bt_coreEv *)&arg);
}
