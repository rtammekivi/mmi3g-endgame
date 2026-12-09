/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad004[0xd4 - 0x004];
    int pbAvail[13][8];
    char pad274[0x2f8 - 0x274];
    char phoneModel[0x384 - 0x2f8];
    long *storageList;
    unsigned int numStorages;
    char pad38c[0x398 - 0x38c];
    char support[7][13];
    char pad3f3[0x7f8 - 0x3f3];
    unsigned int maxRetries;
    unsigned int retryCount;
};

struct PB_getStorageTypesCtx {
    struct Phonebook *m;
    void *req;
};

extern const char pb_empty[] __asm__("d_0825006e+2");
extern const char msg_notOpenMode[] __asm__("s_0824fff4");
extern const char msg_phoneNotOpened[] __asm__("s_08250034");
extern const char msg_retry[] __asm__("s_08250170");
extern const char msg_listInitFailed[] __asm__("s_082501b0");
extern const char s_irmc[] __asm__("s_08250208");
extern const char s_fbus[] __asm__("s_0824f500");
extern const char s_fbusl2c[] __asm__("s_0824f514");
extern const char s_pbap[] __asm__("s_0825021c");
extern const char s_syncml[] __asm__("s_08250230");
extern const char msg_invalidService[] __asm__("s_08250244");
extern const char msg_numFailed[] __asm__("s_0825029c");
extern const char msg_callocFailed[] __asm__("s_082502ec");
extern const char msg_getFailed[] __asm__("s_08250328");
extern const char msg_typeFailed[] __asm__("s_08250370");
extern const char msg_respFailed[] __asm__("s_082503bc");
extern const char msg_aborted[] __asm__("s_08250424");
extern const char msg_discarded[] __asm__("s_0825047c");

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, const char **s) __asm__("FUN_08047334");
int PbType_fromStr(const char *s, int *out) __asm__("FUN_0805c554");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int Phonebook_FromPhoneResult(int r) __asm__("FUN_0805c5e0");
int PB_PhoneGetPhonebooks_Call(struct Phonebook *m, void *ppPhonePhonebooks, void *pNumOfPhonePhonebooks,
                               int *pPhoneResult) __asm__("FUN_08058be0");
int PB_DAGetPhonebookInfo_Call(struct Phonebook *m, void *pPhoneModelData, const char *pService, void *pPhonebookList,
                               int *pDataAccessResult) __asm__("FUN_0805b62c");
int Phonebook_GetStorageTypes_SysCallResp(struct Phonebook *m, void *pCallGCFStruct, int result, int *pStorageTypes)
    __asm__("FUN_0805d8a4");

static int sPhonebook_PhoneGetPhonebooks(struct Phonebook *const pb, int **ppPhonebooks, unsigned int *pNum)
{
    int status = 1;
    int result = 5;
    unsigned int retries = 0;
    unsigned int waits = 0;
    unsigned int state = 0;
    char msg[256];

    if (pb == 0)
        status = 5;
    else {
        do {
            if (Phonebook_GetControlMode(pb) != 2) {
                state = 3;
                status = 6;
                CDispatcher_SendError2Router(pb->owner, msg_phoneNotOpened);
            } else {
                switch (state) {
                case 0:
                    if (PB_PhoneGetPhonebooks_Call(pb, ppPhonebooks, pNum, &result) != 0)
                        state = 1;
                    else {
                        status = Phonebook_FromPhoneResult(result);
                        switch (status) {
                        case 1:
                        case 2:
                        case 4:
                        case 6:
                            state = 3;
                            break;
                        case 0:
                        case 3:
                        case 5:
                            state = 1;
                            break;
                        }
                    }
                    break;
                case 1:
                    state = 3;
                    if (retries++ < pb->maxRetries) {
                        msg[0] = pb_empty[0];
                        memset(msg + 1, 0, sizeof(msg) - 1);
                        state = 2;
                        StarRec_PAL_sprintf(msg, msg_retry, pb->retryCount * 200);
                        waits = 0;
                        CDispatcher_SendInfo2Router(pb->owner, msg);
                    }
                    break;
                case 2:
                    if (waits++ < pb->retryCount)
                        StarRec_PAL_msleep(200);
                    else
                        state = 0;
                    break;
                default:
                    state = 3;
                    status = 5;
                    break;
                }
            }
        } while (state != 3);
    }
    return status;
}

