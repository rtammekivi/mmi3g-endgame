/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"
#include "btch.h"
#include "byteorder.h"

struct bt_rpn {
    unsigned char baud;
    unsigned char line;
    unsigned char flow;
    unsigned char xon;
    unsigned char xoff;
    char pad5;
    unsigned short mask;
};

struct bt_msc {
    unsigned char sig;
    unsigned char brk;
};

struct bt_rxMux {
    struct dl list;
    struct bt_rxDlc {
        struct dl dl;
        unsigned char flags;
        char pad9[3];
        struct bt_ch *ch;
    } dlc[16];
    unsigned char f108;
    char pad109[0x11c - 0x109];
    void *peer;
    char pad120[4];
    unsigned char *data;
    unsigned short len;
    unsigned char flags;
    char pad12b[0x6a0 - 0x12b];
    struct dl tx;
    char pad6a8[0x6dc - 0x6a8];
    unsigned char txData[0x760 - 0x6dc];
};

extern struct {
    char pad0[0xf0a8];
    struct bt_rxMux mux[7];
} bt_rxGlob __asm__("d_083d6d6c");

void bt_memcpy(void *d, const void *s, unsigned short n) __asm__("FUN_081d5c38");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
void bt_dlcResume(unsigned char m, unsigned char j, unsigned char r) __asm__("FUN_081f4364");
int bt_muxSendCtl(unsigned char m, unsigned char n, unsigned char type) __asm__("FUN_081f443c");
int bt_muxSendFc(unsigned char m, int cmd, unsigned char type) __asm__("FUN_081f44c8");
int bt_muxSendNsc(unsigned char m, unsigned char type) __asm__("FUN_081f4564");
int bt_chSendRpn(struct bt_ch *c, struct bt_rpn *rpn, int type) __asm__("FUN_081f45f8");
int bt_chSendRls(struct bt_ch *c, unsigned char st, int type) __asm__("FUN_081f4768");
int bt_chSendMscSig(struct bt_ch *c, unsigned char sig, unsigned char brk, unsigned char type) __asm__("FUN_081f489c");
int bt_chSendPn(struct bt_ch *c, unsigned char type) __asm__("FUN_081f49d8");
int bt_chSendFrame(unsigned char ctl, unsigned char m, unsigned char dlci) __asm__("FUN_081f57e0");
void bt_chStartEvent(struct bt_ch *c, int ev) __asm__("FUN_081f5f74");
int bt_srvFind(unsigned char m, unsigned char srv, struct bt_ch **pc) __asm__("FUN_081f6d70");
int bt_dlcFind(unsigned char m, unsigned char dlci, unsigned char *j) __asm__("FUN_081f740c");
void bt_chCreditSend(struct bt_ch *c) __asm__("FUN_081f74bc");
void bt_muxTxRun(unsigned char m) __asm__("FUN_081f7830");
void bt_chEvent(struct bt_ch *c, int a, unsigned char r, void *b) __asm__("FUN_081f78d0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");

void bt_muxRxCmd(unsigned char m, unsigned char ctl) __asm__("FUN_081f4ba0");

#define CH(m, j) (bt_rxGlob.mux[m].dlc[j].ch)

static inline unsigned short bt_le16(unsigned char *q)
{
    return q[0] | q[1] << 8;
}

static inline void bt_muxParseCmd(unsigned char m, unsigned char *type, unsigned char **data, unsigned short *len)
{
    unsigned char *p;
    int n;

    if (bt_rxGlob.mux[m].len > 127) {
        bt_muxClose(m);
        return;
    }
    p = bt_rxGlob.mux[m].data;
    n = 3 + ((p[2] & 1) ^ 1);
    *type = p[n];
    *data = p + n;
    p = *data;
    if (p[1] & 1) {
        *len = p[1] >> 1;
        n = 2;
    } else {
        *len = (p[1] >> 1) | (p[2] << 7);
        n = 3;
    }
    *data += n;
    if (*len > bt_rxGlob.mux[m].len - n)
        bt_muxClose(m);
}

static inline void bt_muxRxTest(unsigned char m, unsigned char type, unsigned short len, unsigned char *p)
{
    if ((type & 2) && !(bt_rxGlob.mux[m].flags & 0x20)) {
        bt_memcpy(bt_rxGlob.mux[m].txData + 2, p, len > 127 ? 127 : len);
        bt_muxSendCtl(m, len, 0);
    }
}

static inline void bt_muxRxFc(unsigned char m, unsigned char type)
{
    unsigned int i;
    unsigned char ev;

    if (bt_rxGlob.mux[m].flags & 0x80) {
        bt_muxSendNsc(m, type);
        return;
    }
    if (!(type & 2))
        return;
    if ((type & 0xfd) == 0x61) {
        bt_rxGlob.mux[m].flags |= 4;
        bt_muxSendFc(m, 0, 0);
        ev = 16;
    } else {
        bt_rxGlob.mux[m].flags &= ~4;
        bt_muxSendFc(m, 1, 0);
        ev = 17;
        bt_muxTxRun(m);
    }
    for (i = 0; i < 16; i++)
        if (bt_rxGlob.mux[m].dlc[i].flags & 1)
            bt_chEvent(CH(m, i), 0, ev, 0);
}

