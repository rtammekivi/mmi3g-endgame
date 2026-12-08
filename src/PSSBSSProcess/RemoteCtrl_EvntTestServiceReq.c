/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfSrv {
    void *owner;
    char pad4[0x5e0 - 4];
    unsigned char used;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *msg, const char *name, const char **value) __asm__("FUN_08048268");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
void *RemoteCtrl_GetGcfStruct(struct GcfSrv *c, const char *name) __asm__("FUN_080fd19c");
int RemoteCtrl_SendGcfMsg(struct GcfSrv *c, void *gcf) __asm__("FUN_080fd3e0");
int RemoteCtrl_EvntTestServiceReq(void *handle, void *msg) __asm__("FUN_080ffe40");

extern const char name_gapServiceConnect[] __asm__("s_082eb120");
extern const char str_device[] __asm__("s_082ed750");
extern const char str_RcCtrl[] __asm__("s_082ed758");
extern const char str_instance[] __asm__("s_082ed760");
extern const char str_REMOTE1[] __asm__("s_082ed76c");
extern const char str_REMOTE2[] __asm__("s_082eec68");
extern const char str_REMOTE3[] __asm__("s_082eec70");
extern const char str_address[] __asm__("s_082ed7ac");
extern const char str_service[] __asm__("s_082ed800");
extern const char msg_tsInvalid[] __asm__("s_082eeb68");
extern const char msg_tsGetAddr[] __asm__("s_082eeb9c");
extern const char msg_tsGetService[] __asm__("s_082eebe8");
extern const char msg_tsNoGcf[] __asm__("s_082eec34");
extern const char msg_tsAddItem[] __asm__("s_082eec78");
extern const char msg_tsSend[] __asm__("s_082eecb8");

int RemoteCtrl_EvntTestServiceReq(void *handle, void *msg0)
{
    register void *msg __asm__("r9") = msg0;
    int failed = 0;
    struct GcfSrv *c;
    const char *addr = 0;
    const char *service = 0;
    char instance[20];
    register void *gcf __asm__("r11");

    if (handle == 0) {
        failed = 1;
    } else {
        c = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(c->owner, msg_tsInvalid);
            failed = 1;
        } else if (GCFStruct_GetString(msg, str_address, &addr) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_tsGetAddr);
            failed = 1;
        } else if (GCFStruct_GetString(msg, str_service, &service) != 0) {
            CDispatcher_SendError2Router(c->owner, msg_tsGetService);
            failed = 1;
        } else {
            gcf = RemoteCtrl_GetGcfStruct(c, name_gapServiceConnect);
            if (gcf == 0) {
                CDispatcher_SendError2Router(c->owner, msg_tsNoGcf);
                failed = 1;
            } else {
                if ((c->used & 1) == 0) {
                    StarRec_PAL_strcpy(instance, str_REMOTE1);
                    c->used |= 1;
                } else if ((c->used & 2) == 0) {
                    StarRec_PAL_strcpy(instance, str_REMOTE2);
                    c->used |= 2;
                } else {
                    StarRec_PAL_strcpy(instance, str_REMOTE3);
                }
                if (GCFStruct_AppendStringFV(gcf, str_device, str_RcCtrl) != 0
                    || GCFStruct_AppendStringFV(gcf, str_instance, instance) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_tsAddItem);
                    failed = 1;
                }
            }
            if (failed != 1) {
                if (GCFStruct_AppendStringFV(gcf, str_address, addr) != 0
                    || GCFStruct_AppendStringFV(gcf, str_service, service) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_tsAddItem);
                    failed = 1;
                } else if (RemoteCtrl_SendGcfMsg(c, gcf) == 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_tsSend);
                    failed = 1;
                }
            }
        }
    }
    return failed;
}
