/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct VCard_gcf {
    char pad00[24];
    void *fields;
};

struct VCard_devDataEvt {
    struct VCard *vc;
    char key[32];
    int complete;
    char type[32];
    void *params;
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, void **node) __asm__("FUN_08047660");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_AddGcfFvStringList(void *a, void *fv) __asm__("FUN_08048a80");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
void VCardDyn_GcfMsgMgr_Event_DADeviceDataCB(void *arg, int status) __asm__("FUN_0809d2e0");

extern const char d_key[] __asm__("d_082beaee");
extern const char id_type[] __asm__("s_082bda50");
extern const char msg_badGcf[] __asm__("s_082be9f0");
extern const char msg_getType[] __asm__("s_082bea38");
extern const char id_complete[] __asm__("s_082bea8c");
extern const char msg_getComplete[] __asm__("s_082bea98");
extern const char msg_getKey[] __asm__("s_082beaf4");
extern const char id_param[] __asm__("s_082beb48");
extern const char msg_getParam[] __asm__("s_082beb50");
extern const char id_value[] __asm__("s_082beba8");
extern const char msg_getValue[] __asm__("s_082bebb0");
extern const char msg_malloc[] __asm__("s_082bec08");
extern const char msg_initParam[] __asm__("s_082bec54");
extern const char msg_initValue[] __asm__("s_082beca4");
extern const char msg_addParam[] __asm__("s_082becf4");
extern const char msg_addValue[] __asm__("s_082bed54");
extern const char msg_insertEvent[] __asm__("s_082bedb4");

int sVCardDyn_DADeviceData_EvntCB(struct VCard *m, struct VCard_gcf *pEvntGCFStruct) __asm__("FUN_080a1990");

int sVCardDyn_DADeviceData_EvntCB(struct VCard *m, struct VCard_gcf *pEvntGCFStruct)
{
    int ret = 0;
    char *type = 0;
    char *key = 0;
    int *complete = 0;
    void *param = 0;
    void *value = 0;
    struct VCard_devDataEvt *evt;

    if (m == 0)
        ret = 1;
    else if (pEvntGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badGcf);
    } else if (GCFStruct_GetString(pEvntGCFStruct, id_type, &type) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getType);
    else if (GCFStruct_GetInteger(pEvntGCFStruct, id_complete, &complete) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getComplete);
    else if (GCFStruct_GetString(pEvntGCFStruct, d_key + 2, &key) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getKey);
    else if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, id_param, &param) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getParam);
    else if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, id_value, &value) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getValue);
    else if ((evt = internStarRec_PAL_malloc(sizeof(*evt))) == 0)
        CDispatcher_SendError2Router(m->owner, msg_malloc);
    else {
        StarRec_PAL_memset(evt, 0, sizeof(*evt));
        if (GCFStrArray_Init(&evt->params) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initParam);
        } else if (GCFStrArray_Init(&evt->values) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_initValue);
        } else if (GCFStrArray_AddGcfFvStringList(evt->params, param) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_addParam);
        } else if (GCFStrArray_AddGcfFvStringList(evt->values, value) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_addValue);
        } else {
            evt->vc = m;
            StarRec_PAL_strncpy(evt->key, key, 31);
            StarRec_PAL_strncpy(evt->type, type, 31);
            evt->complete = *complete;
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, evt, VCardDyn_GcfMsgMgr_Event_DADeviceDataCB) != 0)
                CDispatcher_SendError2Router(m->owner, msg_insertEvent);
        }
        if (ret == 1) {
            if (evt != 0) {
                if (evt->values != 0)
                    GCFStrArray_DeInit(&evt->values);
                if (evt->params != 0)
                    GCFStrArray_DeInit(&evt->params);
                internStarRec_PAL_free(evt);
            }
            ret = 0;
        }
    }
    return ret;
}
