/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCResp {
    void *owner;
    char *address;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int PhoneCtrl_fromStr(const char *s, int *out) __asm__("FUN_080a0ae0");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");

extern const char msg_invalid[] __asm__("s_082bb71c");
extern const char key_address[] __asm__("s_082b92ac");
extern const char msg_address[] __asm__("s_082bb778");
extern const char key_result[] __asm__("s_082b8378");
extern const char msg_result[] __asm__("s_082bb7e8");
extern const char msg_resultId[] __asm__("s_082bb854");

int sVCardDyn_PhoneCtrlGetInstProps_respDataDecompFunc(void *pRespGCFStruct, void *pData) __asm__("FUN_080a010c");

int sVCardDyn_PhoneCtrlGetInstProps_respDataDecompFunc(void *pRespGCFStruct, void *pData)
{
    struct VCResp *pResp = pData;
    int ret = 0;
    const char *result = 0;
    const char *address = 0;

    if (pResp == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_invalid);
    } else if (GCFStruct_GetString(pRespGCFStruct, key_address, &address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_address);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_result);
    } else if (PhoneCtrl_fromStr(result, &pResp->result) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_resultId);
    } else
        StarRec_PAL_strncpy(pResp->address, address, 17);
    return ret;
}
