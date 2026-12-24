/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -DCHBSTRING_INLINE_COMPARE_ASSIGN -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strcmp=0x0804bcd4 */
#include "CHBString.h"
#include "CHBTrace.h"

struct SRoadSignType {
    unsigned short m_type;
    CHBString m_country;
    CHBString m_prefix;
};

enum { SignTypeAmount = 202 };

extern const CHBTraceInfo traceCalculateSignType __asm__("d_09d8b7d0");
extern const SRoadSignType g_signTypes[SignTypeAmount] __asm__("d_09d8ae58");
extern const char g_searchText[] __asm__("s_09a15388");
extern const char g_notFoundText[] __asm__("s_09a153bc");
extern const char g_foundText[] __asm__("s_09a153d0");

int calculateSignType(const CHBString &country, const CHBString &prefix) __asm__("FUN_09357554");

int calculateSignType(const CHBString &country, const CHBString &prefix)
{
    CHBTrace trace(&traceCalculateSignType);
    unsigned type = 0;
    trace.info(g_searchText, country.c_str(), prefix.c_str());
    for (int i = SignTypeAmount - 1; i >= 0; i--) {
        if (country == g_signTypes[i].m_country && prefix == g_signTypes[i].m_prefix) {
            type = g_signTypes[i].m_type;
            break;
        }
    }
    if (!type)
        trace.info(g_notFoundText);
    else
        trace.info(g_foundText, type);
    return type;
}
