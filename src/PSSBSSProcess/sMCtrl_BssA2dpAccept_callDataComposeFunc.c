/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct A2dpAccept_req {
    void *owner;
    char *remoteAddr;
    int localStreamRole;
    char *audioConf;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int MCtrl_GetStreamRoleString(int role, const char **out) __asm__("FUN_081fb940");
int sMCtrl_BssA2dpAccept_callDataComposeFunc(void *gcf, struct A2dpAccept_req *req) __asm__("FUN_0822bc04");

extern const char msg_badGcf[] __asm__("s_08393820");
extern const char id_remoteAddr[] __asm__("s_08392aec");
extern const char msg_remoteAddrFailed[] __asm__("s_08393874");
extern const char msg_roleFailed[] __asm__("s_083938dc");
extern const char id_localStreamRole[] __asm__("s_08392bc0");
extern const char msg_localStreamRoleFailed[] __asm__("s_0839393c");
extern const char id_audioConf[] __asm__("s_08392cb0");
extern const char msg_audioConfFailed[] __asm__("s_083939a8");

int sMCtrl_BssA2dpAccept_callDataComposeFunc(void *gcf, struct A2dpAccept_req *req)
{
    int ret = 0;
    const char *role = 0;
    register int busy asm ("r11");

    asm ("" : "=r" (busy));

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_badGcf);
    } else if (GCFStruct_AppendStringFV(gcf, id_remoteAddr, req->remoteAddr) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_remoteAddrFailed);
    } else if (MCtrl_GetStreamRoleString(req->localStreamRole, &role) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_roleFailed);
    } else if (GCFStruct_AppendIdentFV(gcf, id_localStreamRole, role) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_localStreamRoleFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_audioConf, req->audioConf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_audioConfFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
