/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCtrl {
    void *owner;
    char pad4[0x20 - 4];
    void *gcfMsgMgr;
};

struct PhoneCtrl_inst;

struct PhoneCtrl_drvErrEvnt {
    struct PhoneCtrl *c;
    struct PhoneCtrl_inst *inst;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int PCtrl_GetInstByName(struct PhoneCtrl *c, const char *name, struct PhoneCtrl_inst **inst) __asm__("FUN_0814029c");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void PCtrl_GcfMsgMgr_Event_PhoneDriverErrorCB(void) __asm__("FUN_08142f14");

extern const char msg_noEvnt[] __asm__("s_083446d8");
extern const char str_instance[] __asm__("s_08343a98");
extern const char msg_instance[] __asm__("s_0834471c");
extern const char msg_unknownPhone[] __asm__("s_08344770");
extern const char msg_mallocFailed[] __asm__("s_083447c0");
extern const char msg_insertFailed[] __asm__("s_0834480c");

int sPCtrl_EvntPhoneDriverError(struct PhoneCtrl *c, void *ev) __asm__("FUN_0814a63c");

int sPCtrl_EvntPhoneDriverError(struct PhoneCtrl *c, void *ev)
{
    int ret = 0;
    const char *instance = 0;
    struct PhoneCtrl_inst *inst = 0;
    struct PhoneCtrl_drvErrEvnt *de;

    if (c == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(c->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, str_instance, &instance) != 0)
        CDispatcher_SendError2Router(c->owner, msg_instance);
    else if (PCtrl_GetInstByName(c, instance, &inst) != 0)
        CDispatcher_SendError2Router(c->owner, msg_unknownPhone);
    else if ((de = internStarRec_PAL_malloc(sizeof(*de))) == 0)
        CDispatcher_SendError2Router(c->owner, msg_mallocFailed);
    else {
        StarRec_PAL_memset(de, 0, sizeof(*de));
        de->c = c;
        de->inst = inst;
        if (GCFMsgMgr_InsertEvent(c->gcfMsgMgr, de, PCtrl_GcfMsgMgr_Event_PhoneDriverErrorCB) != 0) {
            internStarRec_PAL_free(de);
            CDispatcher_SendError2Router(c->owner, msg_insertFailed);
        }
    }
    return ret;
}
