/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CTelPhoneIdentityC1ERKS_=0x087369f0 _ZN17CTelPhoneIdentityD1Ev=0x08736a18 */

#include "CTelephonyActionHandlerImpl.h"

extern const CHBTraceInfo d_09d073bc __asm__("d_09d073bc");
extern const CHBTraceInfo d_09d073b0 __asm__("d_09d073b0");
extern const CHBTraceInfo d_09d073a4 __asm__("d_09d073a4");

void CTelephonyActionHandlerImpl::setDefaultNetworkIdentifiers()
{
    CHBTrace trace(&d_09d073bc);
    if (m_phone->m_phoneFSM->getReportedDevice() != 6) {
        m_phone->m_phoneFSM->m_imsi = emptyCallString;
        m_phone->m_phoneFSM->m_simId = emptyCallString;
        m_phone->m_phoneFSM->m_meImei = emptyCallString;
        m_phone->m_phoneFSM->m_bdAddr = emptyCallString;
        CTelPhoneIdentity identity(m_phone->m_identity);
        identity.m_imsi = emptyCallString;
        identity.m_imsiValidity = 0;
        identity.m_simId = emptyCallString;
        identity.m_simIdValidity = 0;
        identity.m_meImei = emptyCallString;
        identity.m_meImeiValidity = 0;
        identity.m_bdAddr = emptyCallString;
        identity.m_bdAddrValidity = 0;
        m_phone->m_phoneFSM->m_defaultIdentifiers = 1;
        m_phone->updateIdentity(identity);
    }
}

void CTelephonyActionHandlerImpl::sendNetworkIdentifiersUpdate()
{
    CHBTrace trace(&d_09d073b0);
    CTelPhoneIdentity identity(m_phone->m_identity);
    if (m_phone->m_phoneFSM->m_imsi != emptyCallString) {
        identity.m_imsi = m_phone->m_phoneFSM->m_imsi;
        identity.m_imsiValidity = VALIDITY_VALID;
    }
    if (m_phone->m_phoneFSM->m_simId != emptyCallString) {
        identity.m_simId = m_phone->m_phoneFSM->m_simId;
        identity.m_simIdValidity = VALIDITY_VALID;
    }
    if (m_phone->m_phoneFSM->m_meImei != emptyCallString) {
        identity.m_meImei = m_phone->m_phoneFSM->m_meImei;
        identity.m_meImeiValidity = VALIDITY_VALID;
    }
    if (m_phone->getNadType() == NAD_NONE) {
        identity.m_imei = emptyCallString;
        identity.m_imeiValidity = VALIDITY_NOT_AVAILABLE;
    } else if (m_phone->m_phoneFSM->m_nadImei != emptyCallString) {
        identity.m_imei = m_phone->m_phoneFSM->m_nadImei;
        identity.m_imeiValidity = VALIDITY_VALID;
    }
    if (m_phone->m_phoneFSM->m_bdAddr != emptyCallString) {
        identity.m_bdAddr = m_phone->m_phoneFSM->m_bdAddr;
        identity.m_bdAddrValidity = VALIDITY_VALID;
    }
    m_phone->updateIdentity(identity);
    if (m_phone->m_phoneFSM->m_bdAddr != emptyCallString && m_phone->getDeviceInfo().m_type == DEVICE_HFP)
        m_phone->m_phonebookDownload.start();
}

void CTelephonyActionHandlerImpl::sendFinalNetworkIdentifiersUpdate()
{
    CHBTrace trace(&d_09d073a4);
    CTelPhoneIdentity identity(m_phone->m_identity);
    if (m_phone->m_phoneFSM->m_imsi != emptyCallString) {
        identity.m_imsi = m_phone->m_phoneFSM->m_imsi;
        identity.m_imsiValidity = VALIDITY_VALID;
    } else {
        identity.m_imsiValidity = VALIDITY_NOT_AVAILABLE;
    }
    if (m_phone->m_phoneFSM->m_simId != emptyCallString) {
        identity.m_simId = m_phone->m_phoneFSM->m_simId;
        identity.m_simIdValidity = VALIDITY_VALID;
    } else {
        identity.m_simIdValidity = VALIDITY_NOT_AVAILABLE;
    }
    if (m_phone->m_phoneFSM->m_meImei != emptyCallString) {
        identity.m_meImei = m_phone->m_phoneFSM->m_meImei;
        identity.m_meImeiValidity = VALIDITY_VALID;
    } else {
        identity.m_meImeiValidity = VALIDITY_NOT_AVAILABLE;
    }
    if (m_phone->getNadType() == NAD_NONE) {
        identity.m_imei = emptyCallString;
        identity.m_imeiValidity = VALIDITY_NOT_AVAILABLE;
    } else if (m_phone->m_phoneFSM->m_nadImei != emptyCallString) {
        identity.m_imei = m_phone->m_phoneFSM->m_nadImei;
        identity.m_imeiValidity = VALIDITY_VALID;
    } else {
        identity.m_imeiValidity = VALIDITY_NOT_AVAILABLE;
    }
    if (m_phone->m_phoneFSM->m_bdAddr != emptyCallString) {
        identity.m_bdAddr = m_phone->m_phoneFSM->m_bdAddr;
        identity.m_bdAddrValidity = VALIDITY_VALID;
    } else {
        identity.m_bdAddrValidity = VALIDITY_NOT_AVAILABLE;
    }
    m_phone->m_phoneFSM->setDefaultIdentifiers(0);
    m_phone->updateIdentity(identity);
}
