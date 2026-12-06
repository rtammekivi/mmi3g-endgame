/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct T087cbf50 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual int vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    void set(void *v) __asm__("FUN_087cbf50");
    char m_4[24];
    char m_28[36];
    int m_64;
    int m_68;
};

int g087cbf50(void *a, void *b) __asm__("FUN_08780c34");

void T087cbf50::set(void *v)
{
    int r = vf15();
    if (r == 0) {
        vf23();
        g087cbf50(m_28, v);
        m_68 = r;
    }
}

void l087cb5ac(void *t, void *p) __asm__("FUN_087cb4a0");
void *i087cb5ac(void *l, int i) __asm__("FUN_087cb4b0");
int h087cb5ac(void *p, int n, int x, void *t) __asm__("FUN_087cb534");
int f087cb5ac(int *a, int x) __asm__("FUN_087cb5ac");

int f087cb5ac(int *a, int x)
{
    int t;
    l087cb5ac(&t, a + 7);
    int n = a[0];
    void *p = 0;
    if (n > 0)
        p = i087cb5ac(a, 0);
    return h087cb5ac(p, n, x, &t);
}

void l087d01cc(void *t, void *p) __asm__("FUN_087d01bc");
void *i087d01cc(void *l, int i) __asm__("FUN_087cff98");
int h087d01cc(void *p, int n, int x, void *t) __asm__("FUN_087d0144");
int f087d01cc(int *a, int x) __asm__("FUN_087d01cc");

int f087d01cc(int *a, int x)
{
    int t;
    l087d01cc(&t, a + 9);
    int n = a[0];
    void *p = 0;
    if (n > 0)
        p = i087d01cc(a, 0);
    return h087d01cc(p, n, x, &t);
}
