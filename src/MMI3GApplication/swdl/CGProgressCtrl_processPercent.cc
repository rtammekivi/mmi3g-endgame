/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c __sdivsi3_i4=0x08048e3c _ZN13CProgressInfoC1Ev=0x08730794 _ZN13CProgressInfoD1Ev=0x087307c8 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_processTrace __asm__("d_09ce57b0");
extern const char s_received[] __asm__("s_095cd034");
extern const char s_error[] __asm__("s_095cd08c");
extern const char s_reported[] __asm__("s_095cd0ac");

struct CSwdlPercentEvent {
    int m_0[5];
    signed char m_percent;
    short m_error;
    unsigned short m_detail;
    signed char m_process;
};

class CProgressInfo {
public:
    CProgressInfo();
    ~CProgressInfo();
    unsigned char m_percent;
    unsigned char m_total;
    short m_error;
    CHBString m_name;
    unsigned short m_step;
    unsigned short m_steps;
    int m_c;
};

class CGProgressCtrl {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void failed();
    virtual void progress(const CProgressInfo &info);
    void processPercent(const CSwdlPercentEvent &event) __asm__("FUN_086ddc50");
    unsigned short step() __asm__("FUN_086ddc28");
    unsigned short steps() __asm__("FUN_086ddc3c");
    int m_4[3];
    unsigned short m_processes;
    unsigned short m_process;
    signed char m_percent;
    short m_error;
    unsigned short m_detail;
    CHBString m_name;
};

void CGProgressCtrl::processPercent(const CSwdlPercentEvent &event)
{
    CHBTrace trace(&s_processTrace);
    m_percent = event.m_percent;
    m_process = event.m_process;
    short error = event.m_error;
    unsigned short detail = event.m_detail;
    trace.info(s_received, m_process, m_processes - 1, m_percent, m_error, detail);
    if (error != 0 && error != -1) {
        trace.info(s_error, m_error, m_process, error);
        m_error = error;
        m_detail = detail;
    }
    if (m_percent != 100 || m_error > 0)
        trace.info(s_reported, m_process, m_processes - 1, m_percent, m_error, detail);
    CProgressInfo info;
    info.m_error = m_error;
    info.m_percent = m_percent;
    info.m_total = step() * 100 / steps();
    info.m_step = step();
    info.m_steps = steps();
    info.m_name = m_name;
    if (m_process != 100)
        progress(info);
    if (error) {
        failed();
        m_error = 0;
        m_detail = 0;
    }
}
