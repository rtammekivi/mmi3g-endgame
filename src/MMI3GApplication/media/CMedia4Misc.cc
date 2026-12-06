/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct V6 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void *p);
};

void f087aa8f4(char *a) __asm__("FUN_087aa8f4");

void f087aa8f4(char *a)
{
    *(int *)(a + 0x210) = 0;
    ((V6 *)(a + 0x188))->vf5(a + 0x274);
}

extern char vt087ad560[] __asm__("d_09608464");

void f087ad560(int *a, const int *s) __asm__("FUN_087ad560");

void f087ad560(int *a, const int *s)
{
    a[0] = (int)vt087ad560;
    a[1] = (int)s;
    a[2] = s[0];
    a[3] = s[2];
    a[4] = s[3];
    a[5] = s[4];
    a[6] = 0;
    a[7] = 0;
}
