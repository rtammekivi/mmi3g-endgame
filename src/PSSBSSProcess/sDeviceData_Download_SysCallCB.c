/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
    char pad10[12];
    void *shm;
};

struct GcfNode {
    struct GcfNode *next;
    char pad4[16];
    void *value;
};

struct DeviceData_listCall {
    struct DeviceData *m;
    void *resp;
    int *ids;
    int count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetNextFV4Name(void *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int SharedMemAccess_Set(void *shm, int *value) __asm__("FUN_0805c884");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int DeviceData_Download_SysCallResp(struct DeviceData *m, void *resp, int result, void *a, int b, int c) __asm__("FUN_0808aecc");
int DD_StorageTypeID(void *s, int *out) __asm__("FUN_08089b54");
void DD_GcfMsgMgr_Call_DownloadCB(void) __asm__("FUN_08082858");

extern const char msg_noCall[] __asm__("s_0829d128");
extern const char msg_badType[] __asm__("s_0829d170");
extern const char msg_respFailed[] __asm__("s_0829d1a8");
extern const char key_list[] __asm__("s_0829c648");
extern const char msg_getListFailed[] __asm__("s_0829d1fc");
extern const char msg_countFailed[] __asm__("s_0829d26c");
extern const char msg_emptyList[] __asm__("s_0829d2c4");
extern const char msg_mallocFailed[] __asm__("s_0829d310");
extern const char msg_callocFailed[] __asm__("s_0829d360");
extern const char msg_idFailed[] __asm__("s_0829d3b0");
extern const char msg_setFailed[] __asm__("s_0829d3fc");
extern const char msg_insertFailed[] __asm__("s_0829d460");
extern const char msg_sendFailed[] __asm__("s_0829d4b4");

int sDeviceData_Download_SysCallCB(struct DeviceData *m, int *call) __asm__("FUN_0808b0f4");

int sDeviceData_Download_SysCallCB(struct DeviceData *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    int count = 0;
    int i = 0;
    int v;
    struct GcfNode *list = 0;
    int result = 4;
    struct DeviceData_listCall *sc;
    struct GcfNode *e;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetNextFV4Name((void *)call[6], key_list, &list) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getListFailed);
        } else if (GCFStruct_CountListElements(list, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_countFailed);
        } else if (count == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_emptyList);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            ret = 1;
            result = 5;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else if ((sc->ids = internStarRec_PAL_calloc(count, 4)) == 0) {
            internStarRec_PAL_free(sc);
            ret = 1;
            result = 5;
            CDispatcher_SendError2Router(m->owner, msg_callocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            sc->count = count;
            e = list->value;
            while (e != 0) {
                if (DD_StorageTypeID(e->value, &sc->ids[i]) != 0) {
                    internStarRec_PAL_free(sc->ids);
                    internStarRec_PAL_free(sc);
                    result = 5;
                    ret = 1;
                    e = 0;
                    CDispatcher_SendError2Router(m->owner, msg_idFailed);
                } else {
                    e = e->next;
                    i++;
                }
            }
            if (ret == 0) {
                v = 0;
                if (SharedMemAccess_Set(m->shm, &v) != 0) {
                    result = 5;
                    CDispatcher_SendError2Router(m->owner, msg_setFailed);
                } else if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, DD_GcfMsgMgr_Call_DownloadCB) != 0) {
                    ret = 1;
                    internStarRec_PAL_free(sc->ids);
                    internStarRec_PAL_free(sc);
                    result = 5;
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                }
            }
        }
        if (ret == 1) {
            if (DeviceData_Download_SysCallResp(m, resp, result, 0, 0, 0) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
