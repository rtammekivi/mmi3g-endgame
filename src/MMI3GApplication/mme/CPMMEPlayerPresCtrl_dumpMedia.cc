/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEPlayerPresCtrlParts.h"

extern const CHBTraceInfo traceDumpMedia __asm__("d_09cf84f8");
extern const char sDumpingMedia[] __asm__("s_095edfb0");
extern const char sEmptyEntry[] __asm__("s_095edfc4");
extern const char sEntry[] __asm__("s_095edfec");
extern const char sDumpEnd[] __asm__("s_095ee034");
extern const char sNoMedia[] __asm__("s_095ee038");

const char *mediaTypeName(int type) __asm__("FUN_09077aa4");

enum { MEDIATYPE_EMPTY = 10 };

void CPMMEPlayerPresCtrl::dumpMedia()
{
    CHBTrace trace(&traceDumpMedia);
    const CMediaEntryList &media = m_media;
    if (media.size() > 0) {
        if (trace.isEnabled(8)) {
            trace.info(sDumpingMedia);
            for (int i = 0; i < media.size(); i++) {
                if (media.entry(i).type == MEDIATYPE_EMPTY) {
                    trace.info(sEmptyEntry, i, media.entry(i).medium(), media.entry(i).device());
                } else if (trace.isEnabled(64)) {
                    const char *typeName = mediaTypeName(media.entry(i).type);
                    trace.debug(sEntry, i, typeName, media.entry(i).path.c_str(),
                                media.entry(i).medium(), media.entry(i).device(), media.entry(i).name.c_str());
                }
            }
            trace.info(sDumpEnd);
        }
    } else {
        trace.info(sNoMedia);
    }
    m_lastModes.dump();
}
