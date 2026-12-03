/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

void bt_muxFree(unsigned char m) __asm__("FUN_081f7cc4");
int bt_dlcFind(unsigned char m, unsigned char dlci, unsigned char *pj) __asm__("FUN_081f740c");
void bt_chEvent(struct bt_ch *c, void *a, unsigned char r, int b) __asm__("FUN_081f78d0");
int bt_chSendFrame(unsigned char type, unsigned char a, unsigned char b) __asm__("FUN_081f57e0");
int bt_dlcSendFrame(unsigned char ctl, unsigned char m, unsigned char j) __asm__("FUN_081f5ea0");
void bt_muxRxResume(unsigned char m) __asm__("FUN_081f60ac");
unsigned short bt_linkMtu(unsigned short h) __asm__("FUN_082279c0");
int bt_chSendPn(struct bt_ch *c, unsigned char type) __asm__("FUN_081f49d8");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
void bt_muxDmReply(unsigned char m, unsigned char *p) __asm__("FUN_081f5888");
void bt_muxRxCtl(unsigned char m, unsigned char dlci, unsigned char ctl) __asm__("FUN_081f58bc");
void bt_muxRxCmd(unsigned char m, unsigned char ctl) __asm__("FUN_081f4ba0");

void bt_muxRxFrame(unsigned char m, unsigned char ctl) __asm__("FUN_081f6124");

#define CH(m, j) ((struct bt_ch *)bt_glob.dlc[m][j].ch)

static inline void bt_muxRxConn(int m, unsigned char ctl)
{
    if (ctl == 2)
        bt_dlcSendFrame(63, m, 0xff);
    else if (ctl == 115) {
        bt_muxRxResume(m);
        bt_glob.mux[m].f123 = 1;
        bt_glob.dlc[m][bt_glob.mux[m].f10a].ch->mtu =
            bt_linkMtu(bt_glob.mux[m].cid) - 5 < bt_glob.dlc[m][bt_glob.mux[m].f10a].ch->mtu
            ? bt_linkMtu(bt_glob.mux[m].cid) - 5 : bt_glob.dlc[m][bt_glob.mux[m].f10a].ch->mtu;
        if (bt_chSendPn(CH(m, bt_glob.mux[m].f10a), 2) != 2) {
            if (bt_glob.mux[m].f100 == 1)
                bt_muxClose(m);
            else
                bt_dlcClose(m, bt_glob.mux[m].f10a);
        } else
            CH(m, bt_glob.mux[m].f10a)->st = 6;
    } else if (ctl == 15 || ctl == 31 || ctl == 63 || ctl == 83 || ctl == 0xef || ctl == 0xff)
        bt_muxClose(m);
}

static inline void bt_muxRxDisc(int m, unsigned char ctl)
{
    if (ctl == 63)
        bt_chSendFrame(115, m, 0);
    else if (ctl == 6)
        bt_glob.mux[m].f123 = 1;
    else if (ctl == 115 || ctl == 31 || ctl == 15 || ctl == 83 || ctl == 0xef || ctl == 0xff)
        bt_muxClose(m);
}

void bt_muxRxFrame(unsigned char m, unsigned char ctl)
{
    unsigned char dlci = 0;
    unsigned char j;
    unsigned short i;
    struct bt_ch *c;

    if (ctl == 4) {
        bt_muxFree(m);
        return;
    }
    if (ctl == 6) {
        if ((unsigned int)bt_glob.mux[m].peer->f10 <= 1) {
            dlci = ((bt_glob.mux[m].peer->ctl & 1) ? bt_glob.mux[m].peer->f36 : bt_glob.mux[m].peer->f35) >> 2;
            if (bt_dlcFind(m, dlci, &j) == 0 && (CH(m, j)->f54 & 0x20)) {
                CH(m, j)->f54 &= ~0x20;
                bt_chEvent(CH(m, j), 0, 18, 0);
            }
            if ((unsigned int)bt_glob.mux[m].peer->f10 == 1)
                return;
        } else
            dlci = ((struct bt_ch *)bt_glob.mux[m].peer->f10)->f53;
    } else if (ctl != 2)
        dlci = (bt_glob.mux[m].f11c[0] & 0xfc) >> 2;

    switch (bt_glob.mux[m].f123) {
    case 1:
        if (dlci == 0)
        switch (ctl) {
        case 15:
        case 31:
        case 63:
            bt_muxClose(m);
            break;
        case 83:
            bt_chSendFrame(115, m, 0);
            if (bt_glob.mux[m].f100 == 0)
                break;
            bt_glob.mux[m].f123 = dlci;
            bt_muxClose(m);
            break;
        default:
            bt_muxRxCmd(m, ctl);
        }
        else
            bt_muxRxCtl(m, dlci, ctl);
        break;
    case 2:
        if (dlci != 0)
            bt_muxClose(m);
        else
            bt_muxRxConn(m, ctl);
        break;
    case 3:
        if (dlci == 0)
            bt_muxRxDisc(m, ctl);
        else
            bt_muxClose(m);
        break;
    case 0:
        if (ctl == 115 || ctl == 31 || ctl == 15 || ctl == 83 || ctl == 0xef || ctl == 63 || ctl == 0xff)
            bt_muxDmReply(m, bt_glob.mux[m].f11c);
        else if (ctl == 6) {
            if (dlci == 0) {
                for (i = 0; i < 16; i++)
                    if (bt_glob.dlc[m][i].flags & 1) {
                        c = CH(m, i);
                        if (c->st != 0) {
                            c->st = 5;
                            bt_chEvent(c, 0, 3, 0);
                        }
                    }
            } else
                bt_muxRxCtl(m, dlci, 6);
        }
        break;
    }
}
