/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DaResult_fromStr(const char *s, int *out) __asm__("FUN_08089c88");

extern const char key_error[] __asm__("s_08291108");

int sDD_PhoneBookCancel_respDataDecompFunc(void *pRespGCFStruct, int *pResult) __asm__("FUN_080869dc");

int sDD_PhoneBookCancel_respDataDecompFunc(void *pRespGCFStruct, int *pResult)
{
    int ret = 0;
    const char *error = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResult == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &error) != 0
             || DaResult_fromStr(error, pResult) == 1)
        ret = 1;
    return ret;
}
