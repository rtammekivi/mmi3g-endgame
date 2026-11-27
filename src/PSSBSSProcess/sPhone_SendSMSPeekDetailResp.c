/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendSMSPeekDetailResp(struct sPhone *p, void *gcf, const char *serviceCenter, int year, int month,
                                 int day, int hour, int minute, int second, int timezone, const char *name,
                                 const char *number, const char *status, const char *text,
                                 const char *result) __asm__("FUN_08127f40");

extern const char msg_pdParam[] __asm__("s_08320478");
extern const char id_serviceCenter[] __asm__("s_083204ac");
extern const char msg_pdAppendString[] __asm__("s_083204bc");
extern const char id_year[] __asm__("s_08320500");
extern const char id_month[] __asm__("s_08320508");
extern const char d_0832050e[] __asm__("d_0832050e");
extern const char id_hour[] __asm__("s_08320514");
extern const char id_minute[] __asm__("s_0832051c");
extern const char id_second[] __asm__("s_08320524");
extern const char id_timezone[] __asm__("s_0832052c");
extern const char msg_pdAppendInt[] __asm__("s_08320538");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char id_number[] __asm__("s_08319010");
extern const char id_status[] __asm__("s_08320578");
extern const char msg_pdAppendIdent[] __asm__("s_08320580");
extern const char id_text[] __asm__("s_083205c4");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_pdSend[] __asm__("s_083205cc");

int sPhone_SendSMSPeekDetailResp(struct sPhone *p, void *gcf, const char *serviceCenter, int year, int month,
                                 int day, int hour, int minute, int second, int timezone, const char *name,
                                 const char *number, const char *status, const char *text, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || serviceCenter == 0 || name == 0 || number == 0 || status == 0 || text == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_pdParam);
        err = 1;
    } else {
        if (GCFStruct_AppendStringFV(gcf, id_serviceCenter, serviceCenter) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendString);
            err = 1;
        } else if (GCFStruct_AppendIntFV(gcf, id_year, year) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendInt);
            err = 1;
        } else if (GCFStruct_AppendIntFV(gcf, id_month, month) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendInt);
            err = 1;
        } else if (GCFStruct_AppendIntFV(gcf, d_0832050e + 2, day) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendInt);
            err = 1;
        } else if (GCFStruct_AppendIntFV(gcf, id_hour, hour) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendInt);
            err = 1;
        } else if (GCFStruct_AppendIntFV(gcf, id_minute, minute) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendInt);
            err = 1;
        } else if (GCFStruct_AppendIntFV(gcf, id_second, second) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendInt);
            err = 1;
        } else if (GCFStruct_AppendIntFV(gcf, id_timezone, timezone) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendInt);
            err = 1;
        }
        if (GCFStruct_AppendStringFV(gcf, id_name, name) != 0) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_pdAppendString);
        }
        if (GCFStruct_AppendStringFV(gcf, id_number, number) != 0) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_pdAppendString);
        }
        if (GCFStruct_AppendIdentFV(gcf, id_status, status) != 0) {
            err = 1;
            CDispatcher_SendError2Router(p->owner, msg_pdAppendIdent);
        }
        if (GCFStruct_AppendStringFV(gcf, id_text, text) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendString);
            err = 1;
        } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdAppendIdent);
            err = 1;
        } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_pdSend);
            err = 1;
        }
    }
    return err;
}
