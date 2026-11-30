/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbStorageDataV2 {
    int f00;
    int handle;
};

struct Phonebook {
    void *owner;
    char pad04[0xb4 - 0x04];
    int available;
    char pad0b8[0x394 - 0xb8];
    int mergeHandle;
    char pad398[0x79c - 0x398];
    struct PbStorageDataV2 storages[7];
};

struct PbProperties {
    int storage;
    int used;
    int total;
    int access;
    int avail;
};

struct PB_getPropertiesCtx {
    struct Phonebook *m;
    void *req;
    int *list;
    unsigned int count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results)
    __asm__("FUN_0805b2c4");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int sPhonebook_ComposeStorage(struct Phonebook *pb, int storage) __asm__("FUN_08054c74");
int Phonebook_GetProperties_SysCallResp(struct Phonebook *pb, void *req, int result, struct PbProperties *props,
                                        unsigned int count) __asm__("FUN_0805d608");

extern const char msg_invalidList[] __asm__("s_0824f0fc");
extern const char msg_notAvailable[] __asm__("s_0824f140");
extern const char msg_callocFailed[] __asm__("s_0824f178");
extern const char msg_notOpen[] __asm__("s_0824f1c0");
extern const char msg_paramInitFailed[] __asm__("s_0824f1f8");
extern const char msg_resultInitFailed[] __asm__("s_0824f248");
extern const char msg_countFailed[] __asm__("s_0824f29c");
extern const char msg_getFailed[] __asm__("s_0824f30c");
extern const char msg_respFailed[] __asm__("s_0824f35c");
extern const char msg_sysCallRespFailed[] __asm__("s_0824f3b0");
extern const char msg_aborted[] __asm__("s_0824f414");
extern const char msg_discarded[] __asm__("s_0824f468");

static int sPhonebook_GetStorageSize(struct Phonebook *pb, int *handle, int *size)
{
    int ret = 1;
    void *params = 0;
    void *results = 0;

    if (pb == 0)
        ret = 5;
    else if (GCFStrArray_Init(&params) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_paramInitFailed);
    } else if (GCFStrArray_Init(&results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_resultInitFailed);
    } else if (PB_DataBasePluginExec_Call(pb, pb->mergeHandle, *handle, 7, params, results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_countFailed);
    } else if (GCFStrArray_GetAsInteger(results, 0, size) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_getFailed);
    }
    if (params != 0)
        GCFStrArray_DeInit(&params);
    if (results != 0)
        GCFStrArray_DeInit(&results);
    return ret;
}

static int sPhonebook_GetProperties(struct Phonebook *pb, int *list, unsigned int count, struct PbProperties **out)
{
    int ret = 1;
    int size = 0;
    struct PbProperties *props;
    unsigned int i;
    int *h;

    if (list == 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_invalidList);
    } else if (pb->available == 0) {
        ret = 3;
        CDispatcher_SendInfo2Router(pb->owner, msg_notAvailable);
    } else if ((props = StarRec_PAL_calloc(count, sizeof(*props))) == 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_callocFailed);
    } else {
        StarRec_PAL_memset(props, 0, count * sizeof(*props));
        for (i = 0; i < count; i++) {
            props[i].storage = list[i];
            props[i].used = -1;
            props[i].total = -1;
            props[i].access = 0;
            props[i].avail = 0;
        }
        if (Phonebook_GetControlMode(pb) != 2) {
            ret = 3;
            CDispatcher_SendError2Router(pb->owner, msg_notOpen);
        } else {
            for (i = 0; (i < count) & (ret == 1); i++) {
                h = &pb->storages[list[i]].handle;
                if (*h == -1)
                    ret = sPhonebook_ComposeStorage(pb, list[i]);
                if (ret == 1) {
                    ret = sPhonebook_GetStorageSize(pb, h, &size);
                    if (ret == 1) {
                        props[i].avail = 1;
                        props[i].used = size;
                        props[i].total = size;
                        props[i].access = 0;
                    }
                }
            }
            *out = props;
        }
    }
    return ret;
}

void PB_GcfMsgMgr_Call_GetPropertiesCB(void *arg, int status) __asm__("FUN_08054ef0");

void PB_GcfMsgMgr_Call_GetPropertiesCB(void *arg, int status)
{
    struct PB_getPropertiesCtx *ctx = arg;
    struct PbProperties *props = 0;
    struct Phonebook *m;
    int ret;

    if (ctx == 0)
        return;
    m = ctx->m;
    if (m != 0) {
        if (status == 1) {
            ret = sPhonebook_GetProperties(m, ctx->list, ctx->count, &props);
            if (Phonebook_GetProperties_SysCallResp(ctx->m, ctx->req, ret, props, ctx->count) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (Phonebook_GetProperties_SysCallResp(ctx->m, ctx->req, 6, 0, 0) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sysCallRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    if (props != 0)
        StarRec_PAL_MemFree(props);
    if (ctx->list != 0)
        StarRec_PAL_MemFree(ctx->list);
    StarRec_PAL_MemFree(ctx);
}
