/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");

extern const char key_result[] __asm__("s_082aa994");
extern const char key_index[] __asm__("s_082ab17c");

struct SMSWritePDUResp {
    int index;
    int result;
};

int sSMS_PhoneSMSWritePDU_respDataDecompFunc(void *pRespGCFStruct, struct SMSWritePDUResp *pResp) __asm__("FUN_08097218");

int sSMS_PhoneSMSWritePDU_respDataDecompFunc(void *pRespGCFStruct, struct SMSWritePDUResp *pResp)
{
    int ret = 0;
    const char *result = 0;
    int *index = 0;

    if (pResp == 0)
        ret = 2;
    else if (pRespGCFStruct == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0)
        ret = 1;
    else if (PhoneResult_fromStr(result, &pResp->result) != 0)
        ret = 1;
    else if (pResp->result == 1) {
        if (GCFStruct_GetInteger(pRespGCFStruct, key_index, &index) != 0)
            ret = 1;
        else
            pResp->index = *index;
    }
    return ret;
}
