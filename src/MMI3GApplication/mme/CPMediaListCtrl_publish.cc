/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7SMediumC1ERKS_=0x0918c4fc _ZN7SMediumD1Ev=0x0918c478 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo tracePublish __asm__("d_09cf78a0");
extern const char sMedium[] __asm__("s_095e6f78");
extern const char sPostMedialist[] __asm__("s_095e6fe0");

extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");
const char *mediumTypeText(int type) __asm__("FUN_09077aa4");
const char *slotTypeText(int slotType) __asm__("FUN_08f74c08");
const char *fileSystemText(int fileSystem) __asm__("FUN_08f74a20");

enum { TRACE_CLASS = 0x30000020, TRACE_POST_MEDIALIST = 501 };

void CPMediaListCtrl::publish(CMediumList &media)
{
    CHBTrace trace(&tracePublish);
    updateNames(media);
    for (int i = 0; i < media.size(); i++) {
        SMedium medium(media[i]);
        trace.info(sMedium, medium.slot, (int)medium.deviceId, (int)medium.msid, medium.flags, mediumTypeText(medium.type),
                   medium.isPlayable, medium.path.c_str(), slotTypeText(medium.slotType), fileSystemText(medium.fileSystem),
                   medium.instance, medium.access, slotText(medium.slot).c_str());
    }
    onMediaList(media);
    TraceEvent(TRACE_CLASS, TRACE_POST_MEDIALIST, sPostMedialist);
}
