/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x9c - 0x004];
    void *gcfMsgMgr;
};

struct GcfEvnt {
    int type;
    int f4;
    int f8;
    int fc;
    int f10;
    const char *name;
};

struct DataAccess_evnt {
    struct DataAccess *m;
    char name[128];
    char param[128];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, int n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
void DataAccess_Handle_IrmcEvntCB(void) __asm__("FUN_080ba1a0");

extern const char msg_badEvnt[] __asm__("s_0826c31c");
extern const char msg_badType[] __asm__("s_0826c360");
extern const char id_parameter[] __asm__("s_0826c398");
extern const char msg_paramFailed[] __asm__("s_0826c3a4");
extern const char msg_paramLong[] __asm__("s_0826c3fc");
extern const char msg_mallocFailed[] __asm__("s_0826c460");
extern const char msg_nameLen[] __asm__("s_0826c49c");
extern const char msg_nameCopy[] __asm__("s_0826c4e0");
extern const char msg_paramLen[] __asm__("s_0826c528");
extern const char msg_paramCopy[] __asm__("s_0826c568");
extern const char msg_insertFailed[] __asm__("s_0826c5ac");

int sDataAccess_Handle_ImrcEvnt(struct DataAccess *m, struct GcfEvnt *evnt) __asm__("FUN_08067960");

int sDataAccess_Handle_ImrcEvnt(struct DataAccess *m, struct GcfEvnt *evnt)
{
    int ret = 0;
    const char *param = 0;
    struct DataAccess_evnt *ev;

    if (m == 0)
        ret = 1;
    else if (evnt == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badEvnt);
    } else if (evnt->type != 4) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_GetString(evnt, id_parameter, &param) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_paramFailed);
    } else if (StarRec_PAL_strlen(param) > 127) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_paramLong);
    } else if ((ev = internStarRec_PAL_malloc(sizeof(*ev))) == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
    } else {
        StarRec_PAL_memset(ev, 0, sizeof(*ev));
        ev->m = m;
        if (StarRec_PAL_strlen(evnt->name) > 128) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_nameLen);
        } else if (StarRec_PAL_strcpy(ev->name, evnt->name) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_nameCopy);
        }
        if (StarRec_PAL_strlen(param) > 128) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_paramLen);
        } else if (StarRec_PAL_strcpy(ev->param, param) == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_paramCopy);
        }
        if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, ev, DataAccess_Handle_IrmcEvntCB) != 0) {
            internStarRec_PAL_free(ev);
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_insertFailed);
        }
    }
    return ret;
}
