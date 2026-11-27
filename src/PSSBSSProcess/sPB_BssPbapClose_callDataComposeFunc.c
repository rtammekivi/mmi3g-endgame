/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");

extern const char key_value[] __asm__("s_08253630");

int sPB_BssPbapClose_callDataComposeFunc(void *pCallGCFStruct, int *pValue) __asm__("FUN_0805bd74");

int sPB_BssPbapClose_callDataComposeFunc(void *pCallGCFStruct, int *pValue)
{
    int ret = 0;

    if (pCallGCFStruct == 0)
        ret = 2;
    else if (pValue == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_value, *pValue) != 0)
        ret = 1;
    return ret;
}
