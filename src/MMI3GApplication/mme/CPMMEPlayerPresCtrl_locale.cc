/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

CHBString leftOf(const CHBString &s, int n) __asm__("FUN_080793a8");

extern const CHBTraceInfo traceSetLocale __asm__("d_09cf8384");
extern const char sSetLocale[] __asm__("s_095ed2d4");

void CPMMEPlayerPresCtrl::setLocale(const CHBString &locale)
{
    CHBTrace trace(&traceSetLocale);
    CHBString language(leftOf(locale, 2));
    CHBString country(locale.mid(2));
    bool reindex = m_locale.isEmpty() ? false : true;
    trace.info(sSetLocale, language.c_str(), country.c_str(), reindex);
    m_store->setLocale((char *)this + 1000, language, country, 3, reindex);
    m_locale = locale;
    m_2e3c = 0;
}