static inline void bt_muxRxPnCmd(unsigned char m, unsigned char j, unsigned char *p)
{
    struct bt_ch *ch;
    unsigned short n;

    if (j == 0xff) {
        if (bt_srvFind(m, p[0] >> 1, &ch) != 0) {
            bt_chSendFrame(31, m, p[0]);
            return;
        }
        ch->f53 = p[0];
        ch->f51 = m;
    } else
        ch = CH(m, j);
    if ((ch->f54 & 2) || !(bt_rxGlob.mux[m].flags & 0x80)) {
        if (p[2] <= 63)
            ch->f0e = p[2];
        else
            ch->f0e = 0;
        n = bt_le16(p + 4);
        if (n > 22 && (unsigned short)ch->mtu >= n)
            ch->mtu = n;
        if ((p[1] & 0xf0) == 0xf0 && ((bt_rxGlob.mux[m].flags & 0x80) || bt_rxGlob.mux[m].f108 == 0)) {
            bt_rxGlob.mux[m].flags |= 0x80;
            ch->f7c = p[7] & 7;
        } else if (!(bt_rxGlob.mux[m].flags & 0x80)) {
            if (ch->f7a != 0)
                ch->f79 &= ~2;
            else
                ch->f79 |= 2;
        }
    }
    ch->f54 |= 8;
    bt_chSendPn(ch, 0);
}

static inline void bt_muxRxPnRsp(unsigned char m, unsigned char j, unsigned char *p)
{
    int n;
    short mtu;

    if (j != 0xff) {
        if (!(bt_rxGlob.mux[m].dlc[j].flags & 2))
            return;
        bt_timerStop(CH(m, j)->tmr, 1);
        bt_rxGlob.mux[m].dlc[j].flags &= ~2;
        bt_chCreditSend(CH(m, j));
        if (bt_rxGlob.mux[m].dlc[j].flags & 0x20) {
            if ((p[1] & 0xf0) != 0xe0) {
                if ((bt_rxGlob.mux[m].flags & 0x80) && bt_rxGlob.mux[m].f108 != 0) {
                    bt_muxClose(m);
                    return;
                }
                bt_rxGlob.mux[m].dlc[j].flags &= ~0x20;
                CH(m, j)->f7a = CH(m, j)->f7f;
                if (CH(m, j)->f7a != 0)
                    CH(m, j)->f79 &= ~2;
                else
                    CH(m, j)->f79 |= 2;
            } else {
                CH(m, j)->f7c = p[7] & 7;
                bt_rxGlob.mux[m].flags |= 0x80;
            }
        }
        n = p[4] | p[5] << 8;
        if (n <= (unsigned short)CH(m, j)->mtu) {
            if (n > 22) {
                CH(m, j)->mtu = p[4] | p[5] << 8;
                bt_chStartEvent(CH(m, j), 1);
                return;
            }
        }
        mtu = CH(m, j)->mtu;
        if (mtu < 0 || mtu > 127)
            mtu = 127;
        CH(m, j)->mtu = mtu;
        bt_chStartEvent(CH(m, j), 1);
    } else
        bt_chSendFrame(31, m, p[0]);
}

static inline void bt_muxRxRpnCmd(unsigned char m, unsigned char j, unsigned char *p, unsigned short len)
{
    struct bt_rpn rpn;
    struct bt_ch *ch;

    bt_memset(&rpn, 0, 8);
    if (len > 1) {
        rpn.baud = p[1];
        rpn.line = p[2];
        rpn.flow = p[3];
        rpn.xon = p[4];
        rpn.xoff = p[5];
        rpn.mask = le16_get(p + 6);
    } else {
        rpn.line = 3;
        rpn.baud = 3;
        rpn.mask = 31;
    }
    if (j == 0xff) {
        if (bt_srvFind(m, p[0] >> 3, &ch) != 0) {
            bt_chSendFrame(31, m, p[0] >> 2);
            return;
        }
        ch->f53 = p[0] >> 2;
        ch->f51 = m;
        bt_chSendRpn(ch, &rpn, 0);
        return;
    }
    ch = CH(m, j);
    bt_rxGlob.mux[m].dlc[j].flags |= 4;
    if (len > 1) {
        if (bt_rxGlob.mux[ch->f51].dlc[ch->f52].flags & 2) {
            rpn.mask = 0;
            bt_chSendRpn(ch, &rpn, 0);
            return;
        }
        bt_chEvent(ch, 0, 8, &rpn);
    } else
        bt_chEvent(ch, 0, 10, 0);
    if ((bt_rxGlob.mux[m].dlc[j].flags & 4) && !(CH(m, j)->f54 & 0x10)) {
        bt_rxGlob.mux[m].dlc[j].flags &= ~4;
        bt_chSendRpn(ch, &rpn, 0);
    }
}

