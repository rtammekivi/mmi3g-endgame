/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceLastSync __asm__("d_09cf9df0");
extern const char sMediaFlagsNotOk[] __asm__("s_09610b54");
extern const char sLastSyncTimestamp[] __asm__("s_09610b80");

unsigned long long CPMMEPlayerFolderCtrl::lastSyncTimestamp()
{
    unsigned long long stamp = 0;
    CHBTrace trace(&traceLastSync);
    CFolderMediaSync *sync = m_mediaSync;
    CFolderSyncedMedia &media = sync->m_media;
    if (sync->m_state == 2) {
        for (int i = 0; i < media.m_count; i++) {
            stamp = stamp >= media[i].m_stamp ? stamp : media[i].m_stamp;
        }
    } else {
        trace.warning(sMediaFlagsNotOk);
    }
    trace.info(sLastSyncTimestamp, stamp);
    return stamp;
}
