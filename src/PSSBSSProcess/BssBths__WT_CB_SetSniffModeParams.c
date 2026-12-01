/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

struct bssbths_inst {
    struct bssbths *module;
    int id;
    int pad[2];
    void *io;
    int pad1[55];
    void *sniffResp;
    void *sniffA;
    void *sniffB;
    int pad2[3];
    void *modeResp;
    void *modeA;
    void *modeB;
    int pad3[5];
};

struct bssbths {
    void *owner;
    int pad[5];
    struct bssbths_inst *instances;
};

struct bssbths_msg {
    int type;
    void *a;
    void *b;
};

struct bssbths_sniff {
    char pad[52];
    void *resp;
    void *a;
    void *b;
};

struct bssbths_wt {
    int pad;
    struct bssbths_inst *inst;
};

int BssBths_SendGCFResp(struct bssbths *m, void *resp, const char *ident, const char *value) __asm__("FUN_081c0cdc");
extern const char key_error[] __asm__("s_08375904");
extern const char BSS_BTHS_ERROR_DEFAULT[] __asm__("s_083777c8");
extern const char BSS_BTHS_ERROR_NONE[] __asm__("s_08378270");
extern const char msg_send_failed[] __asm__("s_083785b4");
void BssBths__WT_CB_SetSniffModeParams(struct bssbths_wt *wt) __asm__("FUN_081c44ac");

void BssBths__WT_CB_SetSniffModeParams(struct bssbths_wt *wt)
{
    struct bssbths_inst *inst = wt->inst;
    struct bssbths *m;
    struct bssbths_msg msg;
    int fail = 0;
    int ret;
    void *z;
    struct bssbths_sniff *s;
    int id;

    if (inst != 0) {
        id = inst->id;
        m = inst->module;
        z = 0;
        __asm__ ("" : "+r"(z));
        msg.type = 6;
        s = (struct bssbths_sniff *)((char *)inst + 0xbc);
        msg.b = s->b;
        msg.a = s->a;
        ret = _io_write(m->instances[id - 1].io, &msg, 0);
        internStarRec_PAL_free(s->b);
        s->b = z;
        s->a = z;
        if (ret < 0)
            ret = BssBths_SendGCFResp(m, s->resp, key_error, BSS_BTHS_ERROR_DEFAULT);
        else
            ret = BssBths_SendGCFResp(m, s->resp, key_error, BSS_BTHS_ERROR_NONE);
        if (ret != 0) {
            fail = 1;
            CDispatcher_SendError2Router(m->owner, msg_send_failed);
        }
        if (fail)
            GCFStruct_FreeGCFStruct(s->resp);
        s->resp = z;
    }
}
