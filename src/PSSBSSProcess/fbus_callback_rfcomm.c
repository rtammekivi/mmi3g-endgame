/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_not_opened[] __asm__("s_0837c5ac");
extern const char msg_connected[] __asm__("s_0837c5d4");
extern const char msg_disconnected[] __asm__("s_0837c608");
extern const char msg_data[] __asm__("s_0837c63c");
extern const char msg_flow_stop[] __asm__("s_0837c668");

int fbus_callback_rfcomm(int *event, struct bssfbus_inst *inst) __asm__("FUN_081ca38c");

int fbus_callback_rfcomm(int *event, struct bssfbus_inst *inst)
{
    int ret = inst->more;
    struct bssfbus *m = inst->module;
    int *ev[2];

    if (inst->used == 0) {
        fbus_SendError(m, msg_not_opened);
        return ret;
    }
    ev[0] = (int *)0;
    ev[1] = event;
    switch (*event) {
    case 0:
        CDispatcher_SendInfo2Router(m->owner, msg_connected);
        fbus_handleConnected(inst, ev);
        inst->connected = 1;
        inst->more = 1;
        inst->f76 = 0;
        break;
    case 2:
        CDispatcher_SendInfo2Router(m->owner, msg_disconnected);
        fbus_handleDisconnected(inst, ev);
        inst->connected = 0;
        break;
    case 5:
        CDispatcher_SendInfo2Router(m->owner, msg_data);
        ret = fbus_handleBtRx(inst, ev);
        break;
    case 3:
        internStarRec_PAL_free(inst->rxbuf);
        inst->rxbuf = 0;
        break;
    case 1:
        if (inst->connected == 0)
            fbus_handleConnected(inst, ev);
        else
            fbus_handleDisconnected(inst, ev);
        inst->connected = 0;
        break;
    case 6:
        CDispatcher_SendInfo2Router(m->owner, msg_flow_stop);
        break;
    }
    return ret;
}
