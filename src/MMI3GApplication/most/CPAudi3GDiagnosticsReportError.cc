/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"

extern const CHBTraceInfo diagnosticsInfo __asm__("d_09cf6cdc");
extern const char reportState[] __asm__("d_095dfd2c");

class CHBReportData {
public:
    CHBReportData &operator=(const CHBReportData &data) __asm__("FUN_08086194");

private:
    int m_0[7];
};

struct CReportState {
    char m_0[28];
    int m_28;
    int m_32[3];
    int m_44;
};

class CPAudi3GDiagnostics {
public:
    void reportError(unsigned short function, unsigned char instance, unsigned char type, unsigned char error,
                     const CHBReportData &data) __asm__("FUN_08749ee4");

private:
    CReportState &state() { return *(CReportState *)((char *)this + 64); }

    char m_0[52];
    unsigned short m_52;
    unsigned char m_54;
    unsigned char m_55;
    unsigned char m_56;
    CHBReportData m_60;
};

void CPAudi3GDiagnostics::reportError(unsigned short function, unsigned char instance, unsigned char type,
                                      unsigned char error, const CHBReportData &data)
{
    CHBTrace trace(&diagnosticsInfo);
    trace.info(reportState, state().m_28);
    if (state().m_28 == 0 && state().m_44 == 1) {
        m_52 = function;
        m_54 = instance;
        m_55 = type;
        m_56 = error;
        m_60 = data;
    }
}
