/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");

extern const char key_result[] __asm__("s_082aa994");
extern const char key_msgReference[] __asm__("s_082ac66c");

struct SMSSendPDUResp {
    int msgReference;
    int result;
};

int sSMS_PhoneSMSSendPDU_respDataDecompFunc(void *pRespGCFStruct, struct SMSSendPDUResp *pResp) __asm__("FUN_08096ae4");

int sSMS_PhoneSMSSendPDU_respDataDecompFunc(void *pRespGCFStruct, struct SMSSendPDUResp *pResp)
{
    int ret = 0;
    const char *result = 0;
    int *msgReference = 0;

    if (pResp == 0)
        ret = 2;
    else if (pRespGCFStruct == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0)
        ret = 1;
    else if (PhoneResult_fromStr(result, &pResp->result) != 0)
        ret = 1;
    else if (pResp->result == 1) {
        if (GCFStruct_GetInteger(pRespGCFStruct, key_msgReference, &msgReference) != 0)
            ret = 1;
        else
            pResp->msgReference = *msgReference;
    }
    return ret;
}
