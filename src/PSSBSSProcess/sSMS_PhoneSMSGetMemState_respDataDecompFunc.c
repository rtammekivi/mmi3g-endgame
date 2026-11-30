/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");
int PhoneSmsMemstate_fromStr(const char *s, int *out) __asm__("FUN_08097bec");

extern const char key_result[] __asm__("s_082aa994");
extern const char key_state[] __asm__("s_082acfac");

struct SMSMemStateResp {
    int state;
    int result;
};

int sSMS_PhoneSMSGetMemState_respDataDecompFunc(void *pRespGCFStruct, void *pData) __asm__("FUN_080978b8");

int sSMS_PhoneSMSGetMemState_respDataDecompFunc(void *pRespGCFStruct, void *pData)
{
    struct SMSMemStateResp *pResp = pData;
    int ret = 0;
    const char *result = 0;
    const char *state = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0)
        ret = 1;
    else if (PhoneResult_fromStr(result, &pResp->result) != 0)
        ret = 1;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_state, &state) != 0)
        ret = 1;
    else if (PhoneSmsMemstate_fromStr(state, &pResp->state) != 0)
        ret = 1;
    return ret;
}
