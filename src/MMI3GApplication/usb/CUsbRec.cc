/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38  _ZN6UsbRecC1ERKi=0x089c3a30  _ZN6UsbRecC1Ev=0x089c3abc _ZN6UsbRecC1ERKS_=0x089c3cf8  _ZN6UsbRecC1ERKiS1_S1_S1_S1_RKcS3_S3_=0x089c3b48  _ZN6UsbRecC1ERKiS1_S1_RK6UsbSrc=0x089c3bec */
#include "CHBString.h"
extern const char emptyUsb[] __asm__("d_0971cc00");
struct UsbSrc;
struct UsbRec {
    int m0, m4, m8, m12;
    char c16, c17;
    int m20, m24;
    CHBString s28, s32, s36, s40, s44, s48;
    int m52, m56;
    char c60, c61, c62;
    int m64;
    UsbRec(const int &a);
    UsbRec();
    UsbRec(const UsbRec &o);
    UsbRec(const int &a4, const int &a8, const int &a12, const UsbSrc &s);
    UsbRec(const int &a4, const int &a8, const int &a12, const int &a52, const int &a56, const char &a60, const char &a61, const char &a62);
};
UsbRec::UsbRec(const int &a)
    : m0(a), m4(0), m8(0), m12(0), c16(0), c17(0), m20(0), m24(0), s28(emptyUsb), s32(emptyUsb), s36(emptyUsb),
      s40(emptyUsb), s44(emptyUsb), s48(emptyUsb), m52(0), m56(0), c60(0), c61(0), c62(0), m64(0)
{
}

UsbRec::UsbRec()
    : m0(0), m4(5), m8(0), m12(0), c16(0), c17(0), m20(0), m24(0), s28(emptyUsb), s32(emptyUsb), s36(emptyUsb),
      s40(emptyUsb), s44(emptyUsb), s48(emptyUsb), m52(0), m56(0), c60(0), c61(0), c62(0), m64(0)
{
}

UsbRec::UsbRec(const UsbRec &o)
    : m0(o.m0), m4(o.m4), m8(o.m8), m12(o.m12), c16(o.c16), c17(o.c17), m20(o.m20), m24(o.m24), s28(o.s28),
      s32(o.s32), s36(o.s36), s40(o.s40), s44(o.s44), s48(o.s48), m52(o.m52), m56(o.m56), c60(o.c60), c61(o.c61),
      c62(o.c62), m64(o.m64)
{
}

UsbRec::UsbRec(const int &a4, const int &a8, const int &a12, const int &a52, const int &a56, const char &a60,
               const char &a61, const char &a62)
    : m0(0), m4(a4), m8(a8), m12(a12), c16(0), c17(0), m20(0), m24(0), s28(emptyUsb), s32(emptyUsb), s36(emptyUsb),
      s40(emptyUsb), s44(emptyUsb), s48(emptyUsb), m52(a52), m56(a56), c60(a60), c61(a61), c62(a62), m64(0)
{
}

struct UsbSrc {
    char pad0[8];
    char b8, b9, b10, b11;
    int m12, m16;
    char pad20[16];
    char n36[64], n100[64], n164[64], n228[64], n292[64], n356[12];
    unsigned flags;
};

UsbRec::UsbRec(const int &a4, const int &a8, const int &a12, const UsbSrc &s)
    : m0(0), m4(a4), m8(a8), m12(a12), c16(s.b8), c17(s.b9), m20(s.m12), m24(s.m16), s28(s.n36), s32(s.n100),
      s36(s.n164), s40(s.n228), s44(s.n292), s48(s.n356), m52(0), m56(0), c60(0), c61(s.b10), c62(s.b11),
      m64(s.flags & 1)
{
}