static int sPhonebook_DAGetPhoneBooks(struct Phonebook *const pb, int service, int **ppPhonebooks, unsigned int *pNum)
{
    int ret = 0;
    const char *name = 0;
    void *list = 0;
    int daResult = 1;
    int type = 0;
    const char *str = 0;
    unsigned int num = 0;
    unsigned int j;

    if (pb == 0)
        ret = 1;
    else if (GCFStrArray_Init(&list) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pb->owner, msg_listInitFailed);
    } else {
        switch (service) {
        case 3:
            name = s_irmc;
            break;
        case 4:
            name = s_fbus;
            break;
        case 5:
            name = s_fbusl2c;
            break;
        case 6:
            name = s_pbap;
            break;
        case 7:
            name = s_syncml;
            break;
        default:
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_invalidService);
            break;
        }
        if (ret == 0) {
            if (PB_DAGetPhonebookInfo_Call(pb, pb->phoneModel, name, list, &daResult) == 1) {
                ret = 1;
                CDispatcher_SendError2Router(pb->owner, msg_invalidService);
            } else if (daResult == 1) {
                if (GCFStrArray_GetNumOfItems(list, &num) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pb->owner, msg_numFailed);
                } else if (num != 0) {
                    *ppPhonebooks = internStarRec_PAL_calloc(num, 4);
                    if (*ppPhonebooks == 0) {
                        num = 0;
                        ret = 1;
                        CDispatcher_SendError2Router(pb->owner, msg_callocFailed);
                    } else {
                        *pNum = num;
                        for (j = 0; j < num; j++) {
                            if (GCFStrArray_Get(list, j, &str) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(pb->owner, msg_getFailed);
                            } else if (PbType_fromStr(str, &type) == 1) {
                                ret = 1;
                                CDispatcher_SendError2Router(pb->owner, msg_typeFailed);
                            } else
                                (*ppPhonebooks)[j] = type;
                        }
                    }
                }
            }
        }
        if (list != 0)
            GCFStrArray_DeInit(&list);
    }
    return ret;
}

static int sPhonebook_GetStorageTypes(struct Phonebook *const pb, int *const pStorageTypes)
{
    int ret = 1;
    int found;
    unsigned int i;
    int queried = 0;
    int *pPhonebooks = 0;
    unsigned int numPhonebooks = 0;
    unsigned int j;
    unsigned int k;
    int st;
    int type;

    if (pb == 0) {
        register int v __asm__ ("r2") = 5;
        __asm__ ("" : "+r" (v));
        ret = v;
    } else {
        StarRec_PAL_memset(pb->pbAvail, 0, sizeof(pb->pbAvail));
        for (k = 0; k < 7; k++)
            if (pb->support[k][6] == 1)
                pStorageTypes[k] = 1;
        {
            register unsigned int z __asm__ ("r7") = 0;
            __asm__ ("" : "+r" (z));
            i = z;
        }
        for (; i < pb->numStorages; i++) {
            {
                register int z __asm__ ("r1");
                __asm__ volatile ("" : "=z" (z));
            }
            if (Phonebook_GetControlMode(pb) != 2) {
                {
                    register int v __asm__ ("r2") = 3;
                    __asm__ ("" : "+r" (v));
                    ret = v;
                }
                i = pb->numStorages;
                CDispatcher_SendError2Router(pb->owner, msg_notOpenMode);
            } else {
                {
                    register int z __asm__ ("r1");
                    __asm__ volatile ("" : "=z" (z));
                }
                __asm__ volatile ("" : "=r" (found));
                long *list = pb->storageList;
                found = 0;
                switch (list[i]) {
                case 1:
                case 2:
                    if (queried == 0) {
                        queried = 1;
                        if (sPhonebook_PhoneGetPhonebooks(pb, &pPhonebooks, &numPhonebooks) == 1)
                            found = 1;
                    }
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    if (sPhonebook_DAGetPhoneBooks(pb, pb->storageList[i], &pPhonebooks, &numPhonebooks) == 0)
                        found = 1;
                    break;
                }
                if (found == 1 && pPhonebooks != 0) {
                    for (j = 0; j < numPhonebooks; j++) {
                        st = pb->storageList[i];
                        type = pPhonebooks[j];
                        if (st == 1 || st == 2) {
                            pb->pbAvail[type][1] = 1;
                            pb->pbAvail[type][2] = 1;
                        } else
                            pb->pbAvail[type][st] = 1;
                        for (k = 0; k < 7; k++)
                            if (pb->support[k][type] == 1)
                                pStorageTypes[k] = 1;
                    }
                }
                if (pPhonebooks != 0) {
                    internStarRec_PAL_free(pPhonebooks);
                    pPhonebooks = 0;
                }
                numPhonebooks = 0;
            }
        }
    }
    if (pPhonebooks != 0)
        internStarRec_PAL_free(pPhonebooks);
    return ret;
}

void PB_GcfMsgMgr_Call_GetStorageTypesCB(struct PB_getStorageTypesCtx *ctx, int status) __asm__("FUN_08055c68");

void PB_GcfMsgMgr_Call_GetStorageTypesCB(struct PB_getStorageTypesCtx *ctx, int status)
{
    int storageTypes[7];
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            StarRec_PAL_memset(storageTypes, 0, sizeof(storageTypes));
            ret = sPhonebook_GetStorageTypes(ctx->m, storageTypes);
            if (Phonebook_GetStorageTypes_SysCallResp(ctx->m, ctx->req, ret, storageTypes) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (Phonebook_GetStorageTypes_SysCallResp(ctx->m, ctx->req, 6, 0) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
