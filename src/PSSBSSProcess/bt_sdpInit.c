/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern unsigned char sdp_classIdList[] __asm__("d_08386dfc");
extern unsigned char sdp_versionList[] __asm__("d_08386df4");

int bt_l2PsmRegister(struct bt_l2Psm *p) __asm__("FUN_08227918");
void bt_sdpL2Event(void) __asm__("FUN_081f9f14");
int bt_os_getTime(void) __asm__("FUN_081d5bd0");
void bt_putBE32(unsigned char *p, unsigned int v) __asm__("FUN_081ea0ec");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");

int bt_sdpInit(void) __asm__("FUN_081f8ac4");

int bt_sdpInit(void)
{
    unsigned int i;
    unsigned short mask;
    struct dl *h;

    bt_glob.sdp.psm.cb = bt_sdpL2Event;
    bt_glob.sdp.psm.f4 = 1;
    bt_glob.sdp.psm.mtu = 0x2a0;
    bt_glob.sdp.psm.f8 = 48;
    if (bt_l2PsmRegister(&bt_glob.sdp.psm) != 0)
        return 1;
    h = &bt_glob.sdp.recs;
    h->prev = h;
    h->next = h;
    mask = 1;
    for (i = 0; i < 7; i++) {
        bt_glob.sdpConn[i].mask = mask;
        bt_glob.sdpConn[i].buf = bt_glob.sdpConn[i].data;
        mask <<= 1;
        bt_glob.sdpConn[i].busy = 0;
    }
    bt_glob.sdp.attrs[0].id = 1;
    bt_glob.sdp.attrs[0].len = 5;
    bt_glob.sdp.attrs[0].val = sdp_classIdList;
    bt_glob.sdp.attrs[1].id = 0x200;
    bt_glob.sdp.attrs[1].len = 8;
    bt_glob.sdp.attrs[1].val = sdp_versionList;
    bt_glob.sdp.stateHdr = 10;
    bt_putBE32(bt_glob.sdp.state, bt_os_getTime());
    bt_glob.sdp.attrs[2].id = 0x201;
    bt_glob.sdp.attrs[2].len = 5;
    bt_glob.sdp.attrs[2].val = &bt_glob.sdp.stateHdr;
    bt_glob.sdp.selfAttrs = bt_glob.sdp.attrs;
    bt_glob.sdp.selfNattr = 3;
    bt_glob.sdp.selfHandle = 0;
    bt_glob.sdpF068 = 0;
    dl_append(&bt_glob.sdp.recs, &bt_glob.sdp.self);
    bt_glob.sdp.nextHandle = 0x10000;
    return 0;
}
