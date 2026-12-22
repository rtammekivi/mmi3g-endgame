/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fcheck-new */
/* asmtree-syms: _ZN10CHBVariantC1ERK14CHBVariantList=0x08328f10 _ZN10CHBVariantC1Ev=0x08328cc4 _ZN10CHBVariantD1Ev=0x08305d40 _ZN13CHBStringListC1Ei=0x0806c468 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN14CHBVariantListD1Ev=0x083288a0 _ZN21CHBVariantListBuilderC1Eii=0x08334270 _ZN21CHBVariantListBuilderD1Ev=0x083341c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CProfileManagerPresCtrl.h"

extern const CHBTraceInfo traceDeleteProfiles2 __asm__("d_09cffc10");
extern const CHBTraceInfo traceSimStorageViewChanged __asm__("d_09cffd84");
extern const CHBTraceInfo traceProcessDeviceConnected __asm__("d_09cffac0");
extern const char s_0968a480[];
extern const char s_0968b414[];
extern const char s_0968b420[];
extern const char s_0968b43c[];
extern const char s_0968a734[];
extern const char s_0968b470[];
extern const char s_0968b618[];
extern const char s_0968b644[];

extern const CProfileManagerPresCtrl::Callback reconnectDeviceCallback __asm__("d_0968b468");

void CProfileManagerPresCtrl::setPinFinished()
{
    finalizeSetPINresult(m_downloadError == 0);
}

void CProfileManagerPresCtrl::updateEntryCount(Callback next)
{
    if (m_afterTopDestSize)
        assertionFailed(2213, s_0968a480);
    m_afterTopDestSize = next;
    if (m_entryCountView != 0) {
        m_entryCountView->release();
        m_entryCountView = 0;
    }
    if (m_topDestCountView != 0) {
        m_topDestCountView->release();
        m_topDestCountView = 0;
    }
    if (m_entryCountView == 0 && m_dms != 0) {
        CHBStringList tables(1);
        tables.append(s_0968b414);
        m_entryCountView = m_dms->createView(this, s_0968b420, 0, -1, &tables, 0, 0, -1);
    }
}

void CProfileManagerPresCtrl::deleteProfiles2()
{
    CHBTrace trace(&traceDeleteProfiles2);
    if (m_profilesToDelete.indexOf(activeProfile()) != -1) {
        trace.info(s_0968b43c);
        setHomeProfile(0);
        if (m_profileId != 1 && m_profileId != 2) {
            m_openProfileDeleted = 0;
            m_previousProfileId = m_profileId;
            m_profileId = 2;
            m_handler->cmdSetView(2, 4);
        } else {
            m_openProfileDeleted = 1;
            afterDeleteProfilesView();
        }
    } else if (m_profilesToDelete.indexOf(homeProfile()) != -1) {
        m_previousProfileId = m_profileId;
        m_profileId = toProfileId(activeProfile());
        m_handler->cmdSetView(m_profileId, 4);
    } else {
        afterDeleteProfilesView();
    }
}

void CProfileManagerPresCtrl::createStorages()
{
    if (m_locStorageId == 0) {
        m_handler->cmdCreateLOCstorage();
    } else if (m_meStorageId == 0) {
        m_handler->cmdCreateMEstorage(m_meIdent);
    } else if (m_simStorageId == 0) {
        m_handler->cmdCreateSIMstorage(m_simIdent);
    } else {
        returnStorageIDsToPhone();
        if (m_downloadToProfile != 0) {
            m_downloadToProfile = 0;
            unsigned meStorageId = m_meStorageId;
            unsigned simStorageId = m_simStorageId;
            unsigned newStorageId = 0;
            if (m_oldMeStorageId != 0) {
                meStorageId = m_oldMeStorageId;
                newStorageId = m_meStorageId;
            } else if (m_oldSimStorageId != 0) {
                simStorageId = m_oldSimStorageId;
                newStorageId = m_simStorageId;
            }
            m_handler->cmdCreateProfile(m_profileId, m_previousName, m_locStorageId, meStorageId, simStorageId,
                                        newStorageId);
        } else {
            updateEntryCount(reconnectDeviceCallback);
        }
    }
}

void CProfileManagerPresCtrl::simStorageViewChanged()
{
    CHBTrace trace(&traceSimStorageViewChanged);
    m_oldSimStorageId = columnNumber(m_simStorageView, s_0968a734);
    m_simStorageView->release();
    m_simStorageView = 0;
    if (m_oldSimStorageId != 0 && trace.isEnabled(64))
        trace.debug(s_0968b470, m_simIdent.c_str());
    createStorages();
}

void CProfileManagerPresCtrl::processDeviceConnected(const CHBString &address, const CHBString &imsi,
                                                     const CHBString &name)
{
    CHBTrace trace(&traceProcessDeviceConnected);
    m_connectPending = 1;
    setConnected(1);
    setDownloadCount(0);
    m_meIdent = address;
    m_name = name;
    if (imsi.isEmpty()) {
        trace.info(s_0968b618);
        m_simIdent = address;
    } else {
        m_simIdent = imsi;
    }
    CHBVariantListBuilder builder(2, 1);
    CHBVariant value;
    value = m_meIdent;
    builder.add(value);
    value = m_simIdent;
    builder.add(value);
    CHBVariant arguments(builder.list());
    m_deviceView = m_dms->createView(this, s_0968b644, 0, -1, 0, 0, &arguments, -1);
}
