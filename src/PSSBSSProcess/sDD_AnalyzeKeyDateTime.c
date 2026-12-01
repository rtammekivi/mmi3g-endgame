/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessObject {
    int id;
    int device;
    int type;
    int hashcode;
    char timestamp[20];
};

struct DeviceData {
    void *owner;
    char pad04[0x28 - 0x04];
    void *core;
};

struct DD_recData {
    char pad00[0x48];
    void *values;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int ObjectAccessCore_Object_GetV2(void *core, struct ObjectAccessObject *o) __asm__("FUN_08075d94");
int ObjectAccessCore_Object_SetHashcode(void *core, int object, int hashcode, const char *timestamp)
    __asm__("FUN_08075c50");

extern const char msg_badRecData[] __asm__("s_082a43f8");
extern const char msg_badObjectID[] __asm__("s_082a4430");
extern const char msg_numFailed[] __asm__("s_082a446c");
extern const char msg_badNum[] __asm__("s_082a44b8");
extern const char msg_getFailed[] __asm__("s_082a44f4");
extern const char msg_objGetFailed[] __asm__("s_082a4544");
extern const char msg_objSetFailed[] __asm__("s_082a45a0");
extern const char str_dash[] __asm__("d_082a4594");
extern const char str_colon[] __asm__("d_082a4594+4");
extern const char str_space[] __asm__("d_082a4594+8");

int sDD_AnalyzeKeyDateTime(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID)
    __asm__("FUN_0808f144");

int sDD_AnalyzeKeyDateTime(struct DeviceData *m, struct DD_recData *pRecData, int *pObjectID)
{
    int ret = 1;
    void *arr = 0;
    char *value = 0;
    unsigned int num = 0;
    struct ObjectAccessObject obj;

    if (m == 0)
        ret = 5;
    else if (pRecData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badRecData);
    } else if (pObjectID == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badObjectID);
    } else {
        StarRec_PAL_memset(&obj, 0, sizeof(obj));
        obj.id = *pObjectID;
        if (GCFStrArray_GetNumOfItems(pRecData->values, &num) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_numFailed);
        } else if (num != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_badNum);
        } else if (GCFStrArray_Get(pRecData->values, 0, &value) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_getFailed);
        } else if (ObjectAccessCore_Object_GetV2(m->core, &obj) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_objGetFailed);
        } else {
            StarRec_PAL_memset(obj.timestamp, 0, sizeof(obj.timestamp));
            StarRec_PAL_strncpy(obj.timestamp, value, 4);
            StarRec_PAL_strcat(obj.timestamp, str_dash);
            StarRec_PAL_strncpy(obj.timestamp + 5, value + 4, 2);
            StarRec_PAL_strcat(obj.timestamp, str_dash);
            StarRec_PAL_strncpy(obj.timestamp + 8, value + 6, 2);
            StarRec_PAL_strcat(obj.timestamp, str_space);
            StarRec_PAL_strncpy(obj.timestamp + 11, value + 9, 2);
            StarRec_PAL_strcat(obj.timestamp, str_colon);
            StarRec_PAL_strncpy(obj.timestamp + 14, value + 11, 2);
            StarRec_PAL_strcat(obj.timestamp, str_colon);
            StarRec_PAL_strncpy(obj.timestamp + 17, value + 13, 2);
            if (ObjectAccessCore_Object_SetHashcode(m->core, obj.id, 0, obj.timestamp) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_objSetFailed);
            }
        }
        if (arr != 0)
            GCFStrArray_DeInit(&arr);
    }
    return ret;
}
