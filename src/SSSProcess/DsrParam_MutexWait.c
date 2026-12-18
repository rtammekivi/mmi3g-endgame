/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

int FUN_080480f8();
int FUN_0804aa50();

int DsrParam_MutexWait(int a, int b, int c, int d) __asm__("FUN_081052ec");

int DsrParam_MutexWait(int a, int b, int c, int d)
{
    return FUN_080480f8(a, b, c, d);
}

int DsrParam_MutexSignal(int a, int b, int c, int d) __asm__("FUN_08105300");

int DsrParam_MutexSignal(int a, int b, int c, int d)
{
    return FUN_0804aa50(a, b, c, d);
}
