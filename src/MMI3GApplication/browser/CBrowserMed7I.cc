/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void put083aaeac(int h, void *p, int c) __asm__("FUN_08f647b8");
void put083aaeac2(int h, void *p, int c) __asm__("FUN_08f64808");
void put083aaeac3(int h, const int *p, int c) __asm__("FUN_08f64778");
void put083aaeac4(int h, void *p, int c) __asm__("FUN_08f6449c");
void put083aaeac5(int h, const int *p, int c) __asm__("FUN_08f64690");
void put083aaeac6(int h, const int *p, int c) __asm__("FUN_08f6451c");
void put083aaeac7(int h, const int *p, int c) __asm__("FUN_08f644dc");
void put083aaeac8(int h, void *p, int c) __asm__("FUN_08f64650");
void f083aaeac(char *self) __asm__("FUN_083aaeac");

void f083aaeac(char *self)
{
    int fl[4];
    put083aaeac(*(int *)(self + 36), self + 56, *(int *)(self + 20));
    put083aaeac2(*(int *)(self + 36), self + 68, *(int *)(self + 20));
    fl[0] = *(int *)(self + 52) == 0;
    put083aaeac3(*(int *)(self + 36), fl, *(int *)(self + 20));
    put083aaeac4(*(int *)(self + 36), self + 72, *(int *)(self + 20));
    fl[1] = *(int *)(self + 48) == 0;
    put083aaeac5(*(int *)(self + 36), fl + 1, *(int *)(self + 20));
    fl[2] = *(int *)(self + 44) == 0;
    put083aaeac6(*(int *)(self + 36), fl + 2, *(int *)(self + 20));
    fl[3] = *(int *)(self + 40) == 0;
    put083aaeac7(*(int *)(self + 36), fl + 3, *(int *)(self + 20));
    put083aaeac8(*(int *)(self + 36), self + 76, *(int *)(self + 20));
}