static inline void bt_muxRxRpnRsp(unsigned char m, unsigned char j, unsigned char *p)
{
    struct bt_rpn rpn;

    if (j != 0xff) {
        if (bt_rxGlob.mux[m].dlc[j].flags & 2) {
            rpn.baud = p[1];
            rpn.line = p[2];
            rpn.flow = p[3];
            rpn.xon = p[4];
            rpn.xoff = p[5];
            rpn.mask = le16_get(p + 6);
            bt_timerStop(CH(m, j)->tmr, 1);
            bt_rxGlob.mux[m].dlc[j].flags &= ~2;
            bt_chCreditSend(CH(m, j));
            if (bt_rxGlob.mux[m].dlc[j].flags & 8) {
                bt_rxGlob.mux[m].dlc[j].flags &= ~8;
                bt_chEvent(CH(m, j), 0, 11, &rpn);
            } else
                bt_chEvent(CH(m, j), 0, 9, &rpn);
        }
    } else
        bt_chSendFrame(31, m, p[0] >> 2);
}

static inline void bt_muxRxMscCmd(unsigned char m, unsigned char j, unsigned char *p, unsigned short len)
{
    struct bt_msc msc;

    if (bt_chSendMscSig(CH(m, j), p[1], 0, 0) != 2)
        return;
    msc.sig = p[1] & 0xce;
    if (((len > 2) & !(p[1] & 1)) && (p[2] & 2))
        msc.brk = p[2] >> 4;
    else
        msc.brk = 0;
    bt_rxGlob.mux[m].dlc[j].flags |= 0x80;
    if (bt_rxGlob.mux[m].flags & 0x80)
        bt_muxTxRun(m);
    else if (msc.sig & 2)
        bt_rxGlob.mux[m].dlc[j].flags |= 0x10;
    else {
        bt_rxGlob.mux[m].dlc[j].flags &= ~0x10;
        bt_muxTxRun(m);
    }
    bt_chEvent(CH(m, j), 0, 12, &msc);
}

static inline void bt_muxRxRlsCmd(unsigned char m, unsigned char j, unsigned char *p)
{
    unsigned char rls;

    bt_chSendRls(CH(m, j), p[1], 0);
    rls = p[1] & 14;
    bt_chEvent(CH(m, j), 0, 14, &rls);
}

static inline void bt_muxRxNsc(unsigned char m, unsigned char t)
{
    unsigned int i;
    unsigned char ev = 0;

    for (i = 0; i < 16; i++) {
        if ((bt_rxGlob.mux[m].dlc[i].flags & 2) && CH(m, i)->f78 == t) {
            bt_timerStop(CH(m, i)->tmr, 1);
            switch (t & 0xfd) {
            case 0x81:
                bt_chStartEvent(CH(m, i), 0);
                break;
            case 0xe1:
                ev = 13;
                break;
            case 0x51:
                ev = 15;
                break;
            case 0x91:
                ev = 9;
                break;
            }
            if (ev != 0)
                bt_chEvent(CH(m, i), 1, ev, 0);
            return;
        }
    }
}

void bt_muxRxCmd(unsigned char m, unsigned char ctl)
{
    unsigned char j;
    unsigned char type;
    unsigned short len;
    unsigned char *data;

    if (ctl == 0xef) {
        bt_muxParseCmd(m, &type, &data, &len);
        switch (type & 0xfd) {
        case 0x21:
            bt_muxRxTest(m, type, len, data);
            break;
        case 0x61:
        case 0xa1:
            bt_muxRxFc(m, type);
            break;
        case 0x81:
            bt_dlcFind(m, data[0], &j);
            if (type & 2)
                bt_muxRxPnCmd(m, j, data);
            else
                bt_muxRxPnRsp(m, j, data);
            break;
        case 0x91:
            bt_dlcFind(m, data[0] >> 2, &j);
            if (type & 2)
                bt_muxRxRpnCmd(m, j, data, len);
            else
                bt_muxRxRpnRsp(m, j, data);
            break;
        case 0xe1:
            if (bt_dlcFind(m, data[0] >> 2, &j) != 0) {
                bt_chSendFrame(31, m, data[0] >> 2);
                break;
            }
            if (type & 2)
                bt_muxRxMscCmd(m, j, data, len);
            else
                bt_dlcResume(m, j, 13);
            break;
        case 0x51:
            if (bt_dlcFind(m, data[0] >> 2, &j) == 0) {
                if (type & 2)
                    bt_muxRxRlsCmd(m, j, data);
                else
                    bt_dlcResume(m, j, 15);
            } else
                bt_chSendFrame(31, m, data[0] >> 2);
            break;
        case 0x11:
            bt_muxRxNsc(m, data[0]);
            break;
        default:
            bt_muxSendNsc(m, type);
            break;
        }
    } else if (ctl == 6 && bt_rxGlob.mux[m].peer == &bt_rxGlob.mux[m].tx)
        bt_rxGlob.mux[m].flags &= ~0x20;
}
