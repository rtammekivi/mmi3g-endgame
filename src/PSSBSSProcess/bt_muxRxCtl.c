/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_dlcFind(unsigned char m, unsigned char dlci, unsigned char *j) __asm__("FUN_081f740c");
int bt_srvFind(unsigned char m, unsigned char srv, struct bt_ch **c) __asm__("FUN_081f6d70");
int bt_dlcAlloc(unsigned char m, unsigned char dlci, struct bt_ch *c, unsigned char *j) __asm__("FUN_081f729c");
void bt_timerStop(void *t, int lock) __asm__("FUN_081e9984");
void bt_chAbort(struct bt_ch *c) __asm__("FUN_081f6d44");
void bt_muxDmReply(unsigned char m, unsigned char *p) __asm__("FUN_081f5888");

void bt_muxRxCtl(unsigned char m, unsigned char dlci, unsigned char ctl) __asm__("FUN_081f58bc");

void bt_muxRxCtl(unsigned char m, unsigned char dlci, unsigned char ctl)
{
    unsigned char j;
    struct bt_ch *c;
    struct bt_ch *ch;

    if (bt_dlcFind(m, dlci, &j) == 0)
        goto dispatch;
    if (ctl == 63) {
        unsigned char srv = dlci >> 1;

        if (bt_srvFind(m, srv, &c) != 0)
            goto dm;
        if (!(c->f54 & 8))
            c->mtu = 127;
        if (bt_dlcAlloc(m, dlci, c, &j) == 1)
            goto dm;
        bt_glob.srv[srv].nconn++;
        bt_glob.dlc[m][j].ch = (void *)c;
        if (bt_glob.mux[m].flags & 0x80)
            bt_glob.dlc[m][j].flags |= 0x20;
        goto dispatch;
    } else if (ctl == 15 || ctl == 31 || ctl == 83) {
        if (bt_srvFind(m, dlci >> 1, &c) == 0) {
            bt_timerStop(c->tmr, 1);
            bt_chAbort(c);
        }
    } else if (ctl == 6)
        return;
    goto dm;
dispatch:
    ch = (struct bt_ch *)bt_glob.dlc[m][j].ch;
    bt_glob.chHandler[ch->st](ch, ctl);
    return;
dm:
    bt_muxDmReply(m, bt_glob.mux[m].f11c);
}
