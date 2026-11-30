/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
};

struct DD_storageDevice {
    int storage;
    int deviceId;
};

struct DD_callCtx {
    struct DD *m;
    void *req;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *StarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int sDeviceData_GetDeviceID(struct DD *m, unsigned int storage, int create, int *id) __asm__("FUN_0807c3dc");
int DeviceData_GetAvailableStorages_SysCallResp(struct DD *m, void *req, struct DD_storageDevice *list, unsigned int count,
                                         const int result) __asm__("FUN_0808aca4");

extern const char msg_notOpen[] __asm__("s_08289dc8");
extern const char msg_callocFailed[] __asm__("s_08289e10");
extern const char msg_respFailed[] __asm__("s_08289e60");
extern const char msg_abortRespFailed[] __asm__("s_08289ed0");
extern const char msg_aborted[] __asm__("s_08289f3c");
extern const char msg_discarded[] __asm__("s_08289fa0");

void DD_GcfMsgMgr_Call_GetAvailableStoragesCB(void *arg, int status) __asm__("FUN_0807cadc");

static int sDeviceData_GetAvailableStorages(struct DD *m, struct DD_storageDevice **list, unsigned int *count)
{
    int ret;
    unsigned int i;
    unsigned int n = 0;
    unsigned int k = 0;
    int found[15];

    if (DeviceData_GetControlMode(m) != 2) {
        ret = 3;
        CDispatcher_SendError2Router(m->owner, msg_notOpen);
    } else {
        StarRec_PAL_memset(found, 0, sizeof(found));
        *count = 0;
        for (i = 0; i < 15; i++) {
            ret = sDeviceData_GetDeviceID(m, i, 1, &found[i]);
            if (ret == 1)
                ;
            else if (ret == 2)
                ret = 1;
            else
                i = 15;
        }
        if (ret == 1) {
            for (i = 0; i < 15; i++)
                if (found[i] != 0)
                    n++;
            *list = StarRec_PAL_calloc(n, sizeof(**list));
            if (*list == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_callocFailed);
            } else {
                StarRec_PAL_memset(*list, 0, n * sizeof(**list));
                for (i = 0; i < 15; i++) {
                    if (found[i] != 0) {
                        (*list)[k].deviceId = found[i];
                        (*list)[k].storage = i;
                        k++;
                    }
                }
                *count = k;
            }
        }
    }
    return ret;
}

void DD_GcfMsgMgr_Call_GetAvailableStoragesCB(void *arg, int status)
{
    struct DD_callCtx *ctx = arg;
    struct DD_storageDevice *list = 0;
    unsigned int count = 0;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            ret = sDeviceData_GetAvailableStorages(ctx->m, &list, &count);
            if (DeviceData_GetAvailableStorages_SysCallResp(ctx->m, ctx->req, list, count, ret) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DeviceData_GetAvailableStorages_SysCallResp(ctx->m, ctx->req, 0, 0, 1) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (list != 0)
        StarRec_PAL_MemFree(list);
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
