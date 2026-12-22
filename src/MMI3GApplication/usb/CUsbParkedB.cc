/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV9CUsbObj05=0x0971b940 _ZN9CUsbObj05D1Ev=0x089c05d8 _ZN9CUsbObj05D0Ev=0x089c04a4 _ZThn20_N9CUsbObj05D1Ev=0x089c05cc _ZThn20_N9CUsbObj05D0Ev=0x089c0498 _ZThn244_N9CUsbObj05D1Ev=0x089c05bc _ZThn244_N9CUsbObj05D0Ev=0x089c0488 _ZThn260_N9CUsbObj05D1Ev=0x089c05ac _ZThn260_N9CUsbObj05D0Ev=0x089c0478 _ZN6CB0_05D2Ev=0x080753b4 _ZN6CB1_05D2Ev=0x089c22c4 _ZN6CB2_05D2Ev=0x089c0438 _ZN6CB3_05D2Ev=0x089c0458 _ZN6SMem48D1Ev=0x08c779a4 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 */
#include "CHBString.h"

struct CB0_05 {
    virtual ~CB0_05();
    virtual void b0_0();
    virtual void b0_1();
    virtual void b0_2();
    virtual void b0_3();
    virtual void b0_4();
    char pad[20 - 4];
};

struct CB1_05 {
    virtual ~CB1_05();
    virtual void b1_0(); virtual void b1_1(); virtual void b1_2(); virtual void b1_3();
    virtual void b1_4(); virtual void b1_5(); virtual void b1_6(); virtual void b1_7();
    virtual void b1_8(); virtual void b1_9(); virtual void b1_10(); virtual void b1_11();
    virtual void b1_12(); virtual void b1_13(); virtual void b1_14();
    char pad[0xe0 - 4];
};

struct CB2_05 {
    virtual ~CB2_05();
    virtual void b2_0();
    char pad[0x10 - 4];
};

struct CB3_05 {
    virtual ~CB3_05();
    virtual void b3_0();
    char pad[0x10 - 4];
};

struct SMem48 {
    char pad[0x30];
    ~SMem48();
};

struct CUsbObj05 : CB0_05, CB1_05, CB2_05, CB3_05 {
    unsigned short m_114;
    unsigned short m_116;
    SMem48 m_118;
    SMem48 m_148;
    SMem48 m_178;
    CHBString m_1a8;
    virtual void b0_0();
    virtual ~CUsbObj05();
};

extern "C" CUsbObj05 *F089bf8fc(CUsbObj05 *) __asm__("FUN_089bf8fc");
extern "C" void F089bf944(CB2_05 *) __asm__("FUN_089bf944");
extern "C" void F089bf960(CB3_05 *) __asm__("FUN_089bf960");
extern "C" void F080836a4(unsigned short) __asm__("FUN_080836a4");

CUsbObj05::~CUsbObj05() {
    register CB2_05 *b2 __asm__("r0") = F089bf8fc(this); __asm__("" : "+r"(b2)); F089bf944(b2);
    F089bf960(F089bf8fc(this));
    F080836a4(m_114);
    F080836a4(m_116);
}
