/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceDeleteQueue __asm__("d_09cf9780");
extern const char sDeleteQueue[] __asm__("s_09604818");
extern const char sNoFacade[] __asm__("s_09603e30");
extern const char fmtText[] __asm__("s_09604554");
extern const char sqlInsertFile[] __asm__("s_09604848");
extern const char sSql[] __asm__("s_09604868");
extern const char sAdding[] __asm__("s_09604870");
extern const char sPlaylist[] __asm__("s_09604898");
extern const char sUnsupported[] __asm__("s_096048c8");

int CPMMEMediaRecorderDMS::executeDeleteQueueEntry(const unsigned long long &entryID, const int &entryType, int,
                                                   const unsigned &, int isAdded)
{
    CHBTrace trace(&traceDeleteQueue);
    trace.info(sDeleteQueue);
    int empty = 1;
    m_trackCount = 0;
    if (m_dmsFacade) {
        CHBString sql;
        if ((entryType == 4 || entryType == 7 || entryType == 8) != 0)
            return 2;
        if (entryType == 1 || entryType == 2) {
            sql.format(fmtText, sqlInsertFile);
            CHBVariantListBuilder builder(2, 1);
            builder.append(CHBVariant64((unsigned)toFlag(isAdded)));
            builder.append(CHBVariant64(entryID));
            CHBVariant64 arguments(builder.list());
            if (trace.isEnabled(64))
                trace.debug(sSql, sql.c_str());
            trace.info(sAdding, entryID, toFlag(isAdded));
            m_dmsFacade->execute((CMediaDMSListener *)this, sql, 0, &arguments, 1);
            return 1;
        }
        if (entryType == 5) {
            empty = 0;
            trace.info(sPlaylist);
        } else {
            empty = 0;
            trace.info(sUnsupported);
        }
    } else {
        empty = 0;
        trace.error(sNoFacade);
    }
    m_presCtrl->updateFolderEmpty(int(empty));
    return 0;
}
