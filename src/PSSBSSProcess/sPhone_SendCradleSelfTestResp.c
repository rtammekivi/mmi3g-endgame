/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendCradleSelfTestResp(struct sPhone *p, void *gcf, const char *status, const char *audioConnection, const char *mobileConnection, const char *hwDefect, const char *result) __asm__("FUN_0812aca8");

extern const char msg_param[] __asm__("s_08323418");
extern const char id_status[] __asm__("s_08320578");
extern const char msg_status[] __asm__("s_0832344c");
extern const char id_audioConnection[] __asm__("s_08323498");
extern const char msg_audio[] __asm__("s_083234ac");
extern const char id_mobileCommunication[] __asm__("s_08323500");
extern const char msg_mobile[] __asm__("s_08323518");
extern const char id_hwDefect[] __asm__("s_0832356c");
extern const char msg_hwDefect[] __asm__("s_08323578");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_ident[] __asm__("s_083235c4");
extern const char msg_send[] __asm__("s_08323608");

int sPhone_SendCradleSelfTestResp(struct sPhone *p, void *gcf, const char *status, const char *audioConnection, const char *mobileConnection, const char *hwDefect, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_param);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_status, status) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_status);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_audioConnection, audioConnection) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_audio);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_mobileCommunication, mobileConnection) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_mobile);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_hwDefect, hwDefect) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_hwDefect);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_ident);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_send);
        err = 1;
    }
    return err;
}
