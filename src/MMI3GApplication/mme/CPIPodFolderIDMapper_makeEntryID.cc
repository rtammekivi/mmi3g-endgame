/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPIPodPlayerPresCtrl.h"

extern const CHBTraceInfo traceMakeEntryID __asm__("d_09cf8ab8");
extern const char msgZeroNamed[] __asm__("s_095f4e10");
extern const char msgZero[] __asm__("s_095f4e48");
extern const char msgGeneratedNamed[] __asm__("s_095f4e7c");
extern const char msgGenerated[] __asm__("s_095f4ebc");

void CPIPodFolderIDMapper::makeEntryID(unsigned long long &id, int offset, int folder, const char *name)
{
    CHBTrace trace(&traceMakeEntryID);
    offset &= 0xffffff;
    folder &= 0xffffff;
    id = folder;
    id <<= 24;
    id |= offset;
    if (id == 0) {
        if (name)
            trace.error(msgZeroNamed, name, offset, folder);
        else
            trace.error(msgZero, offset, folder);
    } else {
        if (name)
            trace.info(msgGeneratedNamed, id, name, offset, folder);
        else
            trace.info(msgGenerated, id, offset, folder);
    }
}
