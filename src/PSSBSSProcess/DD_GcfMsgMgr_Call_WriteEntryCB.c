/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad4[36];
    void *oacore;
};

struct DD_writeEntryCall {
    struct DD *m;
    void *req;
    int objectId;
};

typedef struct {
    char *str;
} dynstring_t;

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int dynstring_init(dynstring_t **ds) __asm__("FUN_080fc438");
int dynstring_free(dynstring_t **ds) __asm__("FUN_080fc518");
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc56c");
int dynstring_append(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc65c");
int sDeviceData_CheckObject(struct DD *m, int id, int simuCS, unsigned int *pStorageType) __asm__("FUN_0807d314");
int ObjectAccessCore_OICmplx_GetEqual(void *db, int objectId, int cmplxTypeId, void ***items, int *count)
    __asm__("FUN_08078884");
int DD_PhoneEditPhonebookEntry_Call(struct DD *m, int index, const char *name, const char *number, int numberType,
                                    int category, int phonebook) __asm__("FUN_08088474");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int DeviceData_Common_SysCallResp(struct DD *m, void *req, const char *ident, const char *value) __asm__("FUN_0808a3b8");

extern const char str_systemError[] __asm__("s_082887bc");
extern const char id_result[] __asm__("s_08288824");
extern const char str_aborted[] __asm__("s_08288880");
extern const char msg_badStorage[] __asm__("s_0828a8b8");
extern const char msg_noNumbers[] __asm__("s_0828a8f8");
extern const char msg_getEqual[] __asm__("s_0828a938");
extern const char msg_names[] __asm__("s_0828a98c");
extern const char msg_getIndex[] __asm__("s_0828a9d8");
extern const char msg_noIndex[] __asm__("s_0828aa24");
extern const char msg_mapStorage[] __asm__("s_0828aa84");
extern const char msg_dsInit[] __asm__("s_0828aad4");
extern const char msg_get[] __asm__("s_0828ab18");
extern const char msg_sprintf[] __asm__("s_0828ab5c");
extern const char fmt_append[] __asm__("s_0828aba0");
extern const char msg_append[] __asm__("s_0828aba8");
extern const char msg_getIndex2[] __asm__("s_0828abec");
extern const char msg_edit[] __asm__("s_0828ac38");
extern const char msg_state[] __asm__("s_0828ac8c");
extern const char msg_resultString[] __asm__("s_0828acb8");
extern const char msg_respFailed[] __asm__("s_0828ad0c");
extern const char msg_aborted[] __asm__("s_0828ad64");
extern const char msg_discarded[] __asm__("s_0828adb4");

void DD_GcfMsgMgr_Call_WriteEntryCB(void *arg, int status) __asm__("FUN_0807d6ac");

static int sDeviceData_WriteEntry(struct DD *m, int objectId)
{
    int ret;
    unsigned int storageType;
    int count;
    void **items;
    int nameCount;
    void **names;
    int index;
    dynstring_t *ds;
    char *first;
    char *last;
    char *number;
    int numberType;
    int state;
    int phonebook;
    int i;

    storageType = 0;
    phonebook = 0;
    items = 0;
    ret = 1;
    names = 0;
    state = 1;
    last = 0;
    first = 0;
    ds = 0;
    count = 0;
    nameCount = 0;
    i = 0;
    index = 0;
    number = 0;
    numberType = 0;
    while (state != 0) {
        switch (state) {
        case 1:
            ret = sDeviceData_CheckObject(m, objectId, 0, &storageType);
            if (ret == 1)
                state = 4;
            else
                state = 0;
            break;
        case 4:
            switch (storageType) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
                state = 2;
                break;
            default:
                state = 0;
                ret = 4;
                CDispatcher_SendError2Router(m->owner, msg_badStorage);
                break;
            }
            break;
        case 2:
            if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 2, &items, &count) != 1) {
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_getEqual);
            } else if (count != 0)
                state = 3;
            else {
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_noNumbers);
            }
            break;
        case 3:
            if (ObjectAccessCore_OICmplx_GetEqual(m->oacore, objectId, 1, &names, &nameCount) != 1) {
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_getEqual);
            } else if (nameCount == 1)
                state = 5;
            else {
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_names);
            }
            break;
        case 5:
            state = 6;
            for (i = 0; i < count && ret == 1; i++) {
                if (GCFStrArray_GetAsInteger(items != 0 ? items[i] : 0, 6, &index) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getIndex);
                } else if (index == 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_noIndex);
                }
            }
            break;
        case 6:
            state = 8;
            switch (storageType) {
            case 0:
                phonebook = 0;
                break;
            case 1:
                phonebook = 1;
                break;
            case 2:
                phonebook = 2;
                break;
            case 4:
                phonebook = 5;
                break;
            case 3:
                phonebook = 4;
                break;
            case 9:
                phonebook = 7;
                break;
            case 10:
                phonebook = 8;
                break;
            case 11:
                phonebook = 9;
                break;
            case 12:
                phonebook = 10;
                break;
            case 13:
                phonebook = 11;
                break;
            case 14:
                phonebook = 3;
                break;
            default:
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_mapStorage);
                break;
            }
            break;
        case 8:
            state = 9;
            if (dynstring_init(&ds) != 0) {
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_dsInit);
            } else if (GCFStrArray_Get(names != 0 ? names[0] : 0, 2, &first) != 0
                       || GCFStrArray_Get(names != 0 ? names[0] : 0, 3, &last) != 0) {
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_get);
            } else if (dynstring_sprintf(ds, last) != 0) {
                state = 0;
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_sprintf);
            } else if (StarRec_PAL_strlen(first) != 0) {
                if (dynstring_append(ds, fmt_append, first) != 0) {
                    state = 0;
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_append);
                }
            }
            break;
        case 9:
            state = 0;
            for (i = 0; i < count && ret == 1; i++) {
                if (GCFStrArray_GetAsInteger(items != 0 ? items[i] : 0, 6, &index) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getIndex2);
                } else if (GCFStrArray_Get(items != 0 ? items[i] : 0, 2, &number) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_get);
                } else if (GCFStrArray_GetAsInteger(items != 0 ? items[i] : 0, 5, &numberType) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_getIndex2);
                } else if (DD_PhoneEditPhonebookEntry_Call(m, index, ds != 0 ? ds->str : 0, number, numberType, 24,
                                                           phonebook) != 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_edit);
                }
            }
            break;
        default:
            state = 0;
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_state);
            break;
        }
    }
    if (items != 0) {
        for (i = 0; i < count; i++)
            if (items[i] != 0)
                GCFStrArray_DeInit(&items[i]);
        StarRec_PAL_MemFree(items);
    }
    if (names != 0) {
        for (i = 0; i < nameCount; i++)
            if (names[i] != 0)
                GCFStrArray_DeInit(&names[i]);
        StarRec_PAL_MemFree(names);
    }
    if (ds != 0)
        dynstring_free(&ds);
    return ret;
}

void DD_GcfMsgMgr_Call_WriteEntryCB(void *arg, int status)
{
    struct DD_writeEntryCall *ctx = arg;
    const char *result = 0;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (DdResult_toStr(sDeviceData_WriteEntry(ctx->m, ctx->objectId), &result) == 1) {
                result = str_systemError;
                CDispatcher_SendError2Router(ctx->m->owner, msg_resultString);
            }
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, result) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->req, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    StarRec_PAL_MemFree(ctx);
}
