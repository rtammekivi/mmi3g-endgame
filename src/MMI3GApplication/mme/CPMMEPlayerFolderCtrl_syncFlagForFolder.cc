/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPMMEPlayerFolderCtrl.h"

extern const CHBTraceInfo traceSyncFlagForFolder __asm__("d_09cf9e80");
extern const char sSyncFlagFolderID[] __asm__("s_09610c2c");
extern const char sSyncFlagFolder[] __asm__("s_09610c48");
extern const char sSyncFlagOtherFolder[] __asm__("s_09610c6c");
extern const char sSyncFlagForFolderEmpty[] __asm__("s_09610cb0");
extern const char sNotSyncFlagForFolder[] __asm__("s_09610ce4");

void CPMMEPlayerFolderCtrl::vcGetSyncFlagForFolder(CMediaResultSet *result)
{
    CHBTrace trace(&traceSyncFlagForFolder);
    if ((result == m_syncFlagForFolderQuery) & (result != 0)) {
        if (result->rowCount() != 0) {
            CMediaRow row;
            CHBVariant64 value;
            result->row(0, row);
            value = row.get(0);
            if (trace.isEnabled(64)) {
                trace.debug(sSyncFlagFolderID, value.toInt64());
            }
            if (lastEntry(m_path).id == value.toInt64()) {
                value = row.get(1);
                if (trace.isEnabled(64)) {
                    trace.debug(sSyncFlagFolder, value.toInt64());
                }
                m_mediumID = value.toInt64();
            } else {
                trace.error(sSyncFlagOtherFolder);
            }
        } else {
            trace.error(sSyncFlagForFolderEmpty);
        }
    } else {
        trace.error(sNotSyncFlagForFolder);
    }
}
