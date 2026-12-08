/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_muxFind(struct bt_muxL2 *l2, unsigned char *pm) __asm__("FUN_081f7240");
int bt_dlcAlloc(unsigned char m, unsigned int dlci, struct bt_ch *c, unsigned char *pj) __asm__("FUN_081f729c");
void bt_dlcClose(unsigned char m, unsigned char j) __asm__("FUN_081f7af0");
void bt_muxClose(unsigned char m) __asm__("FUN_081f7d74");
int bt_muxAlloc(struct bt_muxL2 *l2, unsigned short cid, unsigned char *pm) __asm__("FUN_081f70e0");
void bt_muxFree(unsigned char m) __asm__("FUN_081f7cc4");
unsigned short bt_linkMtu(unsigned short h) __asm__("FUN_082279c0");
int bt_l2Connect(struct bt_l2Psm *p, int psm, void *addr, int a, unsigned short *cid) __asm__("FUN_08227bec");
int bt_chSendPn(struct bt_ch *c, unsigned char type) __asm__("FUN_081f49d8");

int bt_chConnect(void *a, unsigned char dlci, struct bt_ch *c) __asm__("FUN_081f3950");

int bt_chConnect(void *a, unsigned char dlci0, struct bt_ch *c)
{
    unsigned int dlci = dlci0;
    unsigned short cid;
    unsigned char m, j;
    int ret;

    if (bt_muxFind(a, &m) == 0) {
        if (bt_glob.mux[m].flags & 1)
            dlci = dlci << 1;
        else
            dlci = dlci << 1 | 1;
        dlci = (unsigned char)dlci;
        ret = 1;
        if (bt_glob.mux[m].f123 == 1) {
            ret = 12;
            if (bt_dlcAlloc(m, dlci, c, &j) == 0) {
                bt_glob.mux[m].f10a = j;
                if (bt_glob.mux[m].flags & 0x80)
                    bt_glob.dlc[m][j].flags |= 0x20;
                bt_glob.dlc[m][j].ch->mtu = bt_linkMtu(bt_glob.mux[m].cid) - 5 < bt_glob.dlc[m][j].ch->mtu
                    ? bt_linkMtu(bt_glob.mux[m].cid) - 5 : bt_glob.dlc[m][j].ch->mtu;
                ret = bt_chSendPn(c, 2);
                if (ret == 2)
                    ((struct bt_ch *)bt_glob.dlc[m][j].ch)->st = 6;
                else {
                    bt_dlcClose(m, j);
                    if (bt_glob.mux[m].f100 == 0)
                        bt_muxClose(m);
                }
            }
        }
        return ret;
    }
    dlci = (unsigned char)(dlci << 1);
    ret = bt_l2Connect(&bt_glob.chPsm, 3, a, 0, &cid);
    if (ret == 2) {
        if (bt_muxAlloc(a, cid, &m) != 0)
            ret = 12;
        else {
            bt_glob.mux[m].f123 = ret;
            bt_glob.mux[m].flags |= 1;
            if (bt_dlcAlloc(m, dlci, c, &j) == 0) {
                bt_glob.mux[m].f10a = j;
                bt_glob.dlc[m][j].flags |= 0x20;
            } else {
                bt_muxFree(m);
                ret = 12;
            }
        }
    }
    return ret;
}
