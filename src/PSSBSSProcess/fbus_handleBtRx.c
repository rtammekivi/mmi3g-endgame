/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_invalid_event[] __asm__("s_0837bd8c");
extern const char msg_status_failed[] __asm__("s_0837bdb8");
extern const char msg_calloc_failed[] __asm__("s_0837bde8");
extern const char msg_calloc_bytes_failed[] __asm__("s_0837be24");
extern const char msg_prepare_failed[] __asm__("s_0837be68");
extern const char msg_send_failed[] __asm__("s_0837be9c");
extern const char msg_queue_full[] __asm__("s_0837becc");

struct fbus_rxdata {
    int pad;
    void *data;
    union { int v; } len;
};

struct fbus_rxevent {
    int type;
    struct fbus_rxdata *rx;
};

struct fbus_readdata {
    void *buf;
    int len;
};

static inline int fbus_prepareStoreData(struct bssfbus_inst *inst, struct fbus_readdata *rd, void *data, int len)
{
    int fail = 0;

    rd->buf = internStarRec_PAL_calloc(len, 1);
    if (rd->buf == 0) {
        fail = 1;
        fbus_SendError(inst->module, msg_calloc_bytes_failed);
    } else {
        StarRec_PAL_memcpy(rd->buf, data, len);
        rd->len = len;
    }
    return fail;
}

int fbus_handleBtRx(struct bssfbus_inst *inst, int **evp)
{
    struct fbus_rxevent *ev = (struct fbus_rxevent *)evp;
    struct bssfbus *m = inst->module;
    int status[3];
    int more = 1;
    int first = 0;
    void *data = 0;
    int len = 0;
    struct fbus_readdata *rd;
    int full;
    int err = 0;

    if (ev->type == 0)
        goto rx;
    if (ev->type == 1) {
rx:
        data = ev->rx->data;
        len = ev->rx->len.v;
    } else {
        fbus_SendError(m, msg_invalid_event);
    }
    __asm__ volatile ("" : : "r" (len));
    if (MsgQueue_GetStatus(inst->queue, status) != 0) {
        fbus_SendError(m, msg_status_failed);
    } else if (status[0] < status[2]) {
        if (status[0] + 2 >= status[2]) more = 0; else more = 1;
        if (status[0] == 0)
            first = 1;
        rd = internStarRec_PAL_calloc(1, 8);
        if (rd == 0) {
            fbus_SendError(m, msg_calloc_failed);
        } else if ((err = fbus_prepareStoreData(inst, rd, data, len), err) != 0) {
            fbus_SendError(m, msg_prepare_failed);
            internStarRec_PAL_free(rd);
        } else if (MsgQueue_SendMsg(inst->queue, rd, 0) != 0) {
            fbus_SendError(m, msg_send_failed);
            internStarRec_PAL_free(rd->buf);
            rd->buf = 0;
            rd->len = 0;
            internStarRec_PAL_free(rd);
        }
    } else {
        fbus_SendError(m, msg_queue_full);
    }
    if (inst->reading != 0 && first == 1) {
        fbus_handleAppTx(inst);
        inst->reading = 0;
    }
    inst->more = more;
    return more;
}
