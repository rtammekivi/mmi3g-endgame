/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SyncMlObject {
    char pad00[0x34];
    void *dsdk;
    int f38;
    void *resp;
    int f40;
};

struct DataAccessSync {
    int state;
    int f04;
    int phase;
    int step;
    char pad10[0x20 - 0x10];
    int mode;
};

struct DataAccess {
    void *owner;
    char pad04[0xbc - 0x04];
    struct DataAccessSync sync;
    char pad0e0[0x15c - 0xe0];
    struct SyncMlObject *syncMl;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int dsdk_Abort(void *d) __asm__("FUN_080907b4");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");

extern const char msg_badType[] __asm__("s_0826a104");
extern const char msg_noSyncMl[] __asm__("s_0826a140");
extern const char str_notAllowed[] __asm__("s_0826a188");
extern const char str_ok[] __asm__("s_08269988");
extern const char str_systemError[] __asm__("s_08269890");
extern const char msg_abortFailed[] __asm__("s_0826a1a0");
extern const char msg_noResp[] __asm__("s_0826a1ec");
extern const char id_result[] __asm__("s_082683e4");
extern const char msg_respFailed[] __asm__("s_0826a22c");

int sDataAccess_Synchronize_AbortCB(struct DataAccess *da, int *call) __asm__("FUN_080661e4");

int sDataAccess_Synchronize_AbortCB(struct DataAccess *da, int *call)
{
    const char *result;
    int ret = 0;

    if (da == 0)
        ret = 1;
    else if (call == 0)
        ret = 1;
    else if (call[0] != 3) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badType);
    } else if (da->syncMl == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_noSyncMl);
    } else {
        if (da->sync.state != 1 || da->sync.phase != 8 || da->sync.step != 12 || da->sync.mode != 5) {
            result = str_notAllowed;
            ret = 1;
        } else {
            result = str_ok;
            if (dsdk_Abort(da->syncMl->dsdk) != 1) {
                ret = 1;
                result = str_systemError;
                CDispatcher_SendError2Router(da->owner, msg_abortFailed);
            }
            da->sync.step = 11;
        }
        if (ret == 1) {
            __asm__ ("" : : "r" (result));
            if (da->syncMl->resp == 0)
                CDispatcher_SendError2Router(da->owner, msg_noResp);
            else if (DataAccess_SendGCFResp(da, da->syncMl->resp, id_result, result) != 0)
                CDispatcher_SendError2Router(da->owner, msg_respFailed);
            da->syncMl->f38 = 0xff;
            da->syncMl->resp = 0;
            da->syncMl->f40 = 0;
        }
    }
    return ret;
}
