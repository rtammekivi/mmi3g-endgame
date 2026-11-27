/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int sPhone_AppendCallList(void *p, void *gcf) __asm__("FUN_08121584");
int sPhone_AppendEvCallList(void *gcf, void *p) __asm__("FUN_08137ce4");

int sPhone_AppendEvCallList(void *gcf, void *p)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (p == 0)
        ret = 2;
    else if (sPhone_AppendCallList(p, gcf) != 0)
        ret = 1;
    return ret;
}
