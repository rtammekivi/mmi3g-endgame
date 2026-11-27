/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GCFStruct {
    int type;
};

int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_BssSapResult_fromStr(const char *s, int *out) __asm__("FUN_081495dc");
int sPCtrl_BssSapDisconnect_respDataDecompFunc(struct GCFStruct *gcf, int *resp) __asm__("FUN_081462a0");

extern const char id_result[] __asm__("s_0833b794");

int sPCtrl_BssSapDisconnect_respDataDecompFunc(struct GCFStruct *gcf, int *resp)
{
    int ret = 0;
    const char *ident = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (gcf->type != 2 || GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0 || PCtrl_BssSapResult_fromStr(ident, resp) != 0)
        ret = 1;
    return ret;
}
