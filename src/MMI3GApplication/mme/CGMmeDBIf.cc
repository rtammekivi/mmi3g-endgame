/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGMmeDBImpl.h"

extern const CHBTraceInfo traceRequest __asm__("d_09cda270");
extern const char sTrue[] __asm__("s_094f98ec");
extern const char sFalse[] __asm__("s_094f98f4");
extern const char sSetLocale[] __asm__("s_094f98fc");

void CGMmeDBIf::setLocale(const CHBString &locale, const CHBString &charset, const int &collationLevel,
                          const int &useICU)
{
    CHBTrace trace(&traceRequest);
    trace.info(sSetLocale, locale.c_str(), charset.c_str(), collationLevel, useICU ? sTrue : sFalse);
    m_impl->setLocale(locale, charset, collationLevel, useICU);
}
