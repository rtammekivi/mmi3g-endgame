/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[0x38c - 0x04];
    int dbHandle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results) __asm__("FUN_0805b2c4");

extern const char msg_badSize[] __asm__("s_0824c27c");
extern const char msg_paramInitFailed[] __asm__("s_0824c2b8");
extern const char msg_resultInitFailed[] __asm__("s_0824c30c");
extern const char msg_execFailed[] __asm__("s_0824c360");
extern const char msg_getFailed[] __asm__("s_0824c3d4");

int sPhonebook_GetPhonebookSize(struct Phonebook *m, int id, int *size) __asm__("FUN_08053174");

int sPhonebook_GetPhonebookSize(struct Phonebook *m, int id, int *size)
{
    int ret = 1;
    void *params = 0;
    void *results = 0;

    if (m == 0)
        ret = 5;
    else if (size == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_badSize);
    } else if (GCFStrArray_Init(&params) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_paramInitFailed);
    } else if (GCFStrArray_Init(&results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_resultInitFailed);
    } else if (PB_DataBasePluginExec_Call(m, m->dbHandle, id, 4, params, results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_execFailed);
    } else if (GCFStrArray_GetAsInteger(results, 0, size) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_getFailed);
    }
    if (params != 0)
        GCFStrArray_DeInit(&params);
    if (results != 0)
        GCFStrArray_DeInit(&results);
    return ret;
}
