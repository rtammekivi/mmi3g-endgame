/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CCarPresCtrl00C2Ev=0x08075388 _ZN14CCarPresCtrl00D2Ev=0x080753b4 _ZN21CCarClimatePresCtrl20C2Ev=0x09144ec8 _ZN21CCarClimatePresCtrl20D2Ev=0x0914503c _ZN21CCarClimateBAPHandlerC1EP21CCarClimatePresCtrl20=0x0884d650 _ZN22CCarClimateCDEFHandlerC1EP21CCarClimatePresCtrl20=0x088470c8 _ZTV19CCarClimatePresCtrl=0x096665b0 _ZN19CCarClimatePresCtrlC1Ev=0x0884042c _ZN19CCarClimatePresCtrlD1Ev=0x08840510 _ZN19CCarClimatePresCtrlD0Ev=0x08840594 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"

void *operator new(unsigned int size) throw();
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo traceClimatePresCtrl __asm__("d_09cfd8c8");
extern const char sClimatePresCtrlFile[] __asm__("s_096667f8");

class CCarPresCtrl00 {
public:
    CCarPresCtrl00();
    virtual ~CCarPresCtrl00();
    char m_pad4[16];
};

class CCarClimatePresCtrl20 {
public:
    CCarClimatePresCtrl20();
    virtual ~CCarClimatePresCtrl20();
    char m_pad4[0x2e0];
};

class CCarClimateBAPHandler {
public:
    CCarClimateBAPHandler(CCarClimatePresCtrl20 *owner);
    virtual ~CCarClimateBAPHandler();
    char m_pad4[68];
};

class CCarClimateCDEFHandler {
public:
    CCarClimateCDEFHandler(CCarClimatePresCtrl20 *owner);
    virtual ~CCarClimateCDEFHandler();
    char m_pad4[128];
};

class CCarClimatePresCtrl : public CCarPresCtrl00, public CCarClimatePresCtrl20 {
public:
    CCarClimatePresCtrl();
    virtual ~CCarClimatePresCtrl();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual void u6();
    virtual void u7();
    virtual void u8();
    virtual void u9();
    virtual void u10();
    virtual void u11();
    virtual void u12();
    virtual void u13();
    virtual void u14();
    virtual void u15();
    virtual void u16();
    virtual void u17();
    virtual void u18();
    virtual void u19();
    virtual void u20();
    virtual void u21();
    virtual void u22();
    virtual void u23();
    virtual void u24();
    virtual void u25();
    virtual void u26();
    virtual void u27();
    virtual void u28();
    virtual void u29();
    virtual void u30();
    virtual void u31();
    virtual void u32();
    virtual void u33();
    virtual void u34();
    virtual void u35();
    virtual void u36();
    virtual void u37();
    virtual void u38();
    virtual void u39();
    virtual void u40();
    virtual void u41();
    virtual void u42();
    virtual void u43();
    virtual void u44();
    virtual void u45();

    CCarClimateBAPHandler *m_bap;
    CCarClimateCDEFHandler *m_cdef;
};

CCarClimatePresCtrl::CCarClimatePresCtrl()
    : m_bap(0), m_cdef(0)
{
    CHBTrace trace(&traceClimatePresCtrl);
    m_bap = new CCarClimateBAPHandler(this);
    m_cdef = new CCarClimateCDEFHandler(this);
    if (m_bap == 0)
        hbAssertFailed(76, sClimatePresCtrlFile);
    if (m_cdef == 0)
        hbAssertFailed(77, sClimatePresCtrlFile);
}

CCarClimatePresCtrl::~CCarClimatePresCtrl()
{
    delete m_bap;
    m_bap = 0;
    delete m_cdef;
    m_cdef = 0;
}
