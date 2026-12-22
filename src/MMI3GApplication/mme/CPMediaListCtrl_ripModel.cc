/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CMediumListC1ERKS_=0x0876f624 _ZN11CMediumListD1Ev=0x0876e40c */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo traceRipModel __asm__("d_09cf78f4");
extern const char sFileComplete[] __asm__("s_095e7768");
extern const char sRequesting[] __asm__("s_095e77a0");
extern const char sUnhandled[] __asm__("s_095e77d0");

enum { MODEL_RIP_EVENT = 0x80000000 };
enum { SLOT_HDD = 3 };
enum { FLAG_PRESENT = 1 };
enum {
    RIPEVENT_RIP_FILE_COMPLETE = 1,
    RIPEVENT_RIP_COMPLETE = 6,
    RIPEVENT_RIP_STOPPED = 7,
    RIPEVENT_DELETE_COMPLETE = 10,
    RIPEVENT_DELETE_STOPPED = 11,
    RIPEVENT_ERROR = 15
};

void CPMediaListCtrl::onRipModel(const SPlayerModelEvent &event)
{
    CHBTrace trace(&traceRipModel);
    if (event.id == MODEL_RIP_EVENT) {
        switch (m_rip->event) {
        case RIPEVENT_RIP_FILE_COMPLETE: {
            trace.info(sFileComplete);
            CMediumList media(m_media);
            for (int i = 0; i < media.size(); i++) {
                const SMedium &medium = media[i];
                if (medium.slotType == SLOT_HDD) {
                    if (medium.flags & FLAG_PRESENT)
                        requestMediastores();
                    break;
                }
            }
            break;
        }
        case RIPEVENT_RIP_COMPLETE:
        case RIPEVENT_RIP_STOPPED:
        case RIPEVENT_DELETE_COMPLETE:
        case RIPEVENT_DELETE_STOPPED:
        case RIPEVENT_ERROR:
            trace.info(sRequesting);
            requestMediastores();
            break;
        }
    }
    trace.info(sUnhandled);
}
