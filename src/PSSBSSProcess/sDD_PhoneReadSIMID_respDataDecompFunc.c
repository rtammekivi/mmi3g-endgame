/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08089b8c");

extern const char msg_invalid_param[] __asm__("s_0829587c");
extern const char key_result[] __asm__("s_08291108");
extern const char msg_get_failed[] __asm__("s_082958cc");
extern const char msg_conv_failed[] __asm__("s_0829592c");
extern const char key_value[] __asm__("s_08295980");
extern const char msg_getString_failed[] __asm__("s_08295988");

struct DDResp {
    void *owner;
    char *value;
    int result;
};

int sDD_PhoneReadSIMID_respDataDecompFunc(void *pRespGCFStruct, struct DDResp *pResp) __asm__("FUN_08087b28");

int sDD_PhoneReadSIMID_respDataDecompFunc(void *pRespGCFStruct, struct DDResp *pResp)
{
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));
    const char *result = 0;
    const char *value = 0;

    if (pResp == 0)
        ret = 2;
    else if (pResp->owner == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->owner, msg_invalid_param);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_get_failed);
    } else if (PhoneResult_fromStr(result, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->owner, msg_conv_failed);
    } else if (pResp->result == 1) {
        if (({ int r_ = GCFStruct_GetString(pRespGCFStruct, key_value, &value); asm volatile ("" : : "r" (busy)); r_; }) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pResp->owner, msg_getString_failed);
        } else
            StarRec_PAL_strncpy(pResp->value, value, 63);
    }
    return ret;
}
