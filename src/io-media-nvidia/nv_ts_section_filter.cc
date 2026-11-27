/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 _ZdlPv=0x08045420 */
extern "C" void *memset(void *, int, unsigned) throw();
void operator delete(void *p) throw();

struct CNvCrc {
    CNvCrc(int bits, unsigned poly, unsigned init, int a, int b, int c);
    char d[1];
};

struct CNvTransportSectionFilter {
    CNvTransportSectionFilter(void *cb);
    virtual void key();
    unsigned char buf[0x1800];
    int fill;
    int f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
    void *cb;
    CNvCrc crc;
};

CNvTransportSectionFilter::CNvTransportSectionFilter(void *cb)
    : fill(0), f0(0), f1(0), f2(0), f3(0), f4(0), f5(0), f6(0), f7(0), f8(0), f9(0), cb(cb),
      crc(32, 0x4c11db7, 0xffffffff, 0, 0, 0)
{
    memset(buf, 0, sizeof(buf));
}

extern char ft_tsf_vt __asm__("d_082b9e48");

struct ft_tsf {
    void *vt;
};

void ft_tsf_dtor2(ft_tsf *p) __asm__("FUN_081a5fc0");
void ft_tsf_dtor2(ft_tsf *p)
{
    p->vt = &ft_tsf_vt;
}

void ft_tsf_dtor1(ft_tsf *p) __asm__("FUN_081a5fe0");
void ft_tsf_dtor1(ft_tsf *p)
{
    p->vt = &ft_tsf_vt;
}

void ft_tsf_dtor0(ft_tsf *p) __asm__("FUN_081a6000");
void ft_tsf_dtor0(ft_tsf *p)
{
    p->vt = &ft_tsf_vt;
    operator delete(p);
}

__asm__(".set _ZN6CNvCrcC1Eijjiii, FUN_0824b700\n"
        ".set _ZTV25CNvTransportSectionFilter, d_082b9e40\n"
        ".global FUN_081a5ec0\n.set FUN_081a5ec0, _ZN25CNvTransportSectionFilterC2EPv\n"
        ".global FUN_081a5f40\n.set FUN_081a5f40, _ZN25CNvTransportSectionFilterC1EPv");
