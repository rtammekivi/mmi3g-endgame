/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"

extern const char s_checkCrc[] __asm__("s_095ced1c");

class CSwdlTimerProcess {
public:
    virtual void v0();
    virtual void release();
    virtual void start(int period, int count);
    virtual void v3();
    virtual void v4();
    virtual int hasName(const CHBString &name);
};

class CSwdlProcessMap {
public:
    CSwdlTimerProcess *&operator[](int index) __asm__("FUN_0861e1fc");
    int find(const CHBString &name) __asm__("FUN_0861f828");
    void append(const CHBString &name, CSwdlTimerProcess *const &process) __asm__("FUN_086208cc");
    int m_count;
    int m_4[7];
};

class CSwdlProcessTimerEvents {
public:
    void startCheckCrc(int id) __asm__("FUN_086eb034");
    void createProcess(CSwdlTimerProcess **process, const CHBString &name, int period, int count) __asm__("FUN_086ea680");
    void addCrcEntry(CSwdlTimerProcess *process, int id) __asm__("FUN_086eaff0");
    int m_0[9];
    CSwdlProcessMap m_processes;
};

void CSwdlProcessTimerEvents::startCheckCrc(int id)
{
    CHBString name;
    name.format(s_checkCrc, id);
    int at = m_processes.find(name);
    if (at != -1) {
        m_processes[at]->start(50, -1);
    } else {
        CSwdlTimerProcess *process = 0;
        createProcess(&process, name, 50, -1);
        addCrcEntry(process, id);
        m_processes.append(name, process);
    }
}
