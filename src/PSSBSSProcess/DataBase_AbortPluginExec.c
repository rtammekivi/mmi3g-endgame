/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int DataBase_pluginExecAborted __asm__("d_0839eed0");

void DataBase_AbortPluginExec(void) __asm__("FUN_080aabc0");

void DataBase_AbortPluginExec(void)
{
    DataBase_pluginExecAborted = 1;
}
