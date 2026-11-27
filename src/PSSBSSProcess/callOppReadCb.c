/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssopp.h"

struct opp_codec {
    const char *name;
    int pad[2];
};

extern struct opp_codec opp_codecs[] __asm__("d_083b6028");
extern const char key_codec[] __asm__("s_0837a04c");
extern const char msg_parse_codec[] __asm__("s_0837a054");
extern const char msg_resp_header_failed[] __asm__("s_0837a080");
extern const char key_result[] __asm__("s_08378ff0");
extern const char BSS_OPP_OK[] __asm__("s_08379180");
extern const char msg_append_failed[] __asm__("s_0837a0b4");

int opp_handleTx(struct bssopp_inst *inst) __asm__("FUN_081c5c74");

int callOppReadCb(struct bssopp *self, void *req) __asm__("FUN_081c6324");

static inline int opp_getCodec(const char *name)
{
    int ret = -1;
    int i = 0;

    while (name != 0) {
        if (StarRec_PAL_strncmp(name, opp_codecs[i].name, StarRec_PAL_strlen(opp_codecs[i].name)) == 0) {
            ret = i;
            break;
        }
        i++;
    }
    return ret;
}

int callOppReadCb(struct bssopp *self, void *req)
{
    int ret = 1;
    int *handle = 0;
    struct bssopp_inst *inst;
    const char *codec;
    void *resp;

    bss_lock();
    if (opp_CheckInstance(self, req) == 0 && opp_checkGcfHeaderContent(req, self, &handle) == 0) {
        resp = 0;
        codec = 0;
        inst = &self->instances[*handle - 1];
        if (GCFStruct_GetIdentifier(req, key_codec, (void **)&codec) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_parse_codec);
        } else if (GCFStruct_CreateRespHeader(req, &resp) != 0) {
            CDispatcher_SendError2Router(self->owner, msg_resp_header_failed);
        } else {
            inst->codec = opp_getCodec(codec);
            inst->pending = 1;
            inst->calls[4] = resp;
            ret = opp_handleTx(inst);
        }
        if (ret == 1 && GCFStruct_AppendIdentFV(resp, key_result, BSS_OPP_OK) != 0)
            CDispatcher_SendError2Router(self->owner, msg_append_failed);
    }
    bss_unlock();
    return ret;
}
