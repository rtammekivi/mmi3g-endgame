/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
int GCFCreator_FreeGCFMsg(char *msg);

int GDM_FreeMsg(char **msg) __asm__("FUN_080513e8");

int GDM_FreeMsg(char **msg)
{
    char *m;

    if (msg == 0 || *msg == 0)
        return 7;
    m = *msg;
    *msg = 0;
    if (GCFCreator_FreeGCFMsg(m) != 0)
        return 26;
    return 0;
}
