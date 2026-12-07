/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void base28B(void *p) __asm__("FUN_08075388");
void sub1_28B(void *p) __asm__("FUN_080b44a4");
void sub2_28B(void *p) __asm__("FUN_0808581c");
int create28B(int a, void *b, int c) __asm__("FUN_084dff14");
int clear28B(void *p, int v, int n) __asm__("FUN_0804b7cc");
void init28B(void *p) __asm__("FUN_08905b54");
void *alloc28B(int n) __asm__("FUN_0807e738");
void attach28B(void *p, void *q) __asm__("FUN_08094968");

extern char v0_08908804[] __asm__("d_096c0000");
extern char v1_08908804[] __asm__("d_096c0038");
extern char v2_08908804[] __asm__("d_096c004c");
void h_08908804(void *p) __asm__("FUN_08907e54");
void f08908804(int *p, int a) __asm__("FUN_08908804");
void f08908804(int *p, int a)
{
    base28B(p);
    sub1_28B(p + 5);
    sub2_28B(p + 9);
    p[0] = (int)v0_08908804;
    p[13] = a;
    p[5] = (int)v1_08908804;
    p[9] = (int)v2_08908804;
    p[14] = create28B(1, p + 5, 0);
    clear28B(p + 15, 0, 12);
    init28B(p + 18);
    int *q = p + 31;
    int *s;
    register int z __asm__("r1");
    __asm__ volatile("mov #0,%0" : "=r"(z));
    __asm__ volatile("mov %1,%0\n\tadd #64,%0" : "=r"(s) : "r"(p));
    q[1] = z;
    s[15] = z;
    q[2] = z;
    h_08908804(p);
    void *o = alloc28B(16);
    if (o)
        attach28B(o, p + 9);
    p[33] = (int)o;
}

extern char v0_0890a908[] __asm__("d_096c0f94");
extern char v1_0890a908[] __asm__("d_096c0fcc");
extern char v2_0890a908[] __asm__("d_096c0fe0");
void h_0890a908(void *p) __asm__("FUN_08909b60");
void f0890a908(int *p, int a) __asm__("FUN_0890a908");
void f0890a908(int *p, int a)
{
    base28B(p);
    sub1_28B(p + 5);
    sub2_28B(p + 9);
    p[0] = (int)v0_0890a908;
    p[13] = a;
    p[5] = (int)v1_0890a908;
    p[9] = (int)v2_0890a908;
    p[14] = create28B(1, p + 5, 0);
    clear28B(p + 15, 0, 12);
    init28B(p + 18);
    int *q = p + 31;
    int *s;
    register int z __asm__("r1");
    __asm__ volatile("mov #0,%0" : "=r"(z));
    __asm__ volatile("mov %1,%0\n\tadd #64,%0" : "=r"(s) : "r"(p));
    q[1] = z;
    s[15] = z;
    q[2] = z;
    h_0890a908(p);
    void *o = alloc28B(16);
    if (o)
        attach28B(o, p + 9);
    p[33] = (int)o;
}

extern char v0_0890652c[] __asm__("d_096bed90");
extern char v1_0890652c[] __asm__("d_096bedc8");
extern char v2_0890652c[] __asm__("d_096beddc");
void h_0890652c(void *p) __asm__("FUN_08905970");
void f0890652c(int *p, int a) __asm__("FUN_0890652c");
void f0890652c(int *p, int a)
{
    base28B(p);
    sub1_28B(p + 5);
    sub2_28B(p + 9);
    p[0] = (int)v0_0890652c;
    p[13] = a;
    p[5] = (int)v1_0890652c;
    p[9] = (int)v2_0890652c;
    p[14] = create28B(1, p + 5, 0);
    clear28B(p + 15, 0, 12);
    init28B(p + 18);
    int *q = p + 31;
    int *s;
    register int z __asm__("r1");
    __asm__ volatile("mov #0,%0" : "=r"(z));
    __asm__ volatile("mov %1,%0\n\tadd #64,%0" : "=r"(s) : "r"(p));
    q[1] = z;
    s[15] = z;
    q[2] = z;
    h_0890652c(p);
    void *o = alloc28B(16);
    if (o)
        attach28B(o, p + 9);
    p[33] = (int)o;
}
