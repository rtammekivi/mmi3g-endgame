/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[0x38c - 0x04];
    int dbHandle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results) __asm__("FUN_0805b2c4");

extern const char msg_initFailed[] __asm__("s_0824cd20");
extern const char msg_execFailed[] __asm__("s_0824cd70");

int sPhonebook_EntryInsertTransaction(struct Phonebook *m, int cmd) __asm__("FUN_080537a4");

int sPhonebook_EntryInsertTransaction(struct Phonebook *m, int cmd)
{
    int ret = 1;
    void *params = 0;
    void *results = 0;

    if (m == 0)
        ret = 5;
    else if (GCFStrArray_Init(&params) != 0 || GCFStrArray_Init(&results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_initFailed);
    } else if (PB_DataBasePluginExec_Call(m, m->dbHandle, -1, cmd, params, results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_execFailed);
    }
    if (params != 0)
        GCFStrArray_DeInit(&params);
    if (results != 0)
        GCFStrArray_DeInit(&results);
    return ret;
}
