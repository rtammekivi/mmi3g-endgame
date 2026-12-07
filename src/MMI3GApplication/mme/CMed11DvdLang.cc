/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo trace08790510 __asm__("d_09cf8d6c");
extern const char msg08790510a[] __asm__("s_095f72e8");
extern const char msg08790510b[] __asm__("s_095f731c");

struct DvdLangCtrl08790510 {
    void setPreferred(const CHBString &language) __asm__("FUN_08790510");

    char m_pad0[16];
    CPDvdPlayer *m_dvd;
};

void DvdLangCtrl08790510::setPreferred(const CHBString &language)
{
    CHBTrace trace(&trace08790510);
    const char *text = language.c_str();
    trace.info(msg08790510a, text);
    if ((unsigned)(language.size() + 1) > 1)
        m_dvd->setMenuLanguage(CDvdLanguage(text[0], text[1]));
    else
        trace.warning(msg08790510b, text);
}
