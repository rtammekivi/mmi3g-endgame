/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad04[0x16c - 0x04];
    void *oacore;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int sSMS_GetDeviceID(struct SMS *sms, unsigned int storage, int create, int *id) __asm__("FUN_08091120");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int ObjectAccessCore_OICmplx_GetObjects(void *core, int device, int type, const char *filter, int **objs,
                                        int **items, int *count) __asm__("FUN_0807821c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int ObjectAccessCore_OICmplx_Get(void *db, int object, int type, void *a) __asm__("FUN_080778b8");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int ObjectAccessCore_OICmplx_SetField(void *db, int object, int field, const char *name, const char *value)
    __asm__("FUN_08077aa0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");

extern const char empty_str[] __asm__("d_082a6560");
extern const char fmt_idx[] __asm__("s_082a929c");
extern const char fmt_d[] __asm__("s_082a9198");
extern const char s_STATUS_ENUM[] __asm__("s_082a936c");
extern const char msg_getDevice[] __asm__("s_082a926c");
extern const char msg_function[] __asm__("s_082a92a4");
extern const char msg_getObjects[] __asm__("s_082a92e8");
extern const char msg_noObject[] __asm__("s_082a9344");

int sSMS_SwitchTEStatus(struct SMS *m, int index, int *result) __asm__("FUN_08093e7c");

int sSMS_SwitchTEStatus(struct SMS *m, int index, int *result)
{
    int ret = 1;
    char idx[20];
    char val[20];
    int deviceId;
    int *objs = 0;
    int *items = 0;
    int count = 0;
    void *arr;
    int value;
    int i;

    deviceId = 0;
    idx[0] = empty_str[0];
    memset(idx + 1, 0, 19);
    val[0] = empty_str[0];
    memset(val + 1, 0, 19);
    arr = 0;
    value = 0;
    i = 0;
    *result = 0;
    if (sSMS_GetDeviceID(m, 3, 1, &deviceId) != 1) {
        CDispatcher_SendError2Router(m->owner, msg_getDevice);
        ret = 5;
    } else if (StarRec_PAL_sprintf(idx, fmt_idx, index) == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_function);
    } else if (ObjectAccessCore_OICmplx_GetObjects(m->oacore, deviceId, 6, idx, &objs, &items, &count) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_getObjects);
    } else if (count == 0) {
        ret = 4;
        CDispatcher_SendError2Router(m->owner, msg_noObject);
    } else {
        for (; i < count; i++) {
            if (GCFStrArray_Init(&arr) != 0)
                ret = 5;
            else if (ObjectAccessCore_OICmplx_Get(m->oacore, items[i], 6, arr) != 1
                     || GCFStrArray_GetAsInteger(arr, 3, &value) != 0)
                ret = 5;
            else if (value == 0) {
                if (StarRec_PAL_sprintf(val, fmt_d, 1) == 0) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_function);
                } else if (ObjectAccessCore_OICmplx_SetField(m->oacore, index, 6, s_STATUS_ENUM, val) == 1)
                    *result = 1;
            }
        }
    }
    if (objs != 0)
        internStarRec_PAL_free(objs);
    if (items != 0)
        internStarRec_PAL_free(items);
    if (arr != 0)
        GCFStrArray_DeInit(&arr);
    return ret;
}
