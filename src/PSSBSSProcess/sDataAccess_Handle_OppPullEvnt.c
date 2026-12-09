/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_OppObject {
    char pad00[0x10];
    int state;
    char pad14[0x18 - 0x14];
    int handle;
    int pulling;
    char name[0xa0 - 0x20];
    int length;
    int status;
    char pada8[0x418c - 0xa8];
    long f418c;
};

struct DataAccess {
    void *owner;
    char pad04[0x54 - 0x04];
    int f54;
    char pad58[0x60 - 0x58];
    int mode;
    char pad64[0x9c - 0x64];
    void *gcfMsgMgr;
    char pada0[0x154 - 0xa0];
    struct DA_OppObject *oppObject;
};

struct DA_evnt {
    int type;
    char pad04[0x14 - 0x04];
    const char *name;
};

struct DA_oppEvnt {
    struct DataAccess *m;
    struct DA_OppObject *obj;
    const char *ev;
    int f0c;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
int BssOppPullcompleteStatus_fromStr(const char *s, int *out) __asm__("FUN_08062890");
void DataAccess_DeviceData_OppEvntPullCB(void) __asm__("FUN_08069c78");
void DataAccess_Phonebook_OppEvntPullCB(void) __asm__("FUN_080ba29c");

extern const char ev_pullStart[] __asm__("s_08267d94");
extern const char ev_pullComplete[] __asm__("s_08267dac");
extern const char id_status[] __asm__("s_0826a6fc");
extern const char id_handle[] __asm__("s_0826bbac");
extern const char id_name[] __asm__("s_0826c9f8");
extern const char id_length[] __asm__("s_0826ca58");
extern const char msg_noEvnt[] __asm__("s_0826c8b0");
extern const char msg_badType[] __asm__("s_0826c8f8");
extern const char msg_noObject[] __asm__("s_0826c930");
extern const char msg_malloc[] __asm__("s_0826c974");
extern const char msg_getInteger[] __asm__("s_0826c9b4");
extern const char msg_name[] __asm__("s_0826ca00");
extern const char msg_nameSize[] __asm__("s_0826ca60");
extern const char msg_strcpy[] __asm__("s_0826cac0");
extern const char msg_status[] __asm__("s_0826cb0c");
extern const char msg_statusId[] __asm__("s_0826cb5c");
extern const char msg_insert[] __asm__("s_0826cbb4");

int sDataAccess_Handle_OppPullEvnt(struct DataAccess *m, struct DA_evnt *ev) __asm__("FUN_08067c50");

int sDataAccess_Handle_OppPullEvnt(struct DataAccess *m, struct DA_evnt *ev)
{
    int ret = 0;
    struct DA_oppEvnt *e;
    const char *evName;
    struct DA_OppObject *obj;
    int *handle;
    const char *name;
    int *length;
    const char *statusStr;
    int status;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (ev->type != 4) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (m->oppObject == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noObject);
    } else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_malloc);
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        __asm__ ("" : "+r" (e));
        evName = ev->name;
        if (StarRec_PAL_strcmp(ev_pullStart, evName) == 0) {
            handle = 0;
            name = 0;
            length = 0;
            if (GCFStruct_GetInteger(ev, id_handle, &handle) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_getInteger);
            }
            if (GCFStruct_GetString(ev, id_name, &name) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_name);
            } else if (GCFStruct_GetInteger(ev, id_length, &length) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_getInteger);
            } else if (StarRec_PAL_strlen(name) > 127) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_nameSize);
            } else if (StarRec_PAL_strcpy(m->oppObject->name, name) == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_strcpy);
            }
            {
                struct DA_OppObject *o;
                int v;
                e->m = m;
                o = m->oppObject;
                v = 1;
                o->state = v;
                e->obj = o;
                v = *handle;
                o->handle = v;
                v = 1;
                o->pulling = v;
                o->length = *length;
                o->f418c = m->f54;
                e->ev = ev_pullStart;
            }
            if (m->mode == 1) {
                if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, DataAccess_DeviceData_OppEvntPullCB) != 0) {
                    internStarRec_PAL_free(e);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_insert);
                }
            } else if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, DataAccess_Phonebook_OppEvntPullCB) != 0) {
                internStarRec_PAL_free(e);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insert);
            }
        } else if (StarRec_PAL_strcmp(ev_pullComplete, evName) == 0) {
            statusStr = 0;
            status = 1;
            if (GCFStruct_GetIdentifier(ev, id_status, &statusStr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_status);
            } else if (BssOppPullcompleteStatus_fromStr(statusStr, &status) == 1) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_statusId);
            }
            e->m = m;
            obj = m->oppObject;
            obj->status = status;
            e->obj = obj;
            e->ev = ev_pullComplete;
            if (m->mode == 1) {
                if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, DataAccess_DeviceData_OppEvntPullCB) != 0) {
                    internStarRec_PAL_free(e);
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_insert);
                }
            } else if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, DataAccess_Phonebook_OppEvntPullCB) != 0) {
                internStarRec_PAL_free(e);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insert);
            }
        }
    }
    return ret;
}
