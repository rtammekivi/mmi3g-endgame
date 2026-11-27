/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
};

struct PhoneCtrl_inst {
    int pad0;
    char name[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");

extern const char msg_noInst[] __asm__("s_08344858");
extern const char evt_handsfree[] __asm__("s_08344898");
extern const char msg_createFailed[] __asm__("s_083448ac");
extern const char str_on[] __asm__("s_083448ec");
extern const char str_off[] __asm__("s_08344900");
extern const char str_mode[] __asm__("s_08344914");
extern const char msg_appendFailed[] __asm__("s_0834491c");
extern const char msg_sendFailed[] __asm__("s_08344964");

int PhoneCtrl_SendEvntHandsfree(struct PhoneCtrl *c, struct PhoneCtrl_inst *inst, int on) __asm__("FUN_0814a71c");

int PhoneCtrl_SendEvntHandsfree(struct PhoneCtrl *c, struct PhoneCtrl_inst *inst, int on)
{
    int ret = 0;
    void *gcf = 0;
    const char *mode;

    if (c == 0)
        ret = 1;
    else if (inst == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noInst);
    } else if (GCFStruct_CreateEvnt(inst->name, evt_handsfree, &gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_createFailed);
    } else {
        mode = on == 1 ? str_on : str_off;
        if (GCFStruct_AppendIdentFV(gcf, str_mode, mode) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(c->owner, msg_appendFailed);
        } else if (CDispatcher_SendGCFStruct2Router(c->owner, gcf) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(gcf);
            CDispatcher_SendError2Router(c->owner, msg_sendFailed);
        }
    }
    return ret;
}
