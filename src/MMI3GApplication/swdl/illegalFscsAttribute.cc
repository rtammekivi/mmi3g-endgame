/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "CSwdlTypes.h"

extern const CHBTraceInfo traceSetIllegalFscs __asm__("d_09ce33f0");
extern const char s_095ac694[];
extern const char s_095ac6e4[];
extern const char s_095ac674[];
extern const char s_095ac6ec[];

class CSwdlIllegalFscsStub {
public:
    void setIllegalFscs(const CSwdlIntList &fscs) __asm__("FUN_08631078");

private:
    enum { Valid = 2 };

    void updateIllegalFscs(const CSwdlIntList &fscs) __asm__("FUN_0872b3ac");

    char m_stub[144];
    CSwdlIntList m_illegalFscs;
    char m_attributes[112];
    int m_illegalFscsState;
};

void CSwdlIllegalFscsStub::setIllegalFscs(const CSwdlIntList &fscs)
{
    CHBTrace trace(&traceSetIllegalFscs);
    if (m_illegalFscsState == Valid && m_illegalFscs == fscs) {
        trace.info(s_095ac694);
    } else {
        CHBString text;
        for (signed char i = 0; i < fscs.count(); i++) {
            CHBString fsc;
            fsc.format(s_095ac6e4, fscs.state(i));
            text.append(fsc);
            if (i > 0)
                text.append(s_095ac674);
        }
        if (trace.isEnabled(64))
            trace.debug(s_095ac6ec, text.c_str());
    }
    updateIllegalFscs(fscs);
}
