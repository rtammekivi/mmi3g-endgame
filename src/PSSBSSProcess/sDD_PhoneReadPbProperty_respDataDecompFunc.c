/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DDPbProperty {
    int used;
    int total;
    int firstIndex;
    int lastIndex;
    int numberLength;
    int nameLength;
};

struct DDPbPropertyResp {
    void *owner;
    struct DDPbProperty *prop;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08089b8c");

extern const char msg_invalid[] __asm__("s_082910b4");
extern const char key_result[] __asm__("s_08291108");
extern const char msg_getIdentifier[] __asm__("s_08291110");
extern const char msg_resultId[] __asm__("s_08291174");
extern const char key_used[] __asm__("s_082911cc");
extern const char msg_used[] __asm__("s_082911d4");
extern const char key_total[] __asm__("s_08291234");
extern const char msg_total[] __asm__("s_0829123c");
extern const char key_first_index[] __asm__("s_0829129c");
extern const char msg_first_index[] __asm__("s_082912a8");
extern const char key_last_index[] __asm__("s_08291310");
extern const char msg_last_index[] __asm__("s_0829131c");
extern const char key_number_length[] __asm__("s_08291384");
extern const char msg_number_length[] __asm__("s_08291394");
extern const char key_name_length[] __asm__("s_082913fc");
extern const char msg_name_length[] __asm__("s_08291408");

int sDD_PhoneReadPbProperty_respDataDecompFunc(void *pRespGCFStruct, struct DDPbPropertyResp *pResp)
    __asm__("FUN_08083f88");

int sDD_PhoneReadPbProperty_respDataDecompFunc(void *pRespGCFStruct, struct DDPbPropertyResp *pResp)
{
    int ret = 0;
    const char *ident = 0;
    int *used = 0;
    int *total = 0;
    int *firstIndex = 0;
    int *lastIndex = 0;
    int *numberLength;
    int *nameLength = 0;

    numberLength = 0;
    if (pResp == 0)
        ret = 2;
    else if (pResp->owner == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_invalid);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_getIdentifier);
    } else if (PhoneResult_fromStr(ident, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultId);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_used, &used) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_used);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_total, &total) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_total);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_first_index, &firstIndex) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_first_index);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_last_index, &lastIndex) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_last_index);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_number_length, &numberLength) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_number_length);
    } else if (GCFStruct_GetInteger(pRespGCFStruct, key_name_length, &nameLength) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_name_length);
    } else {
        pResp->prop->used = *used;
        pResp->prop->total = *total;
        pResp->prop->firstIndex = *firstIndex;
        pResp->prop->lastIndex = *lastIndex;
        pResp->prop->nameLength = *nameLength;
        pResp->prop->numberLength = *numberLength;
    }
    return ret;
}
