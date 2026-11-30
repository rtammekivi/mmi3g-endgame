/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[24 - 4];
    void *oacore;
    char pad1c[76 - 28];
    int devProp;
    char pad50[84 - 80];
    int deviceId;
    char pad58[0x110 - 88];
    int btDevice;
    char instance[1];
};

struct VCard_callCtx {
    struct VCard *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_GetNumOfItems(void *a, int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int ObjectAccessCore_DevProp_GetDevices(void *db, int prop, void *names, void *values, void *ids) __asm__("FUN_08075420");
int VCardDyn_PhoneCtrlGetInstProps_Call(struct VCard *vc, void *instance, char *address) __asm__("FUN_0809ffa0");
int VCardDyn_GetAvailableStorage_SysCallResp(struct VCard *vc, void *gcf, int deviceId, int result) __asm__("FUN_080a1e1c");

extern const char msg_initNames[] __asm__("s_082b5094");
extern const char msg_initValues[] __asm__("s_082b50ec");
extern const char msg_initIds[] __asm__("s_082b5148");
extern const char str_storage[] __asm__("s_082b51a0");
extern const char msg_addStorage[] __asm__("s_082b51a8");
extern const char str_btDev[] __asm__("s_082b51f8");
extern const char str_vcardStorage[] __asm__("s_082b5210");
extern const char msg_addStorageValue[] __asm__("s_082b5220");
extern const char msg_instProps[] __asm__("s_082b5278");
extern const char str_btaddr[] __asm__("s_082b52cc");
extern const char msg_addBtaddr[] __asm__("s_082b52d4");
extern const char msg_addBtaddrValue[] __asm__("s_082b5324");
extern const char msg_getDevices[] __asm__("s_082b537c");
extern const char msg_numItems[] __asm__("s_082b53dc");
extern const char msg_asInteger[] __asm__("s_082b5430");
extern const char msg_multiple[] __asm__("s_082b5484");
extern const char msg_aborted[] __asm__("s_082b54c0");
extern const char msg_discarded[] __asm__("s_082b5514");

void VCardDyn_GcfMsgMgr_Call_GetAvailableStorageCB(void *arg, int status) __asm__("FUN_0809bf78");

static int sVCardDyn_GetAvailableStorage(struct VCard *vc)
{
    int ret = 1;
    void *names = 0;
    void *values = 0;
    void *ids = 0;
    int n = 0;
    char address[18];

    if (GCFStrArray_Init(&names) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_initNames);
    } else if (GCFStrArray_Init(&values) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_initValues);
    } else if (GCFStrArray_Init(&ids) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_initIds);
    } else if (GCFStrArray_Add(names, str_storage) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_addStorage);
    } else if (GCFStrArray_Add(values, vc->btDevice != 0 ? str_btDev : str_vcardStorage) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_addStorageValue);
    } else if (vc->btDevice != 0) {
        StarRec_PAL_memset(address, 0, sizeof(address));
        if (VCardDyn_PhoneCtrlGetInstProps_Call(vc, vc->instance, address) == 1) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_instProps);
        } else if (GCFStrArray_Add(names, str_btaddr) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_addBtaddr);
        } else if (GCFStrArray_Add(values, address) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_addBtaddrValue);
        }
    }
    if (ret == 1 && vc != 0) {
        if (ObjectAccessCore_DevProp_GetDevices(vc->oacore, vc->devProp, names, values, ids) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_getDevices);
        } else if (GCFStrArray_GetNumOfItems(ids, &n) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_numItems);
        } else if (n == 1) {
            if (GCFStrArray_GetAsInteger(ids, 0, &vc->deviceId) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(vc->owner, msg_asInteger);
            }
        } else if (n == 0)
            vc->deviceId = 0;
        else {
            ret = 5;
            CDispatcher_SendError2Router(vc->owner, msg_multiple);
        }
    }
    if (names != 0)
        GCFStrArray_DeInit(&names);
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (ids != 0)
        GCFStrArray_DeInit(&ids);
    return ret;
}

void VCardDyn_GcfMsgMgr_Call_GetAvailableStorageCB(void *arg, int status)
{
    struct VCard_callCtx *ctx = arg;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (VCardDyn_GetAvailableStorage_SysCallResp(ctx->m, ctx->req, ctx->m->deviceId,
                                                         sVCardDyn_GetAvailableStorage(ctx->m)) == 0)
                ctx->req = 0;
        } else if (status == 2)
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
