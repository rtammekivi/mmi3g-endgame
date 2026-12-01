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

struct bssbths_wt {
    int pad;
    struct bssbths_inst *inst;
};

int BssBths_SendGCFResp(struct bssbths *m, void *resp, const char *ident, const char *value) __asm__("FUN_081c0cdc");

extern const char key_error[] __asm__("s_08375904");
extern const char BSS_BTHS_ERROR_DEFAULT[] __asm__("s_083777c8");
extern const char msg_send_failed[] __asm__("s_083777e0");

void BssBths__WT_CB_ChangeMode(struct bssbths_wt *wt) __asm__("FUN_081c4574");

void BssBths__WT_CB_ChangeMode(struct bssbths_wt *wt)
{
    struct bssbths_inst *inst = wt->inst;
    struct bssbths *m;
    struct bssbths_msg msg;
    int fail = 0;
    int id;
    void *io;

    if (inst != 0) {
        register struct bssbths_inst *arr __asm__("r3");
        int (*fn)(void *, void *, int);
        id = inst->id;
        m = inst->module;
        msg.type = 7;
        {
            void *b = inst->modeB;
            __asm__ ("" : "+r"(m) : "m"(msg.type), "r"(b));
            arr = m->instances;
            __asm__ ("" : "+r"(b) : "r"(arr));
            msg.b = b;
        }
        {
            void *a = inst->modeA;
            fn = _io_write;
            __asm__ ("" : "+r"(a) : "r"(fn));
            msg.a = a;
            __asm__ ("" : "+r"(arr) : "r"(a));
        }
        io = arr[id - 1].io;
        if (fn(io, &msg, 0) != 1) {
            if (BssBths_SendGCFResp(m, inst->modeResp, key_error, BSS_BTHS_ERROR_DEFAULT) != 0) {
                fail = 1;
                CDispatcher_SendError2Router(m->owner, msg_send_failed);
            }
            if (fail)
                GCFStruct_FreeGCFStruct(inst->modeResp);
            inst->modeResp = 0;
            internStarRec_PAL_free(inst->modeB);
            inst->modeB = 0;
            inst->modeA = 0;
        }
    }
}
