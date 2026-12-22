/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavRouteMemory.h"

extern const char s_CGNavRouteMemoryContainer[] __asm__("s_093fefb4");
extern const char s_mId[] __asm__("s_093fefd0");
extern const char s_mVisible[] __asm__("s_093fefdc");
extern const char s_mIsTrail[] __asm__("s_093fefec");
extern const char s_mIconId[] __asm__("s_093feffc");
extern const char s_mTitle[] __asm__("s_093ff00c");
extern const char s_routeCount[] __asm__("s_093ff018");
extern const char s_brace[] __asm__("s_093ff028");

CHBString CGNavRouteMemoryContainer::toString() const
{
    CHBString text;
    CHBString part;
    text.append(CHBString(s_CGNavRouteMemoryContainer));
    part.format(s_mId, m_id);
    text.append(part);
    part.format(s_mVisible, m_isVisible);
    text.append(part);
    part.format(s_mIsTrail, m_isTrail);
    text.append(part);
    part.format(s_mIconId, m_icon);
    text.append(part);
    part.format(s_mTitle, m_title.c_str());
    text.append(part);
    part.format(s_routeCount, m_route.size());
    text.append(part);
    text.append(CHBString(s_brace));
    return text;
}
