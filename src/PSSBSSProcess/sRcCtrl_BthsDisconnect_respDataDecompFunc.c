/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
};

int GCFStruct_GetIdentifier(struct GCFStruct *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int BthsError_FromString(const char *s, int *value) __asm__("FUN_08102b94");
int sRcCtrl_BthsDisconnect_respDataDecompFunc(struct GCFStruct *gcf, int *resp) __asm__("FUN_0811f8d8");

extern const char id_error[] __asm__("s_0830a86c");

int sRcCtrl_BthsDisconnect_respDataDecompFunc(struct GCFStruct *gcf, int *resp)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (gcf->type != 2
             || GCFStruct_GetIdentifier(gcf, id_error, &ident) != 0 || BthsError_FromString(ident, resp) != 0)
        ret = 1;
    return ret;
}
