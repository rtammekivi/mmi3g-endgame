/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_resp_header_failed[] __asm__("s_0837c198");
extern const char key_transport[] __asm__("s_0837c1cc");
extern const char msg_parse_transport[] __asm__("s_0837c1d8");
extern const char msg_invalid_transport[] __asm__("s_0837c20c");
extern const char msg_no_free_instance[] __asm__("s_0837c23c");
extern const char BSS_FBUS_ERROR_NO_FREE_INSTANCE[] __asm__("s_0837c270");
extern const char msg_calloc_failed[] __asm__("s_0837c290");
extern const char dev_fbus[] __asm__("s_0837c2c4");
extern const char dev_fbusl[] __asm__("s_0837c2d4");
extern const char msg_open_failed[] __asm__("s_0837c2e4");
extern const char BSS_FBUS_OK[] __asm__("s_0837c0c4");
extern const char key_handle[] __asm__("s_0837ba40");
extern const char msg_append_failed[] __asm__("s_0837c308");
extern const char BSS_FBUS_ERROR_DEFAULT[] __asm__("s_0837bb98");
extern const char key_result[] __asm__("s_0837bb90");

struct fbus_io_config {
    int (*callback)(int *event, struct bssfbus_inst *inst);
    struct bssfbus_inst *ctx;
};

int fbus_callback_rfcomm(int *event, struct bssfbus_inst *inst) __asm__("FUN_081ca38c");
int fbus_callback_l2cap(int *event, struct bssfbus_inst *inst) __asm__("FUN_081ca294");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFStruct_AppendIntFV(void *resp, const char *ident, int value) __asm__("FUN_080470b0");

int callFbusOpenCb(struct bssfbus *self, void *req) __asm__("FUN_081c9ec0");

int callFbusOpenCb(struct bssfbus *self, void *req)
{
    int ret = 1;
    struct bssfbus_inst *inst = 0;
    void *resp = 0;
    int id = 0;
    const char *transport = 0;
    const char *result = 0;
    struct fbus_io_config rfcomm;
    struct fbus_io_config l2cap;
    unsigned i;
    unsigned k;
    unsigned n;
    const char *addr;
    int len;

    bss_lock();
    if (fbus_CheckInstance(self, req) != 0) {
    } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
        fbus_SendError(self, msg_resp_header_failed);
    } else if (GCFStruct_GetIdentifier(req, key_transport, (void **)&transport) != 0) {
        fbus_SendError(self, msg_parse_transport);
    } else if (fbus_getTransport(transport, 0) != 0) {
        fbus_SendError(self, msg_invalid_transport);
    } else {
        for (i = 0; self->count > i + 1 && self->instances[i].used != 0; i++)
            ;
        n = i + 1;
        if (self->instances[n - 1].used != 0) {
            CDispatcher_SendInfo2Router(self->owner, msg_no_free_instance);
            result = BSS_FBUS_ERROR_NO_FREE_INSTANCE;
        } else {
            inst = &self->instances[n - 1];
            addr = *((struct gcf_header *)req)->src_addr;
            len = StarRec_PAL_strlen(addr);
            inst->dest = internStarRec_PAL_calloc(len + 1, 1);
            if (inst->dest == 0) {
                fbus_SendError(self, msg_calloc_failed);
            } else {
                StarRec_PAL_strncpy(inst->dest, addr, len);
                fbus_getTransport(transport, &inst->transport);
                if (inst->transport == 0) {
                    rfcomm.callback = fbus_callback_rfcomm;
                    rfcomm.ctx = inst;
                    inst->io = _io_open(dev_fbus, &rfcomm);
                } else if (inst->transport == 1) {
                    l2cap.callback = fbus_callback_l2cap;
                    l2cap.ctx = inst;
                    inst->io = _io_open(dev_fbusl, &l2cap);
                }
                if (inst->io == 0) {
                    fbus_SendError(self, msg_open_failed);
                    internStarRec_PAL_free(inst->dest);
                    inst->dest = 0;
                } else {
                    inst->used = 1;
                    inst->rxbuf = 0;
                    inst->f76 = 0;
                    inst->connected = 0;
                    inst->reading = 0;
                    for (k = 0; k < 8; k++)
                        inst->calls[k] = 0;
                    id = inst->id;
                    result = BSS_FBUS_OK;
                }
            }
        }
    }
    if (resp != 0) {
        if (GCFStruct_AppendIntFV(resp, key_handle, id) != 0)
            fbus_SendError(self, msg_append_failed);
        if (result == 0)
            result = BSS_FBUS_ERROR_DEFAULT;
        if (fbus_sendGCFResp(self, resp, key_result, result) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            ret = 1;
        } else {
            ret = 0;
        }
        resp = 0;
    }
    bss_unlock();
    return ret;
}
