/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");

extern const char key_value[] __asm__("s_082d53d0");

int sDCtrl_SetEventDestination_callDataComposeFunc(void *pCallGCFStruct, const char **pValue) __asm__("FUN_080b6268");

int sDCtrl_SetEventDestination_callDataComposeFunc(void *pCallGCFStruct, const char **pValue)
{
    int ret = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pValue == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_value, *pValue) != 0)
        ret = 1;
    return ret;
}
