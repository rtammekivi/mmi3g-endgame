/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbData {
    char pad00[0x10];
    int valid;
    long firstIndex;
    long lastIndex;
    long used;
    long total;
};

struct PB {
    void *owner;
    char pad004[0xa4 - 0x004];
    long chunkSize;
    char pad0a8[0xd0 - 0x0a8];
    unsigned int flags;
    char pad0d4[0x2f8 - 0x0d4];
    char phoneModelData[0x3f4 - 0x2f8];
    struct PbData simPbData[13];
    struct PbData phonePbData[13];
    char pad79c[0x800 - 0x79c];
    unsigned int propRetries;
    unsigned int propWaits;
    unsigned int entryRetries;
    unsigned int entryWaits;
};

struct PbEntry {
    char data[0x250];
};

extern const char pb_empty[] __asm__("d_0825006e+2");
extern const char msg_notOpened[] __asm__("s_082505a4");
extern const char str_model[] __asm__("s_082505d4");
extern const char msg_readNotOpened[] __asm__("s_082505f0");
extern const char msg_retry[] __asm__("s_08250630");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int Phonebook_GetControlMode(struct PB *m) __asm__("FUN_08053858");
int sPhonebook_Insert(struct PB *pb, void *entry, struct PbData *pbData) __asm__("FUN_08054a4c");
int sPhonebook_GetATPhonebookProperties(struct PB *pb, int type, struct PbData *pPB, unsigned int maxRetries)
    __asm__("FUN_08056250");
int PB_PhoneReadPhonebookEntry_Call(struct PB *m, int type, int first, int last, void **ppPBEntries,
                                    unsigned long *pNumOfEntries, int *pPhoneResult) __asm__("FUN_08058ec4");
int Phonebook_FromPhoneResult(int r) __asm__("FUN_0805c5e0");

int sPhonebook_DownloadViaAT(struct PB *pb, int type, int phone) __asm__("FUN_08056404");

static int sPhonebook_ReadATPhonebookEntries(struct PB *const pb, const int type, long first, long last, void **ppEntries,
                                             unsigned long *pNum)
{
    char msg[256];
    int result;
    int status;
    unsigned int rstate;
    unsigned int retries;
    unsigned int waits;

    status = 1;
    result = 5;
    retries = 0;
    waits = 0;
    rstate = 0;
    if (pb == 0)
        status = 5;
    else {
        do {
            if (Phonebook_GetControlMode(pb) != 2) {
                rstate = 3;
                status = 6;
                CDispatcher_SendError2Router(pb->owner, msg_readNotOpened);
            } else {
                switch (rstate) {
                case 0:
                    if (PB_PhoneReadPhonebookEntry_Call(pb, type, first, last, ppEntries,
                                                        pNum, &result) != 0)
                        rstate = 1;
                    else {
                        status = Phonebook_FromPhoneResult(result);
                        switch (status) {
                        case 1:
                        case 2:
                        case 4:
                        case 6:
                            rstate = 3;
                            break;
                        case 0:
                        case 3:
                        case 5:
                            rstate = 1;
                            break;
                        }
                    }
                    break;
                case 1:
                    rstate = 3;
                    if (retries++ < pb->entryRetries) {
                        msg[0] = pb_empty[0];
                        memset(msg + 1, 0, sizeof(msg) - 1);
                        rstate = 2;
                        StarRec_PAL_sprintf(msg, msg_retry, pb->entryWaits * 200);
                        waits = 0;
                        CDispatcher_SendInfo2Router(pb->owner, msg);
                    }
                    break;
                case 2:
                    if (waits++ < pb->entryWaits)
                        StarRec_PAL_msleep(200);
                    else
                        rstate = 0;
                    break;
                default:
                    rstate = 3;
                    status = 5;
                    break;
                }
            }
        } while (rstate != 3);
    }
    return status;
}

