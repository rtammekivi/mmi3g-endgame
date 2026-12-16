/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZN10CBaseA6fe4C2Ev=0x08075388 _ZN10CBaseB6fe4C2Ev=0x084d3cd0 _ZN10CBaseC6fe4C2EPv9CHBStringi=0x084b0584 _ZN10CObj166fe4C1EPv=0x08094968 _ZN14CSGTelDevPhoneC1EPvRK9CHBStringS3_=0x084a6fe4 _ZTV14CSGTelDevPhone=0x0952e440 */
#include "CHBString.h"

class CBaseA6fe4 {
public:
    CBaseA6fe4();
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7();
    virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15();
    virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19();
    virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23();
    virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27();
    virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31();
    virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35();
    virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39();
    virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43();
    virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47();
    virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51();
    virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55();
    virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59();
    virtual void a60(); virtual void a61(); virtual void a62(); virtual void a63();
    virtual void a64(); virtual void a65(); virtual void a66(); virtual void a67();
    virtual void a68(); virtual void a69(); virtual void a70(); virtual void a71();
    virtual void a72(); virtual void a73(); virtual void a74(); virtual void a75();
    virtual void a76(); virtual void a77(); virtual void a78(); virtual void a79();
    virtual void a80(); virtual void a81(); virtual void a82(); virtual void a83();
    virtual void a84(); virtual void a85(); virtual void a86(); virtual void a87();
    virtual void a88(); virtual void a89(); virtual void a90(); virtual void a91();
    virtual void a92(); virtual void a93(); virtual void a94(); virtual void a95();
    virtual void a96(); virtual void a97(); virtual void a98(); virtual void a99();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a104(); virtual void a105(); virtual void a106(); virtual void a107();
    virtual void a108(); virtual void a109(); virtual void a110(); virtual void a111();
    virtual void a112(); virtual void a113(); virtual void a114(); virtual void a115();
    virtual void a116(); virtual void a117();
    char m_a[16];
};

class CBaseB6fe4 {
public:
    CBaseB6fe4();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7();
    virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11();
    virtual void b12(); virtual void b13(); virtual void b14(); virtual void b15();
    virtual void b16(); virtual void b17(); virtual void b18(); virtual void b19();
    virtual void b20(); virtual void b21(); virtual void b22(); virtual void b23();
    virtual void b24(); virtual void b25(); virtual void b26(); virtual void b27();
    virtual void b28(); virtual void b29(); virtual void b30(); virtual void b31();
    virtual void b32(); virtual void b33(); virtual void b34(); virtual void b35();
    virtual void b36(); virtual void b37(); virtual void b38(); virtual void b39();
    virtual void b40(); virtual void b41(); virtual void b42(); virtual void b43();
    virtual void b44(); virtual void b45(); virtual void b46(); virtual void b47();
    virtual void b48(); virtual void b49(); virtual void b50(); virtual void b51();
    virtual void b52(); virtual void b53(); virtual void b54(); virtual void b55();
    virtual void b56(); virtual void b57(); virtual void b58(); virtual void b59();
    virtual void b60(); virtual void b61(); virtual void b62(); virtual void b63();
    virtual void b64(); virtual void b65(); virtual void b66(); virtual void b67();
    virtual void b68(); virtual void b69(); virtual void b70(); virtual void b71();
    virtual void b72(); virtual void b73(); virtual void b74(); virtual void b75();
    virtual void b76(); virtual void b77(); virtual void b78(); virtual void b79();
    virtual void b80(); virtual void b81(); virtual void b82(); virtual void b83();
    virtual void b84(); virtual void b85(); virtual void b86(); virtual void b87();
    virtual void b88(); virtual void b89(); virtual void b90(); virtual void b91();
    virtual void b92(); virtual void b93(); virtual void b94(); virtual void b95();
    virtual void b96(); virtual void b97(); virtual void b98(); virtual void b99();
    virtual void b100(); virtual void b101(); virtual void b102(); virtual void b103();
    virtual void b104(); virtual void b105(); virtual void b106(); virtual void b107();
    virtual void b108(); virtual void b109(); virtual void b110(); virtual void b111();
    virtual void b112(); virtual void b113();
    char m_b[0x1d4 - 20 - 4];
};

class CBaseC6fe4 {
public:
    CBaseC6fe4(void *scp, CHBString name, int zero);
    virtual void c0();
    int reg1(int) __asm__("FUN_084b2108");
    int reg2(int) __asm__("FUN_084b207c");
    int reg3(int) __asm__("FUN_084b1e4c");
    int reg4(int) __asm__("FUN_084b1938");
    int reg5(int) __asm__("FUN_084b18ac");
    int reg6(int) __asm__("FUN_084b1794");
    int reg7(int) __asm__("FUN_084b1708");
    int reg8(int) __asm__("FUN_084b1330");
    int reg9(int) __asm__("FUN_084b0b28");
    char m_c[0x270 - 0x1d4 - 4];
};

struct CObj166fe4 {
    int m_d[4];
    CObj166fe4(void *p);
};

extern int g_09931fc8 __asm__("d_09931fc8");
extern int g_09cde40c __asm__("d_09cde40c");

class CSGTelDevPhone : public CBaseA6fe4, public CBaseB6fe4, public CBaseC6fe4 {
public:
    CSGTelDevPhone(void *scp, const CHBString &a, const CHBString &b);
    virtual void a0();
    int m_270;
    CHBString m_274;
    CObj166fe4 *m_278;
    int m_27c;
    int m_280;
    int m_284;
    int m_288;
    int m_28c;
};

CSGTelDevPhone::CSGTelDevPhone(void *scp, const CHBString &a, const CHBString &b)
    : CBaseA6fe4(), CBaseB6fe4(), CBaseC6fe4(scp, b, 0),
      m_270(0), m_274()
{
    m_27c = 0;
    m_280 = 0;
    int z = g_09931fc8;
    m_284 = z;
    m_288 = z;
    m_28c = z;
    reg1(0);
    reg2(0);
    reg3(0);
    reg4(0);
    reg5(0);
    reg6(0);
    reg7(0);
    reg8(0);
    reg9(0);
    g_09cde40c = 42;
    m_278 = new CObj166fe4(static_cast<CBaseC6fe4 *>(this));
}
