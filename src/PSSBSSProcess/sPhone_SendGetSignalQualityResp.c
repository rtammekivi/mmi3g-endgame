/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendGetSignalQualityResp(struct sPhone *p, void *gcf, int rssi, int ber, const char *result) __asm__("FUN_0812550c");

extern const char id_result[] __asm__("s_08318674");
extern const char id_rssi[] __asm__("s_0831d198");
extern const char d_0831d19d[] __asm__("d_0831d19d");
extern const char msg_param[] __asm__("s_0831d160");
extern const char msg_int[] __asm__("s_0831d1a4");
extern const char msg_ident[] __asm__("s_0831d1e8");
extern const char msg_send[] __asm__("s_0831d230");

int sPhone_SendGetSignalQualityResp(struct sPhone *p, void *gcf, int rssi, int ber, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_param);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_rssi, rssi) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_int);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, d_0831d19d + 3, ber) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_int);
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
