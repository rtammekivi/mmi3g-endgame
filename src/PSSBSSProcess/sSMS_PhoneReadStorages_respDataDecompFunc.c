/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS_gcf {
    char pad00[24];
    void *fields;
};

struct GcfNode {
    struct GcfNode *next;
    char pad04[16];
    const char *value;
};

struct GcfList {
    char pad00[20];
    struct GcfNode *first;
};

struct SMS_readStoragesResp {
    void *owner;
    int **ppReadStorageList;
    unsigned int *pNumReadStorages;
    int **ppWriteStorageList;
    unsigned int *pNumWriteStorages;
    int **ppReceiveStorageList;
    unsigned int *pNumReceiveStorages;
    int result;
};

struct SMS_storageList {
    const char *name;
    int **list;
    unsigned int *count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");
int PhoneSmsStorage_fromStr(const char *s, int *out) __asm__("FUN_08097a9c");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfList **fv) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfList *node, int *count) __asm__("FUN_080492d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern const char key_rd[] __asm__("s_082aa910");
extern const char key_wr[] __asm__("s_082aa920");
extern const char key_rx[] __asm__("s_082aa930");
extern const char msg_badGcf[] __asm__("s_082aa940");
extern const char key_result[] __asm__("s_082aa994");
extern const char msg_result[] __asm__("s_082aa99c");
extern const char msg_resultId[] __asm__("s_082aa9fc");
extern const char msg_nextFv[] __asm__("s_082aaa54");
extern const char msg_count[] __asm__("s_082aaab0");
extern const char msg_calloc[] __asm__("s_082aab0c");
extern const char msg_storageId[] __asm__("s_082aab64");

int sSMS_PhoneReadStorages_respDataDecompFunc(struct SMS_gcf *gcf,
                                              struct SMS_readStoragesResp *resp) __asm__("FUN_080951b8");

int sSMS_PhoneReadStorages_respDataDecompFunc(struct SMS_gcf *gcf, struct SMS_readStoragesResp *resp)
{
    int ret = 0;
    const char *ident = 0;
    struct SMS_storageList lists[3] = {
        { key_rd, resp->ppReadStorageList, resp->pNumReadStorages },
        { key_wr, resp->ppWriteStorageList, resp->pNumWriteStorages },
        { key_rx, resp->ppReceiveStorageList, resp->pNumReceiveStorages },
    };
    char buf[256];
    struct GcfList *fv;
    int count;
    unsigned int k;
    int i;
    struct GcfNode *e;

    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_badGcf);
    } else if (GCFStruct_GetIdentifier(gcf, key_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_result);
    } else if (PhoneResult_fromStr(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultId);
    } else if (resp->result == 1) {
        for (k = 0; k < 3; k++) {
            fv = 0;
            count = 0;
            if (GCFStruct_GetNextFV4Name(gcf->fields, lists[k].name, &fv) != 0) {
                ret = 1;
                StarRec_PAL_sprintf(buf, msg_nextFv, lists[k].name);
                CDispatcher_SendError2Router(resp->owner, buf);
            } else if (GCFStruct_CountListElements(fv, &count) != 0) {
                ret = 1;
                StarRec_PAL_sprintf(buf, msg_count, lists[k].name);
                CDispatcher_SendError2Router(resp->owner, buf);
            } else if (count > 0) {
                *lists[k].list = internStarRec_PAL_calloc(count, 4);
                if (*lists[k].list == 0) {
                    ret = 1;
                    *lists[k].count = 0;
                    CDispatcher_SendError2Router(resp->owner, msg_calloc);
                } else {
                    i = 0;
                    e = fv->first;
                    while (e != 0) {
                        if (PhoneSmsStorage_fromStr(e->value, &(*lists[k].list)[i]) != 0) {
                            ret = 1;
                            internStarRec_PAL_free(*lists[k].list);
                            *lists[k].list = 0;
                            *lists[k].count = 0;
                            e = 0;
                            CDispatcher_SendError2Router(resp->owner, msg_storageId);
                        } else {
                            e = e->next;
                            i++;
                        }
                    }
                    *lists[k].count = count;
                }
            } else {
                *lists[k].list = 0;
                *lists[k].count = 0;
            }
        }
    }
    if (ret != 0)
        resp->result = 5;
    return ret;
}
