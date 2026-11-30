/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern int database_state __asm__("d_0839f498");

int DataBase_StopPlugins(void) __asm__("FUN_080abc48");
int DataBase_Stop(void) __asm__("FUN_080abd10");

int DataBase_Stop(void)
{
    int s = database_state;
    int ret;

    if (s != 1)
        return 4;
    ret = DataBase_StopPlugins();
    if (ret != 0)
        database_state = 1;
    else
        database_state = 0;
    return ret;
}
