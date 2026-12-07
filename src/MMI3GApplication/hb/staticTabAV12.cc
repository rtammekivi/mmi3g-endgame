/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Tab {
    int v0, v1, v2, v3, v4, z;
    const char *p;
    const char *q;
};

extern int flag0906b630 __asm__("d_09a5cca4");
extern const char *ptrA0906b630 __asm__("d_09a5cca8");
extern const char *ptrB0906b630 __asm__("d_09a5ccac");
extern Tab tab0906b630 __asm__("d_09d7e108");
extern const char strA0906b630[] __asm__("d_0998bc40");
extern const char strB0906b630[] __asm__("d_0998bc9c");

Tab *get0906b630() __asm__("FUN_0906b630");

Tab *get0906b630()
{
    if (flag0906b630 == 0) {
        ptrA0906b630 = strA0906b630;
        ptrB0906b630 = strB0906b630;
        tab0906b630.v0 = 4;
        tab0906b630.v1 = 5;
        tab0906b630.v2 = 8;
        tab0906b630.v3 = 23;
        tab0906b630.v4 = 9;
        tab0906b630.p = strA0906b630;
        tab0906b630.q = strB0906b630;
        tab0906b630.z = 0;
        flag0906b630 = 1;
    }
    return &tab0906b630;
}
