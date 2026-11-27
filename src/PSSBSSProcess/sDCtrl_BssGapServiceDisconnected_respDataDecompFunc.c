/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BssGapError_fromStr(const char *s, int *out) __asm__("FUN_08060c24");

extern const char key_error[] __asm__("s_082d5020");

int sDCtrl_BssGapServiceDisconnected_respDataDecompFunc(void *pRespGCFStruct, int *pResult) __asm__("FUN_080b6a0c");

int sDCtrl_BssGapServiceDisconnected_respDataDecompFunc(void *pRespGCFStruct, int *pResult)
{
    int ret = 0;
    const char *error = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResult == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &error) != 0
             || BssGapError_fromStr(error, pResult) != 0)
        ret = 1;
    return ret;
}
