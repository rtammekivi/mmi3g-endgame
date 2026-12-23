/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CGMapObjectSelectionC1ERKS_=0x08d328bc _ZN16CGMapNameHitListD1Ev=0x081117ac */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameManager.h"

extern const CHBTraceInfo traceResponseInfo __asm__("d_09d85a90");
extern const char s_099fe914[] __asm__("s_099fe914");
extern const char s_099fe934[] __asm__("s_099fe934");
extern const char s_099fe944[] __asm__("s_099fe944");
extern const char s_099fe954[] __asm__("s_099fe954");
extern const char s_099fe964[] __asm__("s_099fe964");
extern const char s_099fe978[] __asm__("s_099fe978");
extern const char s_099fe97c[] __asm__("s_099fe97c");
extern const char s_099fe98c[] __asm__("s_099fe98c");
extern const char s_099fe9a0[] __asm__("s_099fe9a0");
extern const char s_099fe9cc[] __asm__("s_099fe9cc");
extern const char s_099fe9f4[] __asm__("s_099fe9f4");
extern const char s_099fea24[] __asm__("s_099fea24");
extern const char s_099fea5c[] __asm__("s_099fea5c");

static inline int isAscii(const CHBString &text)
{
    return (unsigned)text.size() <= text.length();
}

void CGMapNameManager::respond(CGMapObjectSelection &selection, CGMapSelectionListener *listener, int request)
{
    CHBTrace trace(&traceResponseInfo);
    trace.info(s_099fe914, selection.m_hits.count());
    if (trace.isEnabled(8)) {
        for (unsigned short i = 0; i < selection.m_hits.count(); i++) {
            trace.info(s_099fe934, i, selection.m_hits[i].type(), selection.m_hits[i].m_name.c_str());
            trace.info(s_099fe944, selection.m_hits[i].area().m_origin.x(), selection.m_hits[i].area().m_origin.y(),
                       selection.m_hits[i].area().m_size.width(), selection.m_hits[i].area().m_size.height());
            trace.info(s_099fe954, selection.m_hits[i].globalHigh(), selection.m_hits[i].globalLow());
            trace.info(s_099fe964, isAscii(selection.m_hits[i].m_name));
            if (isAscii(selection.m_hits[i].m_name)) {
                trace.info(s_099fe978, selection.m_hits[i].m_name.c_str());
            } else {
                for (unsigned j = 0; j < (unsigned)selection.m_hits[i].m_name.length(); j++) {
                    int character = selection.m_hits[i].m_name.at(j);
                    trace.info(s_099fe97c, j, character, (char)character);
                }
            }
        }
    }
    trace.info(s_099fe98c, selection.m_0[0], selection.m_0[1], selection.m_language);
    switch (selection.m_kind) {
    case 1:
        trace.info(s_099fe9a0);
        listener->positionSelected(request, selection);
        break;
    case 2:
        trace.info(s_099fe9cc);
        listener->areaSelected(request, selection);
        break;
    case 0:
        trace.info(s_099fe9f4);
        listener->notFound(request, selection);
        break;
    case 3:
        trace.info(s_099fea24);
        listener->selected(selection);
        break;
    case 4:
        trace.info(s_099fea5c);
        listener->selected(selection);
        break;
    }
}
