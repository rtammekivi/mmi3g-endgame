/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbStorageDataV2 {
    int f00;
    int handle;
};

struct Phonebook {
    void *owner;
    char pad04[0xb4 - 0x04];
    int available;
    char pad0b8[0x278 - 0xb8];
    char profile[0x394 - 0x278];
    int mergeHandle;
    char pad398[0x79c - 0x398];
    struct PbStorageDataV2 storages[7];
};

struct PB_getPhonebookCtx {
    struct Phonebook *m;
    void *req;
    int storage;
    int start;
    int end;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results)
    __asm__("FUN_0805b2c4");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int sPhonebook_ComposeStorage(struct Phonebook *pb, const int storage) __asm__("FUN_08054c74");
int Phonebook_GetPhonebook_SysCallResp(struct Phonebook *pb, void *req, int storage, void *values, int result)
    __asm__("FUN_0805dc14");

extern const char msg_notOpen[] __asm__("s_0824f9cc");
extern const char msg_valuesInitFailed[] __asm__("s_0824fa0c");
extern const char msg_invalidValues[] __asm__("s_0824fa5c");
extern const char msg_invalidStart[] __asm__("s_0824fa98");
extern const char msg_notAvailable[] __asm__("s_0824f140");
extern const char msg_paramInitFailed[] __asm__("s_0824fac8");
extern const char msg_invalidProfile[] __asm__("s_0824fb18");
extern const char str_europe[] __asm__("s_0824fb50");
extern const char str_japan[] __asm__("s_0824fb58");
extern const char str_china[] __asm__("s_0824fb60");
extern const char str_korea[] __asm__("s_0824fb68");
extern const char msg_profileNotFound[] __asm__("s_0824fb70");
extern const char msg_addStartFailed[] __asm__("s_0824fb9c");
extern const char msg_addEndFailed[] __asm__("s_0824fbf0");
extern const char msg_addSortIdFailed[] __asm__("s_0824fc40");
extern const char msg_execFailed[] __asm__("s_0824fc90");
extern const char msg_respFailed[] __asm__("s_0824fd04");
extern const char msg_aborted[] __asm__("s_0824fd64");
extern const char msg_discarded[] __asm__("s_0824fdb8");

static int sPhonebook_GetSortId(struct Phonebook *pb, const char *profile, int *sortId)
{
    int ret = 1;

    if (profile == 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_invalidProfile);
    } else if (StarRec_PAL_strcmp(profile, str_europe) == 0)
        *sortId = 0;
    else {
        __asm__ ("" : "+r" (sortId));
        if (StarRec_PAL_strcmp(profile, str_japan) == 0)
            { register int one __asm__ ("r1") = 1; *sortId = one; }
        else if (StarRec_PAL_strcmp(profile, str_china) == 0)
            *sortId = 2;
        else if (StarRec_PAL_strcmp(profile, str_korea) == 0)
            *sortId = 3;
        else {
            CDispatcher_SendError2Router(pb->owner, msg_profileNotFound);
            ret = 5;
        }
    }
    return ret;
}

static int sPhonebook_GetPhonebook(struct Phonebook *pb, int storage, int start, int end, void *values)
{
    int ret;
    void *params = 0;
    int to = 0;
    int sortId = 0;
    int from;
    int *h;

    if (pb == 0)
        ret = 5;
    else if (values == 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_invalidValues);
    } else if (start <= 0) {
        ret = 4;
        CDispatcher_SendError2Router(pb->owner, msg_invalidStart);
    } else if (end <= 0) {
        ret = 4;
        CDispatcher_SendError2Router(pb->owner, msg_invalidStart);
    } else if (pb->available == 0) {
        ret = 3;
        CDispatcher_SendInfo2Router(pb->owner, msg_notAvailable);
    } else if (GCFStrArray_Init(&params) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_paramInitFailed);
    } else {
        ret = sPhonebook_GetSortId(pb, pb->profile, &sortId);
        if (ret == 1) {
            if (start > end) {
                __asm__ volatile ("");
                from = end - 1;
                to = start - 1;
            } else {
                from = start - 1;
                to = end - 1;
            }
            h = &pb->storages[storage].handle;
            if (*h == -1)
                ret = sPhonebook_ComposeStorage(pb, storage);
            if (ret == 1) {
                if (GCFStrArray_AddByInteger(params, from) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(pb->owner, msg_addStartFailed);
                } else if (GCFStrArray_AddByInteger(params, to) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(pb->owner, msg_addEndFailed);
                } else if (GCFStrArray_AddByInteger(params, sortId) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(pb->owner, msg_addSortIdFailed);
                } else if (PB_DataBasePluginExec_Call(pb, pb->mergeHandle, *h, 14, params, values) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(pb->owner, msg_execFailed);
                }
            }
        }
        if (params != 0)
            GCFStrArray_DeInit(&params);
    }
    return ret;
}

void PB_GcfMsgMgr_Call_GetPhonebookCB(void *arg, int status) __asm__("FUN_08055794");

void PB_GcfMsgMgr_Call_GetPhonebookCB(void *arg, int status)
{
    struct PB_getPhonebookCtx *ctx = arg;
    void *values = 0;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (Phonebook_GetControlMode(ctx->m) != 2) {
                ret = 3;
                CDispatcher_SendError2Router(ctx->m->owner, msg_notOpen);
            } else if (GCFStrArray_Init(&values) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(ctx->m->owner, msg_valuesInitFailed);
            } else
                ret = sPhonebook_GetPhonebook(ctx->m, ctx->storage, ctx->start, ctx->end, values);
            if (Phonebook_GetPhonebook_SysCallResp(ctx->m, ctx->req, ctx->storage, values, ret) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (Phonebook_GetPhonebook_SysCallResp(ctx->m, ctx->req, ctx->storage, 0, 6) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
