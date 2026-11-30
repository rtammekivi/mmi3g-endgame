/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhonebookLimits {
    char pad00[0x2c];
    int maxPhonebooks;
    int maxEntries;
};

struct Phonebook {
    void *owner;
    char pad04[0x7c - 0x04];
    struct PhonebookLimits lim;
    char padb0[0x38c - 0xb0];
    int dbHandle;
};

struct PbEntryInfo {
    int f00;
    int f04;
    int category;
    int numberType;
};

struct PbEntry {
    int devId;
    char name[256];
    char number[56];
    struct PbEntryInfo info;
    char sound[256];
    int class_;
};

struct PbData {
    char pad00[0x0c];
    int id;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int sPhonebook_CheckIncomingFilter(struct Phonebook *pb, struct PbEntry *e) __asm__("FUN_08053128");
int sPhonebook_GetPhonebookSize(struct Phonebook *m, int id, int *size) __asm__("FUN_08053174");
int PbCat_toStr(int v, const char **out) __asm__("FUN_0805c4c8");
int PB_DataBasePluginExec_Call(struct Phonebook *m, int handle, int id, int cmd, void *params, void *results) __asm__("FUN_0805b2c4");

extern const char msg_noEntry[] __asm__("s_0824e874");
extern const char msg_noData[] __asm__("s_0824e8a8");
extern const char msg_filtered[] __asm__("s_0824e8e4");
extern const char msg_size[] __asm__("s_0824e930");
extern const char msg_limit[] __asm__("s_0824e97c");
extern const char msg_init[] __asm__("s_0824e9bc");
extern const char msg_devId[] __asm__("s_0824e9fc");
extern const char msg_name[] __asm__("s_0824ea48");
extern const char msg_number[] __asm__("s_0824ea8c");
extern const char msg_nrType[] __asm__("s_0824ead0");
extern const char msg_catStr[] __asm__("s_0824eb20");
extern const char msg_cat[] __asm__("s_0824eb54");
extern const char msg_class[] __asm__("s_0824eb94");
extern const char msg_sound[] __asm__("s_0824ebe0");
extern const char msg_exec[] __asm__("s_0824ec24");

int sPhonebook_Insert(struct Phonebook *pb, struct PbEntry *entry, struct PbData *pbData) __asm__("FUN_08054a4c");

int sPhonebook_Insert(struct Phonebook *pb, struct PbEntry *entry, struct PbData *const pbData)
{
    int ret = 1;
    int size;
    void *params;
    void *results;
    const char *cat;

    params = 0;
    results = 0;
    cat = 0;
    size = 0;

    if (pb == 0)
        ret = 5;
    else if (entry == 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_noEntry);
    } else if (pbData == 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_noData);
    } else if (sPhonebook_CheckIncomingFilter(pb, entry) != 1)
        CDispatcher_SendInfo2Router(pb->owner, msg_filtered);
    else if (sPhonebook_GetPhonebookSize(pb, pbData->id, &size) != 1) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_size);
    } else if (pb->lim.maxPhonebooks * pb->lim.maxEntries <= size) {
        ret = 7;
        CDispatcher_SendInfo2Router(pb->owner, msg_limit);
    } else if (GCFStrArray_Init(&params) != 0 || GCFStrArray_Init(&results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_init);
    } else if (GCFStrArray_AddByInteger(params, entry->devId) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_devId);
    } else if (GCFStrArray_Add(params, entry->name) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_name);
    } else if (GCFStrArray_Add(params, entry->number) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_number);
    } else if (GCFStrArray_AddByInteger(params, entry->info.numberType) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_nrType);
    } else if (PbCat_toStr(entry->info.category, &cat) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_catStr);
    } else if (GCFStrArray_Add(params, cat) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_cat);
    } else if (GCFStrArray_AddByInteger(params, entry->class_) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_class);
    } else if (GCFStrArray_Add(params, entry->sound) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_sound);
    } else if (PB_DataBasePluginExec_Call(pb, pb->dbHandle, pbData->id, 1, params, results) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(pb->owner, msg_exec);
    }
    if (params != 0)
        GCFStrArray_DeInit(&params);
    if (results != 0)
        GCFStrArray_DeInit(&results);
    return ret;
}
