/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d078cc __asm__("d_09d078cc");
extern const CHBTraceInfo d_09d078e4 __asm__("d_09d078e4");
extern const char s_0970cf6c[] __asm__("s_0970cf6c");
extern const char s_0970cf90[] __asm__("s_0970cf90");
extern const char s_0970cfb0[] __asm__("s_0970cfb0");
extern const char s_0970cfe0[] __asm__("s_0970cfe0");
extern const char s_0970d008[] __asm__("s_0970d008");
extern const char s_0970d05c[] __asm__("s_0970d05c");

void CPhonebookDeviceClient::onAvailabilityUpdate(const int &availability, const int &validity)
{
    CHBTrace trace(&d_09d078cc);
    if (validity == PHONEBOOK_DATA_VALID && (availability == PHONEBOOK_CACHE_AVAILABLE || availability == PHONEBOOK_AVAILABLE)) {
        if (m_ctrl->getFSM().m_status.m_disconnecting) {
            trace.info(s_0970cf6c);
        } else {
            trace.info(s_0970cf90);
            if (!m_ctrl->getClient()) {
                m_ctrl->setClientBase(this);
                if (availability == PHONEBOOK_CACHE_AVAILABLE)
                    m_ctrl->getFSM().connect();
                else
                    m_ctrl->getFSM().fullConnect();
            } else if (m_ctrl->getClient() != this) {
                trace.error(s_0970cfb0);
            } else {
                if (availability == PHONEBOOK_CACHE_AVAILABLE)
                    m_ctrl->getFSM().connect();
                else
                    m_ctrl->getFSM().fullConnect();
            }
        }
    } else {
        trace.info(s_0970cfe0);
        if (m_ctrl->getClient() == this)
            m_ctrl->getFSM().disconnect();
        else if (m_ctrl->getClient())
            trace.warning(s_0970d008);
    }
}

void CPhonebookDeviceClient::responseAuthenticate(const TelPhonebookStorage &storage, const int &result)
{
    CHBTrace trace(&d_09d078e4);
    trace.info(s_0970d05c, storage, result);
    int response;
    switch (result) {
    default:
        response = PBRESPONSE_ERROR;
        break;
    case PBRES_OK:
        response = PBRESPONSE_OK;
        break;
    case PBRES_AUTH_FAILED:
        response = PBRESPONSE_AUTH_FAILED;
        break;
    }
    m_ctrl->responseAuthenticate(storage, response);
}
