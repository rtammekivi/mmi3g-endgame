/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PhoneResult_fromStr(const char *s, int *out) __asm__("FUN_08097af0");

extern const char key_error[] __asm__("s_082aa994");

int sSMS_PhoneSMSWriteSCA_respDataDecompFunc(void *pRespGCFStruct, int *pResult) __asm__("FUN_08096ec8");

int sSMS_PhoneSMSWriteSCA_respDataDecompFunc(void *pRespGCFStruct, int *pResult)
{
    int ret = 0;
    const char *error = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResult == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &error) != 0
             || PhoneResult_fromStr(error, pResult) != 0)
        ret = 1;
    return ret;
}
