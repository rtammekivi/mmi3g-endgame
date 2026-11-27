/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfSrv {
    void *owner;
    char pad4[0x5d8 - 4];
    const char *testAddr;
    const char *testPasskey;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *msg, const char *name, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
void *RemoteCtrl_GetGcfStruct(struct GcfSrv *c, const char *name) __asm__("FUN_080fd19c");
int RemoteCtrl_SendGcfMsg(struct GcfSrv *c, void *gcf) __asm__("FUN_080fd3e0");
int RemoteCtrl_EvntTestPasskeyReq(void *handle, void *msg) __asm__("FUN_080ffcdc");

extern const char name_gapPasskeySet[] __asm__("s_082eb224");
extern const char str_address[] __asm__("s_082ed7ac");
extern const char str_passkey[] __asm__("s_082ee9e0");
extern const char str_defaultPasskey[] __asm__("s_082eea3c");
extern const char str_authentication[] __asm__("s_082eeaa0");
extern const char str_authAccept[] __asm__("s_082eeab0");
extern const char str_trust[] __asm__("s_082eead0");
extern const char str_trustRevoke[] __asm__("s_082eead8");
extern const char msg_tpInvalid[] __asm__("s_082ee92c");
extern const char msg_tpGetAddr[] __asm__("s_082ee960");
extern const char msg_tpNoGcf[] __asm__("s_082ee9ac");
extern const char msg_tpTestPasskey[] __asm__("s_082ee9e8");
extern const char msg_tpDefaultPasskey[] __asm__("s_082eea50");
extern const char msg_tpAddItem[] __asm__("s_082eeaf0");
extern const char msg_tpSend[] __asm__("s_082eeb30");

int RemoteCtrl_EvntTestPasskeyReq(void *handle, void *msg)
{
    int failed = 0;
    struct GcfSrv *c;
    const char *addr = 0;
    void *gcf;

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_tpInvalid);
            failed = 1;
        } else if (GCFStruct_GetString(msg, str_address, &addr) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_tpGetAddr);
            failed = 1;
        } else {
            gcf = RemoteCtrl_GetGcfStruct(c, name_gapPasskeySet);
            if (gcf == 0) {
                CDispatcher_SendError2Router(c->owner, msg_tpNoGcf);
                failed = 1;
            } else {
                if (c->testPasskey != 0 && c->testAddr != 0 && StarRec_PAL_strcmp(addr, c->testAddr) == 0) {
                    if (GCFStruct_AppendStringFV(gcf, str_passkey, c->testPasskey) != 0) {
                        CDispatcher_SendError2Router(c->owner, msg_tpTestPasskey);
                        failed = 1;
                    }
                } else if (GCFStruct_AppendStringFV(gcf, str_passkey, str_defaultPasskey) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_tpDefaultPasskey);
                    failed = 1;
                }
                if ((failed == 0 && GCFStruct_AppendStringFV(gcf, str_address, addr) != 0)
                    || GCFStruct_AppendIdentFV(gcf, str_authentication, str_authAccept) != 0
                    || GCFStruct_AppendIdentFV(gcf, str_trust, str_trustRevoke) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_tpAddItem);
                    failed = 1;
                } else if (RemoteCtrl_SendGcfMsg(c, gcf) == 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_tpSend);
                    failed = 1;
                }
            }
        }
    }
    return failed;
}