int sPhonebook_DownloadViaAT(struct PB *const pb, const int type, int phone)
{
    struct PbEntry *entries;
    unsigned long count;
    struct PbData *pbData;
    int ret;
    int state;
    long next;
    unsigned long idx;
    long read;
    long chunk;
    int r;
    int status;
    long last;

    pbData = 0;
    state = 1;
    ret = 5;
    entries = 0;
    next = 0;
    idx = 0;
    count = 0;
    read = 0;
    chunk = 0;
    if (pb == 0)
        ret = 4;
    else {
        do {
            if (Phonebook_GetControlMode(pb) != 2) {
                ret = 6;
                state = 0;
                CDispatcher_SendInfo2Router(pb->owner, msg_notOpened);
            } else {
                switch (state) {
                case 1:
                    if (phone == 0)
                        pbData = &pb->simPbData[type];
                    else
                        pbData = &pb->phonePbData[type];
                    if (StarRec_PAL_strcmp(pb->phoneModelData, str_model) != 0)
                        chunk = pb->chunkSize;
                    else
                        chunk = 5;
                    state = 2;
                    break;
                case 2:
                    state = 0;
                    if (pbData != 0) {
                        ret = sPhonebook_GetATPhonebookProperties(pb, type, pbData, pb->propRetries);
                        if (ret == 1
                            && (pbData->firstIndex != 0 || pbData->lastIndex != 0 || pbData->used != 0
                                || pbData->total != 0)) {
                            if (pbData->firstIndex > pbData->lastIndex)
                                state = 0;
                            else {
                                next = pbData->firstIndex;
                                state = 3;
                            }
                        }
                    }
                    break;
                case 3:
                    if (pb->flags & 4) {
                        StarRec_PAL_msleep(200);
                        break;
                    }
                    if (pbData == 0) {
                        state = 0;
                        break;
                    }
                    if (pbData->total > 0 && pbData->used == 0) {
                        pbData->valid = 1;
                        ret = 1;
                        state = 0;
                    } else if (pbData->total > 0 && pbData->used > 0 && read >= pbData->used) {
                        pbData->valid = 1;
                        ret = 1;
                        state = 0;
                    } else if (next > pbData->lastIndex) {
                        pbData->valid = 1;
                        ret = 1;
                        state = 0;
                    } else {
                        last = next + chunk - 1;
                        if (last > pbData->lastIndex)
                            last = pbData->lastIndex;
                        status = sPhonebook_ReadATPhonebookEntries(pb, type, next, last, (void **)&entries, &count);
                        if (status != 1) {
                            state = 5;
                            ret = 5;
                        } else if (count != 0) {
                            idx = 0;
                            state = 4;
                        } else
                            next += chunk;
                    }
                    break;
                case 4:
                    if (entries == 0) {
                        state = 5;
                        break;
                    }
                    if (pbData == 0) {
                        state = 0;
                        break;
                    }
                    switch (r = sPhonebook_Insert(pb, &entries[idx], pbData)) {
                    case 1:
                        idx++;
                        read++;
                        if (pbData->used > 0) {
                            if (read >= pbData->used) {
                                StarRec_PAL_MemFree(entries);
                                entries = 0;
                                pbData->valid = 1;
                                ret = 1;
                                state = 0;
                            } else if (idx >= count) {
                                next += chunk;
                                if (next > pbData->lastIndex) {
                                    StarRec_PAL_MemFree(entries);
                                    pbData->valid = 1;
                                    entries = 0;
                                    ret = 1;
                                    state = 0;
                                } else {
                                    StarRec_PAL_MemFree(entries);
                                    entries = 0;
                                    state = 3;
                                }
                            }
                        } else if (idx >= count) {
                            state = 3;
                            next += chunk;
                            StarRec_PAL_MemFree(entries);
                            entries = 0;
                            if (next > pbData->lastIndex) {
                                pbData->valid = 1;
                                ret = 1;
                                state = 0;
                            }
                        }
                    break;
                case 7:
                        StarRec_PAL_MemFree(entries);
                        entries = 0;
                            pbData->valid = 1;
                            ret = 1;
                            state = 0;
                        break;
                    default:
                        state = 5;
                        break;
                    }
                    break;
                case 5:
                    __asm__ ("" : : "r"(state)); __asm__ ("" : : "r"(state)); __asm__ ("" : : "r"(state)); state = 0;
                    break;
                default:
                    state = 0;
                    break;
                }
            }
        } while (state != 0);
    }
    if (entries != 0)
        StarRec_PAL_MemFree(entries);
    return ret;
}
