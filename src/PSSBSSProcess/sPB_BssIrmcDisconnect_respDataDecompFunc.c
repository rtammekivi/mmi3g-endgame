/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BssIrmc_fromStr(const char *s, int *out) __asm__("FUN_0805c618");

extern const char key_error[] __asm__("s_08253628");

int sPB_BssIrmcDisconnect_respDataDecompFunc(int *pRespGCFStruct, int *pResult) __asm__("FUN_08059c18");

int sPB_BssIrmcDisconnect_respDataDecompFunc(int *pRespGCFStruct, int *pResult)
{
    int ret = 0;
    const char *error = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResult == 0)
        ret = 2;
    else if (*pRespGCFStruct != 2
             || GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &error) != 0
             || BssIrmc_fromStr(error, pResult) != 0)
        ret = 1;
    return ret;
}
