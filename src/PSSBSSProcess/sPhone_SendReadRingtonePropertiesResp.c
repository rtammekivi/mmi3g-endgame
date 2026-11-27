/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendReadRingtonePropertiesResp(struct sPhone *p, void *gcf, int minIndex, int maxIndex, int minVolume,
                                          int maxVolume, const char *result) __asm__("FUN_0812a388");

extern const char msg_rtParam[] __asm__("s_083227c0");
extern const char id_minIndex[] __asm__("s_083227fc");
extern const char id_maxIndex[] __asm__("s_08322808");
extern const char id_minVolume[] __asm__("s_08322814");
extern const char id_maxVolume[] __asm__("s_08322820");
extern const char msg_rtAppendInt[] __asm__("s_0832282c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_rtAppendIdent[] __asm__("s_08322878");
extern const char msg_rtSend[] __asm__("s_083228c4");

int sPhone_SendReadRingtonePropertiesResp(struct sPhone *p, void *gcf, int minIndex, int maxIndex, int minVolume,
                                          int maxVolume, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_rtParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_minIndex, minIndex) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rtAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_maxIndex, maxIndex) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rtAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_minVolume, minVolume) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rtAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_maxVolume, maxVolume) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rtAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rtAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_rtSend);
        err = 1;
    }
    return err;
}
