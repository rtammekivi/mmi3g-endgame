/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CBrowserMediaMgr.h"

bool CBrowserMedium::hasLanguage(const CHBString &language) const
{
    if (m_languages.find(language) == -1)
        return false;
    return true;
}

extern const CHBTraceInfo traceFillAvailable __asm__("d_09cfc920");
extern const char msgFillAvailable[] __asm__("s_09658140");

void CBrowserMediaMgr::fillAvailableMediaList(CBrowserMediaInfoList &list)
{
    CHBTrace trace(&traceFillAvailable);
    if (trace.isEnabled(64))
        trace.debug(msgFillAvailable, list.count());
    list.clear();
    const CBrowserMediumList &media = m_media;
    for (int i = 0; i < media.count(); i++)
        list.append(media[i].info());
}
