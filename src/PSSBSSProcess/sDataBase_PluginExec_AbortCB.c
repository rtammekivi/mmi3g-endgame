/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int DataBase_AbortPluginExec(void) __asm__("FUN_080aabc0");

int sDataBase_PluginExec_AbortCB(void *self, int *pCallGCFStruct) __asm__("FUN_080a5b74");

int sDataBase_PluginExec_AbortCB(void *self, int *pCallGCFStruct)
{
    DataBase_AbortPluginExec();
    return 0;
}
