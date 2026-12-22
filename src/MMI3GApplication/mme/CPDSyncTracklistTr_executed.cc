/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1ERK9CHBStringi=0x08328e10 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec */
#include "CPDSyncTransactions.h"

void removeNumberSuffix(CHBString &name) __asm__("FUN_0879cf80");

extern const CHBTraceInfo traceTracklistExecuted __asm__("d_09cfa36c");
extern const char sGotTracklist[] __asm__("s_09626028");
extern const char sFirstWindowId[] __asm__("s_09626050");
extern const char sFirstFolderId[] __asm__("s_0962606c");
extern const char sWindowIndexRequested[] __asm__("s_09626088");
extern const char sWindowIndex[] __asm__("s_096260b8");
extern const char sTracklistEntry[] __asm__("s_096260cc");
extern const char sTracklistFailed[] __asm__("s_096260f0");
extern const char sWrongSubjectPtr[] __asm__("s_09625b8c");

void CPDSyncTracklistTr::onExecuted(const int &error, CMediaResultSet *result)
{
    CHBTrace trace(&traceTracklistExecuted);
    if ((result == m_query.result) & (result != 0)) {
        if (error == 0) {
            unsigned n = result->rowCount();
            CMediaRow row;
            CHBVariant64 value;
            trace.info(sGotTracklist, n);
            for (unsigned i = 0; i < n; i++) {
                CPlaylistEntry entry;
                result->row(i, row);
                value = row.get(0);
                long long window = value.toInt64();
                value = row.get(1);
                entry.id = value.toInt64();
                value = row.get(5);
                entry.name = value.toString();
                value = row.get(7);
                if (value.toInt() == 1) {
                    removeNumberSuffix(entry.name);
                    entry.type = 4;
                    value = row.get(6);
                    splitDisplayName(value.toString(), entry.displayName);
                } else {
                    m_owner->fixTitle(entry.name);
                    value = row.get(6);
                    entry.displayName = value.toString();
                    value = row.get(4);
                    switch (value.toInt64()) {
                    case 0:
                        entry.type = 0;
                        break;
                    case 1:
                        entry.type = 1;
                        break;
                    case 2:
                        entry.type = 2;
                        break;
                    case 3:
                        entry.type = 2;
                        break;
                    case 4:
                        entry.type = 3;
                        break;
                    default:
                        entry.type = 0;
                        break;
                    }
                }
                entry.m_20 = 0;
                entry.flags = 0;
                value = row.get(9);
                if (value.toInt64() == 0)
                    entry.flags |= 4;
                m_tracks.append(entry);
                if (i == 0) {
                    value = row.get(8);
                    trace.info(sFirstWindowId, window);
                    if (trace.isEnabled(64))
                        trace.debug(sFirstFolderId, value.toInt64());
                    window -= value.toInt64();
                    if (m_entryID == 0) {
                        m_position = m_index;
                        trace.info(sWindowIndexRequested, m_position);
                    } else {
                        m_position = window;
                        trace.info(sWindowIndex, (int)window);
                    }
                }
                if (trace.isEnabled(64))
                    trace.debug(sTracklistEntry, window, entry.id, entry.name.c_str(), entry.displayName.c_str());
            }
            finished(TRANSACTION_SUCCEEDED);
        } else {
            trace.error(sTracklistFailed, error);
            finished(TRANSACTION_FAILED);
        }
    } else {
        trace.error(sWrongSubjectPtr);
    }
}
