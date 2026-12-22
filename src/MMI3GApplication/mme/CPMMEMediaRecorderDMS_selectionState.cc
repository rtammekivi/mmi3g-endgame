/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceSelectionState __asm__("d_09cf9744");
extern const char sAllSelected[] __asm__("s_096041c8");
extern const char sFolderSelected[] __asm__("s_096041ec");
extern const char sRequestSelection[] __asm__("s_0960421c");
extern const char sqlSelectionState[] __asm__("s_09604240");

void CPMMEMediaRecorderDMS::updateSelectionState(const CPlaylistEntryList &levels)
{
    CHBTrace trace(&traceSelectionState);
    m_selectAll = 0;
    int n = m_folders.size();
    if (n == 0)
        return;
    if (m_dmsFacade) {
        int depth = levels.size();
        if (depth == 0)
            return;
        if (m_presCtrl->isCopying()) {
            m_selectAll = 1;
            if (depth == 1) {
                for (int i = 0; i < n; i++) {
                    if (m_folders[i].isSelected != 1) {
                        m_selectAll = 0;
                        break;
                    }
                }
                trace.info(sAllSelected, m_selectAll);
                return;
            }
            if (depth == 2) {
                for (int i = 0; i < n; i++) {
                    if (levels.last().id == m_folders[i].id) {
                        if (m_folders[i].isSelected != 1)
                            m_selectAll = 0;
                        break;
                    }
                }
                trace.info(sFolderSelected, levels.last().id, m_selectAll);
                if (depth == 2)
                    return;
            }
        }
        trace.info(sRequestSelection, levels.last().id);
        CHBVariant64 arguments(levels.last().id);
        m_selectionQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlSelectionState), 0, -1, 0, 0,
                                                    &arguments, -1);
    }
}
