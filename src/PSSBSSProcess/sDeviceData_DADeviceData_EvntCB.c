/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x8c - 0x04];
    unsigned int devDataEnabled : 1;
    unsigned int flagsRest : 31;
    char pad90[0xec - 0x90];
    int msgQueue;
};

struct DD_gcf {
    char pad00[24];
    void *fields;
};

struct DD_devDataMsg {
    int type;
    char key[32];
    int complete;
    char value[32];
    void *params;
    void *values;
    char pad50[0xd4 - 0x50];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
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
int MsgQueue_TrySendMsg(int q, void *msg, int flags) __asm__("FUN_08048c78");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");

extern const char id_type[] __asm__("s_0829ff94");
extern const char msg_badGcf[] __asm__("s_082a0ad8");
extern const char msg_notOpen[] __asm__("s_082a0b20");
extern const char msg_notEnabled[] __asm__("s_082a0b7c");
extern const char msg_getType[] __asm__("s_082a0bc8");
extern const char id_complete[] __asm__("s_082a0c1c");
extern const char msg_getComplete[] __asm__("s_082a0c28");
extern const char id_key[] __asm__("d_082a0c80");
extern const char msg_getKey[] __asm__("s_082a0c84");
extern const char id_param[] __asm__("s_082a0cd8");
extern const char msg_getParam[] __asm__("s_082a0ce0");
extern const char id_value[] __asm__("s_082a0d3c");
extern const char msg_getValue[] __asm__("s_082a0d44");
extern const char msg_malloc[] __asm__("s_082a0da0");
extern const char msg_initParam[] __asm__("s_082a0df0");
extern const char msg_initValue[] __asm__("s_082a0e44");
extern const char msg_addParam[] __asm__("s_082a0e98");
extern const char msg_addValue[] __asm__("s_082a0ef8");
extern const char msg_sendMsg[] __asm__("s_082a0f58");

int sDeviceData_DADeviceData_EvntCB(struct DD *m, struct DD_gcf *pEvntGCFStruct) __asm__("FUN_0808d0d8");

int sDeviceData_DADeviceData_EvntCB(struct DD *m, struct DD_gcf *pEvntGCFStruct)
{
    int ret = 0;
    char *type = 0;
    char *key = 0;
    int *complete = 0;
    void *param = 0;
    void *value = 0;
    struct DD_devDataMsg *msg;

    if (m == 0)
        ret = 1;
    else if (pEvntGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badGcf);
    } else if (DeviceData_GetControlMode(m) != 2)
        CDispatcher_SendInfo2Router(m->owner, msg_notOpen);
    else if (m->devDataEnabled == 0)
        CDispatcher_SendError2Router(m->owner, msg_notEnabled);
    else if (GCFStruct_GetString(pEvntGCFStruct, id_type, &type) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getType);
    else if (GCFStruct_GetInteger(pEvntGCFStruct, id_complete, &complete) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getComplete);
    else if (GCFStruct_GetString(pEvntGCFStruct, id_key, &key) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getKey);
    else if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, id_param, &param) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getParam);
    else if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, id_value, &value) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getValue);
    else if ((msg = internStarRec_PAL_malloc(sizeof(*msg))) == 0)
        CDispatcher_SendError2Router(m->owner, msg_malloc);
    else {
        StarRec_PAL_memset(msg, 0, sizeof(*msg));
        if (GCFStrArray_Init(&msg->params) != 0)
            CDispatcher_SendError2Router(m->owner, msg_initParam);
        else if (GCFStrArray_Init(&msg->values) != 0)
            CDispatcher_SendError2Router(m->owner, msg_initValue);
        else if (GCFStrArray_AddGcfFvStringList(msg->params, param) != 0)
            CDispatcher_SendError2Router(m->owner, msg_addParam);
        else if (GCFStrArray_AddGcfFvStringList(msg->values, value) != 0)
            CDispatcher_SendError2Router(m->owner, msg_addValue);
        else {
            msg->type = 3;
            StarRec_PAL_strncpy(msg->key, key, 31);
            StarRec_PAL_strncpy(msg->value, type, 31);
            msg->complete = *complete;
            if (MsgQueue_TrySendMsg(m->msgQueue, msg, 0) != 0)
                CDispatcher_SendError2Router(m->owner, msg_sendMsg);
            else
                msg = 0;
        }
        if (msg != 0) {
            if (msg->values != 0)
                GCFStrArray_DeInit(&msg->values);
            if (msg->params != 0)
                GCFStrArray_DeInit(&msg->params);
            internStarRec_PAL_free(msg);
        }
    }
    return ret;
}
