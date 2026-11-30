/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x164 - 0x004];
    char bdAddr[32];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");

extern const char msg_badHandle[] __asm__("s_08269eac");
extern const char msg_badType[] __asm__("s_08269ee0");
extern const char msg_badAddr[] __asm__("s_08269f1c");
extern const char msg_respFailed[] __asm__("s_08269f5c");
extern const char id_bdAddr[] __asm__("s_08269fa8");
extern const char msg_bdAddrFailed[] __asm__("s_08269fb0");
extern const char str_nullAddr[] __asm__("s_0826a000");
extern const char msg_addrLong[] __asm__("s_0826a014");
extern const char msg_strncpyFailed[] __asm__("s_0826a058");
extern const char str_result[] __asm__("s_082683e4");
extern const char s_OK[] __asm__("s_08269988");
extern const char msg_sendFailed[] __asm__("s_0826a0a8");

int sDataAccess_SetParameterCallback(struct DataAccess *m, int *call) __asm__("FUN_08066098");

int sDataAccess_SetParameterCallback(struct DataAccess *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *bdAddr = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badHandle);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (m->bdAddr == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badAddr);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetString(call, id_bdAddr, &bdAddr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_bdAddrFailed);
            bdAddr = str_nullAddr;
        }
        if (StarRec_PAL_strlen(bdAddr) > 31) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_addrLong);
        } else {
            StarRec_PAL_memset(m->bdAddr, 0, sizeof(m->bdAddr));
            if (StarRec_PAL_strncpy(m->bdAddr, bdAddr, StarRec_PAL_strlen(bdAddr)) == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_strncpyFailed);
            }
        }
        if (DataAccess_SendGCFResp(m, resp, str_result, s_OK) != 0) {
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
