/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");

extern const char msg_invalid_param[] __asm__("s_082ab5bc");
extern const char key_result[] __asm__("s_082aa994");
extern const char msg_get_failed[] __asm__("s_082ab610");
extern const char msg_conv_failed[] __asm__("s_082ab66c");

struct SMSInst {
    void *owner;
};

struct SMSResp {
    struct SMSInst *inst;
    int result;
};

int sSMS_PhoneRegisterEvents_respDataDecompFunc(void *pRespGCFStruct, struct SMSResp *pResp) __asm__("FUN_08095ce8");

int sSMS_PhoneRegisterEvents_respDataDecompFunc(void *pRespGCFStruct, struct SMSResp *pResp)
{
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));
    const char *result = 0;

    if (pResp == 0 || pResp->inst == 0)
        ret = 2;
    else if (pRespGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pResp->inst->owner, msg_invalid_param);
    } else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->inst->owner, msg_get_failed);
    } else if (PhoneResult_fromStr(result, &pResp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pResp->inst->owner, msg_conv_failed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
