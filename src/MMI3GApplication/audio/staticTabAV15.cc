/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct Tab {
    int v0, v1, v2, v3, v4, z;
    const char *p;
    const char *q;
};

extern int flag0906ef50 __asm__("d_09a5ccbc");
extern const char *ptrA0906ef50 __asm__("d_09a5ccc0");
extern const char *ptrB0906ef50 __asm__("d_09a5ccc4");
extern Tab tab0906ef50 __asm__("d_09d7e1a8");
extern const char strA0906ef50[] __asm__("d_0998c0bc");
extern const char strB0906ef50[] __asm__("d_0998c0c0");

Tab *get0906ef50() __asm__("FUN_0906ef50");

Tab *get0906ef50()
{
    if (flag0906ef50 == 0) {
        ptrA0906ef50 = strA0906ef50;
        ptrB0906ef50 = strB0906ef50;
        tab0906ef50.v0 = 1;
        tab0906ef50.v1 = 1;
        tab0906ef50.v2 = 2;
        tab0906ef50.v3 = 1;
        tab0906ef50.p = strA0906ef50;
        tab0906ef50.q = strB0906ef50;
        tab0906ef50.v4 = 1;
        tab0906ef50.z = 0;
        flag0906ef50 = 1;
    }
    return &tab0906ef50;
}

extern int flag0906942c __asm__("d_09a5cc98");
extern const char *ptrA0906942c __asm__("d_09a5cc9c");
extern const char *ptrB0906942c __asm__("d_09a5cca0");
extern Tab tab0906942c __asm__("d_09d7e0b8");
extern const char strA0906942c[] __asm__("d_0998ba3c");
extern const char strB0906942c[] __asm__("d_0998ba50");

Tab *get0906942c() __asm__("FUN_0906942c");

Tab *get0906942c()
{
    if (flag0906942c == 0) {
        ptrA0906942c = strA0906942c;
        ptrB0906942c = strB0906942c;
        tab0906942c.v0 = 2;
        tab0906942c.v1 = 2;
        tab0906942c.v2 = 1;
        tab0906942c.v3 = 5;
        tab0906942c.p = strA0906942c;
        tab0906942c.q = strB0906942c;
        tab0906942c.v4 = 3;
        tab0906942c.z = 0;
        flag0906942c = 1;
    }
    return &tab0906942c;
}

extern int flag09071fe4 __asm__("d_09a5ccd4");
extern const char *ptrA09071fe4 __asm__("d_09a5ccd8");
extern const char *ptrB09071fe4 __asm__("d_09a5ccdc");
extern Tab tab09071fe4 __asm__("d_09d7e248");
extern const char strA09071fe4[] __asm__("d_0998c4c8");
extern const char strB09071fe4[] __asm__("d_0998c4ec");

Tab *get09071fe4() __asm__("FUN_09071fe4");

Tab *get09071fe4()
{
    if (flag09071fe4 == 0) {
        ptrA09071fe4 = strA09071fe4;
        ptrB09071fe4 = strB09071fe4;
        tab09071fe4.v0 = 1;
        tab09071fe4.v1 = 3;
        tab09071fe4.v2 = 0;
        tab09071fe4.v3 = 9;
        tab09071fe4.p = strA09071fe4;
        tab09071fe4.q = strB09071fe4;
        tab09071fe4.v4 = 5;
        tab09071fe4.z = 0;
        flag09071fe4 = 1;
    }
    return &tab09071fe4;
}

extern int flag09088d28 __asm__("d_09a5cdec");
extern const char *ptrA09088d28 __asm__("d_09a5cdf0");
extern const char *ptrB09088d28 __asm__("d_09a5cdf4");
extern Tab tab09088d28 __asm__("d_09d7e56c");
extern const char strA09088d28[] __asm__("d_0998f204");
extern const char strB09088d28[] __asm__("d_0998f214");

Tab *get09088d28() __asm__("FUN_09088d28");

Tab *get09088d28()
{
    if (flag09088d28 == 0) {
        ptrA09088d28 = strA09088d28;
        ptrB09088d28 = strB09088d28;
        tab09088d28.v0 = 1;
        tab09088d28.v1 = 1;
        tab09088d28.v2 = 0;
        tab09088d28.v3 = 4;
        tab09088d28.p = strA09088d28;
        tab09088d28.q = strB09088d28;
        tab09088d28.v4 = 2;
        tab09088d28.z = 0;
        flag09088d28 = 1;
    }
    return &tab09088d28;
}
