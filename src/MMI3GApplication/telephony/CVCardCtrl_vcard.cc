/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListIiEaSERKS0_=0x0832d5f8 _ZN9CHBStringC1EPKc=0x08078040 */

#include "CVCardCtrl.h"

extern const CHBTraceInfo d_09d075f0 __asm__("d_09d075f0");
extern const CHBTraceInfo d_09d075cc __asm__("d_09d075cc");
extern const CHBTraceInfo d_09d075d8 __asm__("d_09d075d8");
extern const CHBTraceInfo d_09d075e4 __asm__("d_09d075e4");
extern const char s_0970a62c[] __asm__("s_0970a62c");
extern const char s_0970a630[] __asm__("s_0970a630");
extern const char s_0970a55c[] __asm__("s_0970a55c");
extern const char s_0970a56c[] __asm__("s_0970a56c");
extern const char s_0970a584[] __asm__("s_0970a584");
extern const char s_0970a598[] __asm__("s_0970a598");
extern const char s_0970a5ac[] __asm__("s_0970a5ac");
extern const char s_0970a5c4[] __asm__("s_0970a5c4");
extern const char s_0970a5e0[] __asm__("s_0970a5e0");

void CVCardCtrl::requestSendVCards(const CTelIntList &ids, const CHBString &address)
{
    CHBTrace trace(&d_09d075f0);
    m_state = VCARD_OK;
    if (address == CHBString(s_0970a62c))
        m_address = getContext()->getOwnAddress();
    else
        m_address = address;
    m_ids = ids;
    if (trace.isEnabled(64))
        trace.debug(s_0970a630, m_address.c_str());
    connectService(m_address, BT_SERVICE_OPP);
}

void CVCardCtrl::responseSendVCard(const int &result)
{
    CHBTrace trace(&d_09d075cc);
    switch (result) {
    case SENDVCARD_OK:
        m_state = VCARD_OK;
        trace.info(s_0970a55c);
        break;
    case SENDVCARD_INCOMPLETE:
        m_state = VCARD_INCOMPLETE;
        trace.info(s_0970a56c);
        break;
    case SENDVCARD_ABORT:
        m_state = VCARD_ABORT;
        trace.info(s_0970a584);
        break;
    case SENDVCARD_TIMEOUT:
        m_state = VCARD_TIMEOUT;
        trace.info(s_0970a598);
        break;
    default:
        m_state = VCARD_ERROR;
        trace.info(s_0970a5ac, result);
        break;
    }
    disconnectService(m_address, BT_SERVICE_OPP);
}

void CVCardCtrl::informationVCardsImportCompleted(const int &result)
{
    CHBTrace trace(&d_09d075d8);
    trace.info(s_0970a5c4, result);
    switch (result) {
    case IMPORTRESULT_OK:
        m_state = VCARD_OK;
        break;
    case IMPORTRESULT_ABORT:
        m_state = VCARD_ABORT;
        break;
    case IMPORTRESULT_INCOMPLETE:
        m_state = VCARD_INCOMPLETE;
        break;
    default:
        m_state = VCARD_ERROR;
        break;
    }
    disconnect();
}

void CVCardCtrl::responseGetAvailableStorage(const int &result, int device)
{
    CHBTrace trace(&d_09d075e4);
    trace.info(s_0970a5e0, device, result);
    if (result == 0) {
        sendAvailableStorage(device, m_state);
    } else {
        m_state = VCARD_ERROR;
        sendAvailableStorage(device, m_state);
    }
}
