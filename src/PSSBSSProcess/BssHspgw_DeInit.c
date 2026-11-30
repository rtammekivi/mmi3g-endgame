/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bsshspgw.h"

extern const char BSS_HSPGW_Read[] __asm__("s_0836eb04");
extern const char BSS_HSPGW_Write[] __asm__("s_0836eb14");
extern const char key_error[] __asm__("s_0836ee3c");
extern const char READ_ERROR_DEFAULT[] __asm__("s_0836ee44");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_0836ee58");
extern const char key_result[] __asm__("s_0836ee6c");
extern const char BSS_HSPGW_ERROR_DEFAULT[] __asm__("s_0836ee74");

static inline void hspgw_freeConn(struct BssHspgwConn *c)
{
    unsigned k;
    struct BssHspgwEntry *resp;
    const char *ident;
    const char *value;

    if (c == 0)
        return;
    for (k = 0; k < 8; k++) {
        if (c->entry[k] != 0) {
            resp = c->entry[k];
            ident = 0;
            value = 0;
            if (resp->name != 0 && *resp->name != 0) {
                if (StarRec_PAL_strcmp(*resp->name, BSS_HSPGW_Read) == 0) {
                    ident = key_error;
                    value = READ_ERROR_DEFAULT;
                } else if (StarRec_PAL_strcmp(*resp->name, BSS_HSPGW_Write) == 0) {
                    ident = key_error;
                    value = WRITE_ERROR_DEFAULT;
                } else {
                    ident = key_result;
                    value = BSS_HSPGW_ERROR_DEFAULT;
                }
            }
            if (BssHspgw_SendGCFResp(c->module, resp, ident, value) != 0)
                GCFStruct_FreeGCFStruct(resp);
            c->entry[k] = 0;
        }
    }
    if (c->io != 0) {
        io_close(c->io);
        c->io = 0;
    }
    if (c->queue != 0) {
        BssHspgw_ClearQueue(c);
        MsgQueue_DeInit(&c->queue);
    }
    c->id = 0;
    c->module = 0;
    c->used = 0;
    c->connected = 0;
}

int BssHspgw_DeInit(struct BssHspgwInst **pm) __asm__("FUN_081b8178");

int BssHspgw_DeInit(struct BssHspgwInst **pm)
{
    int ret = 0;
    struct BssHspgwInst *m;
    int i;

    if (pm == 0)
        return 1;
    m = *pm;
    if (m == 0) {
        ret = 1;
    } else {
        if (m->conns != 0) {
            for (i = 0; i < m->count; i++)
                hspgw_freeConn(&m->conns[i]);
            internStarRec_PAL_free(m->conns);
            m->conns = 0;
        }
        StarRec_StrCodecMgrDeInit(&m->codec);
        internStarRec_PAL_free(m);
        m = 0;
        *pm = m;
    }
    return ret;
}
