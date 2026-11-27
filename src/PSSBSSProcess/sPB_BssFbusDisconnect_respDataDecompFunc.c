/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BssFbus_fromStr(const char *s, int *out) __asm__("FUN_0805c688");

extern const char key_error[] __asm__("s_082526d4");

int sPB_BssFbusDisconnect_respDataDecompFunc(int *pRespGCFStruct, int *pResult) __asm__("FUN_0805b0fc");

int sPB_BssFbusDisconnect_respDataDecompFunc(int *pRespGCFStruct, int *pResult)
{
    int ret = 0;
    const char *error = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pResult == 0)
        ret = 2;
    else if (*pRespGCFStruct != 2
             || GCFStruct_GetIdentifier(pRespGCFStruct, key_error, &error) != 0
             || BssFbus_fromStr(error, pResult) != 0)
        ret = 1;
    return ret;
}
