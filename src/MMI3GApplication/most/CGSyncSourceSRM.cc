/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZTV15CGSyncSourceSRM=0x095e0360 _ZTV16CSyncSourceTable=0x095e03e8 _ZN12CGSyncSourceC2EiiiiiiiitPv=0x09034894 _ZN15CGSyncSourceSRMC1Eiiiiiiii=0x0874b2f8 */
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

extern const unsigned short sourceAttributes __asm__("d_0997d808");

class CSyncSourceBase {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();

private:
    int m_4[14];
};

class CSyncAllocatorClient {
public:
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
};

class CSyncSourceTable {
public:
    CSyncSourceTable() {}
    virtual void clear();
};

class CGSyncSource : public CSyncSourceBase, public CSyncAllocatorClient {
public:
    CGSyncSource(int block, int instance, int first, int count, int priority, int channels, int rate, int mode, unsigned short attributes, void *context);
};

class CGSyncSourceSRM : public CGSyncSource {
public:
    CGSyncSourceSRM(int block, int instance, int first, int count, int priority, int channels, int rate, int mode);
    virtual void s0();
    virtual void a0();

private:
    CSyncSourceTable m_64;
};

CGSyncSourceSRM::CGSyncSourceSRM(int block, int instance, int first, int count, int priority, int channels, int rate, int mode)
    : CGSyncSource(block, instance, first, count, priority, channels, rate, mode, sourceAttributes, 0)
{
}
