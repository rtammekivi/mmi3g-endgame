/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-regmove -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"
#include "tIZManeuverData.h"

extern const char s_noName[] __asm__("s_09466e40");
extern const char s_first[] __asm__("s_09466e44");
extern const char s_valid[] __asm__("s_09466e80");
extern const char s_notValid[] __asm__("s_09466e88");
extern const char s_second[] __asm__("s_09466e94");

void tIZManeuverData::calcMainSymbol(const char *name, const tIZManeuverData *first, const tIZManeuverData *second)
{
    rgTrace(&traceInfo, s_first, name ? name : s_noName, first->m_symbols.m_junctionId, first->m_symbols.m_roundabout);
    if (second)
        rgTrace(&traceInfo, s_second, second->m_symbols.m_junctionId, second->m_symbols.m_connector, second->m_symbols.m_roundabout, second->hasStreetName() ? s_valid : s_notValid, second->m_symbols.m_action);
}
