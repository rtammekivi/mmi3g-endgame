/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_oppState {
    char pad00[16];
    int single;
};

struct DataAccess {
    void *owner;
    char pad04[56 - 4];
    const char *eventDest;
    char pad3c[0x154 - 60];
    struct DA_oppState *opp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **gcf) __asm__("FUN_08048ab8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
int OppObjtype_toStr(int v, const char **out) __asm__("FUN_080626c4");

extern const char d_fmtIndex[] __asm__("d_082dbb9a");
extern const char id_name[] __asm__("s_082da92c");
extern const char msg_noEventDest[] __asm__("s_082dba84");
extern const char msg_noObjectName[] __asm__("s_082dbac4");
extern const char msg_badHandle[] __asm__("s_082dbb00");
extern const char str_evOppInfo[] __asm__("s_082dbb44");
extern const char msg_createFailed[] __asm__("s_082dbb5c");
extern const char msg_typeString[] __asm__("s_082dbba0");
extern const char id_type[] __asm__("s_082dbbf4");
extern const char msg_appendType[] __asm__("s_082dbbfc");
extern const char msg_appendName[] __asm__("s_082dbc50");
extern const char id_length[] __asm__("s_082dbca4");
extern const char msg_appendLength[] __asm__("s_082dbcac");
extern const char msg_sendFailed[] __asm__("s_082dbd08");

int DataAccess_SendEvnt_OppInfo(struct DataAccess *m, int handle, int objType, const char *objectName,
                                int length, unsigned int index) __asm__("FUN_080bb9f4");

int DataAccess_SendEvnt_OppInfo(struct DataAccess *m, int handle, int objType, const char *objectName,
                                int length, unsigned int index)
{
    int ret = 0;
    void *gcf = 0;
    const char *typeStr = 0;
    char name[136];
    char num[12];

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (m->eventDest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEventDest);
    } else if (objectName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noObjectName);
    } else if (handle < 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badHandle);
    } else if (GCFStruct_CreateEvnt(m->eventDest, str_evOppInfo, &gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_createFailed);
    } else {
        if (index > 1 && m->opp->single == 0) {
            StarRec_PAL_sprintf(num, d_fmtIndex + 2, index);
            StarRec_PAL_strcpy(name, num);
            StarRec_PAL_strcat(name, objectName);
        } else
            StarRec_PAL_strcpy(name, objectName);
        if (OppObjtype_toStr(objType, &typeStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_typeString);
            GCFStruct_FreeGCFStruct(gcf);
        } else if (GCFStruct_AppendIdentFV(gcf, id_type, typeStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendType);
            GCFStruct_FreeGCFStruct(gcf);
        } else if (GCFStruct_AppendStringFV(gcf, id_name, name) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendName);
            GCFStruct_FreeGCFStruct(gcf);
        } else if (GCFStruct_AppendIntFV(gcf, id_length, length) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_appendLength);
            GCFStruct_FreeGCFStruct(gcf);
        } else if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            GCFStruct_FreeGCFStruct(gcf);
        }
    }
    return ret;
}
