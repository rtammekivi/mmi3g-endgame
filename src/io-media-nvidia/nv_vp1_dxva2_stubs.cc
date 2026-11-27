/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
void operator delete(void *p);

extern void *const hd_ddsp_vt[];
__asm__(".set hd_ddsp_vt, d_082bf962 + 10");

struct hd_ddsp {
    void *const *vptr;
};

struct hd_dxva2 {
    void *vptr;
    int f4, f8, f12, f16;
    int v2() __asm__("FUN_0824fd40");
    void v4() __asm__("FUN_0824fd60");
    void v5() __asm__("FUN_0824fd80");
    void v7() __asm__("FUN_0824fda0");
    void v6() __asm__("FUN_0824fdc0");
    int v8(int a, int b, int c) __asm__("FUN_0824fde0");
};

int hd_dxva2::v2()
{
    return 0;
}

void hd_dxva2::v4()
{
}

void hd_dxva2::v5()
{
}

void hd_dxva2::v7()
{
}

void hd_dxva2::v6()
{
}

int hd_dxva2::v8(int a, int b, int c)
{
    f8 = a;
    f12 = b;
    f16 = c;
    return 0;
}

void hd_ddsp_d1(hd_ddsp *p) __asm__("FUN_0824fe00");
void hd_ddsp_d1(hd_ddsp *p)
{
    p->vptr = hd_ddsp_vt;
}

void hd_ddsp_d0(hd_ddsp *p) __asm__("FUN_0824fe20");
void hd_ddsp_d0(hd_ddsp *p)
{
    p->vptr = hd_ddsp_vt;
    operator delete(p);
}
