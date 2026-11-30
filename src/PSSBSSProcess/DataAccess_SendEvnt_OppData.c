/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0x38 - 0x04];
    const char *eventDestination;
};

extern const char msg_badDest[] __asm__("s_082dbd60");
extern const char msg_badObject[] __asm__("s_082dbda0");
extern const char msg_badData[] __asm__("s_082dbddc");
extern const char msg_tooLong[] __asm__("s_082dbe10");
extern const char str_evnt[] __asm__("s_082dbe6c");
extern const char msg_status[] __asm__("s_082dbe84");
extern const char key_status[] __asm__("s_082dbed8");
extern const char msg_appendStatus[] __asm__("s_082dbee0");
extern const char key_data[] __asm__("s_082da62c");
extern const char msg_appendData[] __asm__("s_082dbf38");
extern const char msg_send[] __asm__("s_082dbf8c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DaObject_toStr(int v, const char **out) __asm__("FUN_080626a8");

int DataAccess_SendEvnt_OppData(struct DataAccess *m, int status, void *pOppObject, const char *pData,
                                unsigned int dataLen) __asm__("FUN_080bbbb4");

int DataAccess_SendEvnt_OppData(struct DataAccess *m, int status, void *pOppObject, const char *pData,
                                unsigned int dataLen)
{
    int ret = 0;
    void *evnt = 0;
    const char *str = 0;

    if (m == 0)
        ret = 1;
    else if (m->owner == 0)
        ret = 1;
    else if (m->eventDestination == 0) {
        CDispatcher_SendError2Router(m->owner, msg_badDest);
        ret = 1;
    } else if (pOppObject == 0) {
        CDispatcher_SendError2Router(m->owner, msg_badObject);
        ret = 1;
    } else if (pData == 0) {
        CDispatcher_SendError2Router(m->owner, msg_badData);
        ret = 1;
    } else if (dataLen > 0x800) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_tooLong);
    } else if (GCFStruct_CreateEvnt(m->eventDestination, str_evnt, &evnt) != 0)
        ret = 1;
    else {
        if (DaObject_toStr(status, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_status);
            GCFStruct_FreeGCFStruct(evnt);
        } else if (GCFStruct_AppendIdentFV(evnt, key_status, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendStatus);
            GCFStruct_FreeGCFStruct(evnt);
        }
        if (GCFStruct_AppendStringFV(evnt, key_data, pData) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendData);
            GCFStruct_FreeGCFStruct(evnt);
        } else if (CDispatcher_SendGCFStruct2Router(m->owner, evnt) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_send);
            GCFStruct_FreeGCFStruct(evnt);
        }
    }
    return ret;
}
