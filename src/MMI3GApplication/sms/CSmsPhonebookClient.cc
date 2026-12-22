/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN11CStringListD1Ev=0x0804d4b0 _ZN11CStringListC1Ei=0x0806c468 */
#include "CSmsPhonebookClient.h"

extern const CHBTraceInfo traceDataChanged __asm__("d_09d058ec");
extern const CHBTraceInfo traceResponseNames __asm__("d_09d058e0");
extern const char sUnspecific[] __asm__("s_096edd68");
extern const char sNewProfile[] __asm__("s_096edd74");
extern const char sDownloadComplete[] __asm__("s_096edd80");
extern const char sUnkown[] __asm__("s_096edd94");
extern const char sDataChangedReason[] __asm__("s_096edd9c");
extern const char sErrorResolvingNames[] __asm__("s_096ede2c");

void CSmsPhonebookClient::dataChanged(const int &reason)
{
    CHBTrace trace(&traceDataChanged);
    CHBString text;
    switch (reason) {
    case 0:
        text = CHBString(sUnspecific);
        break;
    case 1:
        text = CHBString(sNewProfile);
        break;
    case 2:
        text = CHBString(sDownloadComplete);
        break;
    default:
        text = CHBString(sUnkown);
        break;
    }
    if (trace.isEnabled(64))
        trace.debug(sDataChangedReason, text.c_str());
    m_controller->fsm().dataChanged();
}

void CSmsPhonebookClient::responseNames(const CPhonebookNameList &names, const int &error)
{
    CHBTrace trace(&traceResponseNames);
    CStringList resolved(names.count());
    if (error == 0) {
        for (int i = 0; i < names.count(); ++i)
            resolved.append(names[i].text());
    } else {
        trace.warning(sErrorResolvingNames, error);
    }
    m_controller->fsm().namesResolved(resolved);
}
