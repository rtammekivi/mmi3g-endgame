/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetTemperatureResp(struct sPhone *p, void *gcf, int temperature,
                                  const char *result) __asm__("FUN_08129f6c");

extern const char msg_gtParam[] __asm__("s_08322350");
extern const char id_temperature[] __asm__("s_08322384");
extern const char msg_gtAppendInt[] __asm__("s_08322390");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_gtAppendIdent[] __asm__("s_083223d4");
extern const char msg_gtSend[] __asm__("s_08322418");

int sPhone_SendGetTemperatureResp(struct sPhone *p, void *gcf, int temperature, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_gtParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_temperature, temperature) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_gtAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_gtAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_gtSend);
        err = 1;
    }
    return err;
}
