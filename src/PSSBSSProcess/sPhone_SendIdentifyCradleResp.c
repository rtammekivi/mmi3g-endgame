/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_SendIdentifyCradleResp(struct sPhone *p, void *gcf, int serviceId, int recordLocalId, const char *partNumber, const char *hwDate, const char *swDate, int suplierId, const char *manufacturingDate, const char *serialNumber, const char *result) __asm__("FUN_0812ab70");

extern const char msg_param[] __asm__("s_08323264");
extern const char id_serviceId[] __asm__("s_08323298");
extern const char id_recordLocalId[] __asm__("s_083232a4");
extern const char id_partNumber[] __asm__("s_083232b4");
extern const char id_hwDate[] __asm__("s_083232c0");
extern const char id_swDate[] __asm__("s_083232c8");
extern const char id_suplierId[] __asm__("s_083232d0");
extern const char msg_int[] __asm__("s_083232dc");
extern const char id_manufacturingDate[] __asm__("s_08323320");
extern const char id_serialNumber[] __asm__("s_08323334");
extern const char msg_string[] __asm__("s_08323344");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_ident[] __asm__("s_08323388");
extern const char msg_send[] __asm__("s_083233cc");

int sPhone_SendIdentifyCradleResp(struct sPhone *p, void *gcf, int serviceId, int recordLocalId, const char *partNumber, const char *hwDate, const char *swDate, int suplierId, const char *manufacturingDate, const char *serialNumber, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_param);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_serviceId, serviceId) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_int);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_recordLocalId, recordLocalId) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_int);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_partNumber, partNumber) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_int);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_hwDate, hwDate) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_string);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_swDate, swDate) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_string);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_suplierId, suplierId) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_int);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_manufacturingDate, manufacturingDate) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_string);
        err = 1;
    } else if (GCFStruct_AppendStringFV(gcf, id_serialNumber, serialNumber) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_string);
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
