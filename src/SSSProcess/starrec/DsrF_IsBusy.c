/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

extern int *DSR_handles[] __asm__("d_081806c8");
int DsrF_IsBusy(int handle) __asm__("FUN_080a908c");

int DsrF_IsBusy(int handle)
{
    int state = *DSR_handles[handle];
    int ret = 0;

    if (state == 14 || state == 11 || state == 13 || state == 10 || state == 12)
        ret = 1;
    return ret;
}
