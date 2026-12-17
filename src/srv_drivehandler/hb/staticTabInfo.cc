/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

struct Tab {
    int v0, v1, v2, v3, v4, z;
    const char *p;
    const char *q;
};


extern int flag08068cb4 __asm__("d_0807fb2c");
extern Tab tab08068cb4 __asm__("d_08080b44");
extern const char *ptrA08068cb4 __asm__("d_0807fb34");
extern const char *ptrP08068cb4 __asm__("d_0807fb30");
extern const char strA08068cb4[] __asm__("d_0807b274");

Tab *get08068cb4() __asm__("FUN_08068cb4");

Tab *get08068cb4()
{
    if (flag08068cb4 == 0) {
        ptrA08068cb4 = strA08068cb4;
        tab08068cb4.v0 = 2;
        tab08068cb4.v1 = 0;
        tab08068cb4.v2 = 0;
        tab08068cb4.v3 = 0;
        tab08068cb4.p = ptrP08068cb4;
        tab08068cb4.q = strA08068cb4;
        tab08068cb4.v4 = 0;
        tab08068cb4.z = 0;
        flag08068cb4 = 1;
    }
    return &tab08068cb4;
}
