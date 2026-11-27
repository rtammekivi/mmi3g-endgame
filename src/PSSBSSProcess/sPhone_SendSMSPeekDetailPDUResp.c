/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendSMSPeekDetailPDUResp(struct sPhone *p, void *gcf, const char *name, const char *status, const char *pdu, const char *result) __asm__("FUN_0812a9d0");

extern const char msg_pduParam[] __asm__("s_08323088");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char msg_pduString[] __asm__("s_083230c0");
extern const char id_status[] __asm__("s_08320578");
extern const char msg_pduIdent[] __asm__("s_08323108");
extern const char id_pdu[] __asm__("s_08323108+0x48");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_pduSend[] __asm__("s_08323154");

int sPhone_SendSMSPeekDetailPDUResp(struct sPhone *p, void *gcf, const char *name, const char *status, const char *pdu, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || name == 0 || status == 0 || pdu == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_pduParam);
        err = 1;
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_name, name) != 0) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_pduString);
        }
        if (GCFStruct_AppendIdentFV(gcf, id_status, status) != 0) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_pduIdent);
        }
        if (GCFStruct_AppendStringFV(gcf, id_pdu, pdu) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pduString);
            err = 1;
        } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pduIdent);
            err = 1;
        } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pduSend);
            err = 1;
        }
    }
    return err;
}
