/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x16c - 0x04];
    void *oacore;
};

struct SMS_deliverEvnt {
    struct SMS *m;
    char data[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int itostr(int value, char **out);
int sSMS_OpenDevice(struct SMS *m, int *id, int storage, int create) __asm__("FUN_080916bc");
int sSMS_Insert(struct SMS *m, void *data, int tag, int deviceId, int *entryId, int *objectId) __asm__("FUN_08092f2c");
int ObjectAccessCore_OICmplx_SetField(void *db, int object, int field, const char *name, const char *value)
    __asm__("FUN_08077aa0");
int SMS_PhoneSMSDeliverAck_Call(struct SMS *m, int *pResult) __asm__("FUN_080974bc");
int SMS_Received_Event(struct SMS *p, int a, int b) __asm__("FUN_080961d4");

extern const char d_idx[] __asm__("d_082a8983");
extern const char msg_createDevice[] __asm__("s_082a88cc");
extern const char msg_insert[] __asm__("s_082a8910");
extern const char msg_itostr[] __asm__("s_082a894c");
extern const char msg_setField[] __asm__("s_082a8988");
extern const char msg_ack[] __asm__("s_082a89dc");
extern const char msg_received[] __asm__("s_082a8a28");
extern const char msg_discarded[] __asm__("s_082a8a70");

void SMS_GcfMsgMgr_Event_PhoneSMSDeliverCB(void *arg, int status) __asm__("FUN_08093084");

void SMS_GcfMsgMgr_Event_PhoneSMSDeliverCB(void *arg, int status)
{
    struct SMS_deliverEvnt *evt = arg;
    char *str = 0;
    int objectId = 0;
    int entryId = 0;
    int deviceId = 0;
    int result;
    int r;

    if (evt == 0)
        return;
    if (evt->m != 0) {
        if (status == 1) {
            if (sSMS_OpenDevice(evt->m, &deviceId, 3, 1) != 1)
                CDispatcher_SendError2Router(evt->m->owner, msg_createDevice);
            else {
                r = sSMS_Insert(evt->m, evt->data, 12345, deviceId, &entryId, &objectId);
                if (r != 1 && r != 7)
                    CDispatcher_SendError2Router(evt->m->owner, msg_insert);
                else if (itostr(objectId, &str) == 0)
                    CDispatcher_SendError2Router(evt->m->owner, msg_itostr);
                else {
                    if (ObjectAccessCore_OICmplx_SetField(evt->m->oacore, objectId, 6, d_idx + 1, str) != 1)
                        CDispatcher_SendError2Router(evt->m->owner, msg_setField);
                    else {
                        if (SMS_PhoneSMSDeliverAck_Call(evt->m, &result) != 0)
                            CDispatcher_SendError2Router(evt->m->owner, msg_ack);
                        if (SMS_Received_Event(evt->m, objectId, 3) != 0)
                            CDispatcher_SendError2Router(evt->m->owner, msg_received);
                    }
                    internStarRec_PAL_free(str);
                }
            }
        } else
            CDispatcher_SendInfo2Router(evt->m->owner, msg_discarded);
    }
    internStarRec_PAL_free(evt);
}
