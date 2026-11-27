/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdevCall {
    int id;
    char name[64];
    void (*cb)(void *msg, void *ctx);
    void *ctx;
};

struct GCFAddr {
    char *addr;
};

struct GCFStruct {
    int type;
    int pad4;
    int seq;
    struct GCFAddr *src;
    struct GCFAddr *dst;
};

struct TTYdevPhoneCtrl {
    void *owner;
    void *sysCallMgr;
    const char *component;
    struct TTYdevCall *calls;
    unsigned int count;
    unsigned int capacity;
    void *mutex;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int GCFStruct_Init(struct GCFStruct **gcf) __asm__("FUN_08046fd0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int StarRec_PAL_MutexInit(void **mutex) __asm__("FUN_08048380");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
int SysCallMgr_GetNextCallId(void *mgr, int *id) __asm__("FUN_08046fb4");
int GCFStruct_AddGCFAddr(void **field, const char *addr) __asm__("FUN_08048e00");
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf) __asm__("FUN_08047c2c");
int TTYdev_PhoneCtrlAddCall(struct TTYdevPhoneCtrl *pc, const struct TTYdevCall *call) __asm__("FUN_0815ff1c");
int TTYdev_PhoneCtrlRemoveCall(struct TTYdevPhoneCtrl *pc, int id, struct TTYdevCall *out) __asm__("FUN_0815ffb8");
int TTYdev_PhoneCtrlInitGcf(struct TTYdevPhoneCtrl *pc, struct GCFStruct **gcf, int type, int seq, const char *dst)
    __asm__("FUN_0816004c");
int TTYdev_PhoneCtrlInit(struct TTYdevPhoneCtrl **pp, void *owner, void *sysCallMgr, const char *component)
    __asm__("FUN_081600b4");
int TTYdev_PhoneCtrlDeInit(struct TTYdevPhoneCtrl **pp) __asm__("FUN_08160110");
int TTYdev_PhoneCtrlCreateCall(struct TTYdevPhoneCtrl *pc, struct GCFStruct **gcf, const char *name) __asm__("FUN_0816016c");
int TTYdev_PhoneCtrlSendCall(struct TTYdevPhoneCtrl *pc, struct GCFStruct *gcf, void (*cb)(void *msg, void *ctx), void *ctx,
                             int *id) __asm__("FUN_081601b8");
int TTYdev_PhoneCtrlRecvResp(struct TTYdevPhoneCtrl *pc, struct GCFStruct *msg) __asm__("FUN_0816024c");

int TTYdev_PhoneCtrlAddCall(struct TTYdevPhoneCtrl *pc, const struct TTYdevCall *call)
{
    struct TTYdevCall *p;

    StarRec_PAL_MutexWait(pc->mutex);
    if (pc->count == pc->capacity) {
        p = internStarRec_PAL_calloc(pc->count + 5, sizeof(struct TTYdevCall));
        if (p == 0) {
            StarRec_PAL_MutexSignal(pc->mutex);
            return 0;
        }
        if (pc->calls != 0) {
            StarRec_PAL_memcpy(p, pc->calls, pc->capacity * sizeof(struct TTYdevCall));
            internStarRec_PAL_free(pc->calls);
        }
        pc->calls = p;
        pc->capacity += 5;
    }
    StarRec_PAL_memcpy(&pc->calls[pc->count], call, sizeof(struct TTYdevCall));
    pc->count++;
    StarRec_PAL_MutexSignal(pc->mutex);
    return 1;
}

int TTYdev_PhoneCtrlRemoveCall(struct TTYdevPhoneCtrl *pc, int id, struct TTYdevCall *out)
{
    unsigned int i;

    StarRec_PAL_MutexWait(pc->mutex);
    for (i = 0; i < pc->count; i++) {
        if (id == pc->calls[i].id) {
            StarRec_PAL_memcpy(out, &pc->calls[i], sizeof(struct TTYdevCall));
            if (i != pc->count - 1)
                StarRec_PAL_memcpy(&pc->calls[i], &pc->calls[pc->count - 1], sizeof(struct TTYdevCall));
            pc->count--;
            StarRec_PAL_MutexSignal(pc->mutex);
            return 1;
        }
    }
    StarRec_PAL_MutexSignal(pc->mutex);
    return 0;
}

int TTYdev_PhoneCtrlInitGcf(struct TTYdevPhoneCtrl *pc, struct GCFStruct **gcf, int type, int seq, const char *dst)
{
    if (GCFStruct_Init(gcf) != 0)
        return 0;
    (*gcf)->type = type;
    (*gcf)->seq = seq;
    if (GCFStruct_AddGCFAddr((void **)&(*gcf)->src, pc->component) == 0
        && GCFStruct_AddGCFAddr((void **)&(*gcf)->dst, dst) == 0)
        return 1;
    GCFStruct_FreeGCFStruct(*gcf);
    return 0;
}

int TTYdev_PhoneCtrlInit(struct TTYdevPhoneCtrl **pp, void *owner, void *sysCallMgr, const char *component)
{
    if (pp == 0)
        return 0;
    *pp = internStarRec_PAL_calloc(1, sizeof(struct TTYdevPhoneCtrl));
    if (*pp == 0)
        return 0;
    StarRec_PAL_MutexInit(&(*pp)->mutex);
    (*pp)->owner = owner;
    (*pp)->sysCallMgr = sysCallMgr;
    (*pp)->component = component;
    (*pp)->calls = 0;
    return 1;
}

int TTYdev_PhoneCtrlDeInit(struct TTYdevPhoneCtrl **pp)
{
    StarRec_PAL_MutexWait((*pp)->mutex);
    if ((*pp)->calls != 0) {
        internStarRec_PAL_free((*pp)->calls);
        (*pp)->count = 0;
    }
    StarRec_PAL_MutexSignal((*pp)->mutex);
    StarRec_PAL_MutexDeInit(&(*pp)->mutex);
    internStarRec_PAL_free(*pp);
    *pp = 0;
    return 1;
}

int TTYdev_PhoneCtrlCreateCall(struct TTYdevPhoneCtrl *pc, struct GCFStruct **gcf, const char *name)
{
    int seq;

    if (SysCallMgr_GetNextCallId(pc->sysCallMgr, &seq) != 0)
        return 0;
    return TTYdev_PhoneCtrlInitGcf(pc, gcf, 1, seq, name);
}

int TTYdev_PhoneCtrlSendCall(struct TTYdevPhoneCtrl *pc, struct GCFStruct *gcf, void (*cb)(void *msg, void *ctx), void *ctx,
                             int *id)
{
    struct TTYdevCall call;

    call.cb = cb;
    call.ctx = ctx;
    call.id = gcf->seq;
    StarRec_PAL_strncpy(call.name, gcf->dst->addr, sizeof(call.name));
    call.name[sizeof(call.name) - 1] = 0;
    if (TTYdev_PhoneCtrlAddCall(pc, &call) == 1) {
        if (CDispatcher_SendGCFStruct2Router(pc->owner, gcf) == 0) {
            if (id != 0)
                *id = call.id;
            return 1;
        }
        TTYdev_PhoneCtrlRemoveCall(pc, call.id, &call);
    }
    GCFStruct_FreeGCFStruct(gcf);
    return 0;
}

int TTYdev_PhoneCtrlRecvResp(struct TTYdevPhoneCtrl *pc, struct GCFStruct *msg)
{
    struct TTYdevCall call;

    if (pc != 0 && TTYdev_PhoneCtrlRemoveCall(pc, msg->seq, &call) == 1) {
        call.cb(msg, call.ctx);
        return 1;
    }
    return 0;
}
