/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN7CUsbA20C1ERKS_=0x089be22c _ZN7CUsbA20D1Ev=0x089bdf14 _ZN7CUsbA72C1ERKS_=0x089be37c _ZN7CUsbA72D1Ev=0x089bdf6c */

struct CUsbA20 {
    CUsbA20(const CUsbA20 &o);
    ~CUsbA20();
    void swap(CUsbA20 &o) __asm__("FUN_089be158");
    CUsbA20 &operator=(const CUsbA20 &o) __asm__("FUN_089be2c0");
    char m_d[20];
};

CUsbA20 &CUsbA20::operator=(const CUsbA20 &o)
{
    if (this != &o) {
        CUsbA20 tmp(o);
        swap(tmp);
    }
    return *this;
}

struct CUsbA72 {
    CUsbA72(const CUsbA72 &o);
    ~CUsbA72();
    void swap(CUsbA72 &o) __asm__("FUN_089be184");
    CUsbA72 &operator=(const CUsbA72 &o) __asm__("FUN_089be410");
    char m_d[72];
};

CUsbA72 &CUsbA72::operator=(const CUsbA72 &o)
{
    if (this != &o) {
        CUsbA72 tmp(o);
        swap(tmp);
    }
    return *this;
}
