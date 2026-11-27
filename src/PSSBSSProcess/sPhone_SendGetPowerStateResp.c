/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetPowerStateResp(struct sPhone *p, void *gcf, const char *powerState, const char *result) __asm__("FUN_081250f4");

extern const char msg_psParam[] __asm__("s_0831cc34");
extern const char id_powerState[] __asm__("s_0831cc68");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_psAppend[] __asm__("s_0831cc74");
extern const char msg_psSend[] __asm__("s_0831ccb8");

int sPhone_SendGetPowerStateResp(struct sPhone *p, void *gcf, const char *powerState, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_psParam);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_powerState, powerState) != 0
               || GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_psAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_psSend);
        err = 1;
    }
    return err;
}
