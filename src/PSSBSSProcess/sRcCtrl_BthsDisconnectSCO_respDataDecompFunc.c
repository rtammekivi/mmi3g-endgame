/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BthsError_FromString(const char *s, int *value) __asm__("FUN_08102b94");
int sRcCtrl_BthsDisconnectSCO_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_0811fc34");

extern const char id_error[] __asm__("s_0830a86c");

int sRcCtrl_BthsDisconnectSCO_respDataDecompFunc(void *gcf, int *resp)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0 || BthsError_FromString(ident, resp) != 0)
        ret = 1;
    return ret;
}
