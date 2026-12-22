/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBVariant64C1Ei=0x08328d14 _ZN12CHBVariant64C1Ej=0x08328d00 _ZN12CHBVariant64C1Ey=0x08328d38 _ZN12CHBVariant64C1Ex=0x08328da4 _ZN12CHBVariant64C1ERK14CHBVariantList=0x08328f10 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 */
#include "CPMMEMediaRecorderDMS.h"

extern const CHBTraceInfo traceEnable __asm__("d_09cf9810");
extern const char sEnable[] __asm__("s_09604c24");
extern const char sMediumID[] __asm__("s_09604c50");
extern const char nameMme[] __asm__("s_09604c7c");
extern const char sqlClearDeleted[] __asm__("s_09604188");
extern const char sqlClearCopied[] __asm__("s_096041b0");
extern const char sqlCopyDeleted[] __asm__("s_096041a0");
extern const char sqlFolderID[] __asm__("s_09604c80");
extern const char sEnabled[] __asm__("s_09604c90");

CMediaDMSFacade *openDMSFacade(const CHBString &name) __asm__("FUN_08f5b488");
void *clearMemory(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");

void CPMMEMediaRecorderDMS::setEnabled(int enabled)
{
    CHBTrace trace(&traceEnable);
    if (enabled) {
        trace.info(sEnable);
        CHBVariant64 mediumID(m_presCtrl->mediumID());
        if (trace.isEnabled(64))
            trace.debug(sMediumID, m_presCtrl->mediumID());
        if (!m_dmsFacade) {
            m_dmsFacade = openDMSFacade(CHBString(nameMme));
            if (m_dmsFacade) {
                m_dmsFacade->execute((CMediaDMSListener *)this, CHBString(sqlClearDeleted), 0, 0, 1);
                m_dmsFacade->execute((CMediaDMSListener *)this, CHBString(sqlClearCopied), 0, 0, 1);
                m_dmsFacade->execute((CMediaDMSListener *)this, CHBString(sqlCopyDeleted), 0, &mediumID, 1);
                requestMediumEntries();
            }
        }
        if (m_dmsFacade)
            m_folderQuery = m_dmsFacade->selectQuery((CMediaDMSListener *)this, CHBString(sqlFolderID), 0, -1, 0, 0,
                                                     &mediumID, -1);
        CRecorderFolderList &folders = m_folders;
        SRecorderFolder folder;
        clearMemory(&folder, 0, sizeof(folder));
        folders.resize(0, folder);
        trace.info(sEnabled);
    }
}
