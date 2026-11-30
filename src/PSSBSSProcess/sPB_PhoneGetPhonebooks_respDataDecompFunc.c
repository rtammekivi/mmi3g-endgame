/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PB_gcf {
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

struct PB_phonebooksResp {
    void *owner;
    unsigned int **ppPhonePhonebooks;
    int *pNumOfPhonePhonebooks;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_0805c538");
int PbType_fromStr(const char *s, unsigned int *out) __asm__("FUN_0805c554");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfList **fv) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfList *node, int *count) __asm__("FUN_080492d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_badGcf[] __asm__("s_08252b5c");
extern const char key_result[] __asm__("s_082526d4");
extern const char msg_result[] __asm__("s_08252bb0");
extern const char msg_resultId[] __asm__("s_08252c10");
extern const char key_list[] __asm__("s_08252c68");
extern const char msg_nextFv[] __asm__("s_08252c78");
extern const char msg_count[] __asm__("s_08252ce4");
extern const char msg_calloc[] __asm__("s_08252d54");
extern const char msg_typeId[] __asm__("s_08252dac");

int sPB_PhoneGetPhonebooks_respDataDecompFunc(struct PB_gcf *gcf, struct PB_phonebooksResp *resp) __asm__("FUN_08058d60");

int sPB_PhoneGetPhonebooks_respDataDecompFunc(struct PB_gcf *gcf, struct PB_phonebooksResp *resp)
{
    int ret = 0;
    unsigned int *list = 0;
    int i = 0;
    const char *ident = 0;
    struct GcfList *fv = 0;
    int count = 0;
    struct GcfNode *e;

    if (resp == 0)
        ret = 2;
    else if (resp->owner == 0)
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
        if (GCFStruct_GetNextFV4Name(gcf->fields, key_list, &fv) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_nextFv);
        } else if (GCFStruct_CountListElements(fv, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(resp->owner, msg_count);
        } else {
            if (count > 0) {
                list = internStarRec_PAL_calloc(count, sizeof(unsigned int));
                if (list == 0) {
                    count = 0;
                    ret = 1;
                    CDispatcher_SendError2Router(resp->owner, msg_calloc);
                } else {
                    e = fv->first;
                    while (e != 0) {
                        if (PbType_fromStr(e->value, &list[i]) != 0) {
                            internStarRec_PAL_free(list);
                            ret = 1;
                            list = 0;
                            e = 0;
                            count = 0;
                            CDispatcher_SendError2Router(resp->owner, msg_typeId);
                        } else {
                            e = e->next;
                            i++;
                        }
                    }
                }
            }
            *resp->ppPhonePhonebooks = list;
            *resp->pNumOfPhonePhonebooks = count;
        }
    }
    return ret;
}
