/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int sRcCtrl_BSSSPPDisconnectSCO_callDataComposeFunc(void *gcf, int *req) __asm__("FUN_0811f2b4");

extern const char id_handle[] __asm__("s_0830a9f4");

int sRcCtrl_BSSSPPDisconnectSCO_callDataComposeFunc(void *gcf, int *req)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, *req) != 0)
        ret = 1;
    return ret;
}
