/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN23CPhonebookDeleteRequestC1Ev=0x09221914 */

#include "CPhonebookDownloadCtrl.h"

extern const CHBTraceInfo d_09d07794 __asm__("d_09d07794");
extern const CHBTraceInfo d_09d07728 __asm__("d_09d07728");
extern const CHBTraceInfo d_09d0771c __asm__("d_09d0771c");
extern const char s_0970b6d4[] __asm__("s_0970b6d4");
extern const char s_0970b720[] __asm__("s_0970b720");
extern const char s_0970b744[] __asm__("s_0970b744");
extern const char s_0970b76c[] __asm__("s_0970b76c");

void CPhonebookDownloadCtrlActionHandlerImpl::deleteStorage(const TelPhonebookStorage &storage, const int &deviceId, const int &type)
{
    CHBTrace trace(&d_09d07794);
    if (m_ctrl->getClient()) {
        if (type == 0)
            m_ctrl->getClient()->requestDeleteStorage(storage, deviceId);
        else
            m_ctrl->getClient()->requestDelete(type, deviceId, 2);
    } else {
        trace.error(s_0970b6d4);
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::postponeDelete(const TelPhonebookStorage &storage, const int &deviceId, const int &type)
{
    CHBTrace trace(&d_09d07728);
    trace.info(s_0970b720);
    if (m_ctrl->getFSM().getDeleteRequest().m_pending) {
        trace.info(s_0970b744);
        m_ctrl->getPhone()->m_callHistory.responseDeleteStorage(PBRESPONSE_ERROR);
    } else {
        CPhonebookDeleteRequest request;
        request.m_pending = 1;
        request.m_type = type;
        request.m_storage = storage;
        request.m_deviceId = deviceId;
        m_ctrl->getFSM().getDeleteRequest() = request;
    }
}

void CPhonebookDownloadCtrlActionHandlerImpl::checkDelete()
{
    CHBTrace trace(&d_09d0771c);
    CPhonebookDeleteRequest &pending = m_ctrl->getFSM().getDeleteRequest();
    if (pending.m_pending) {
        trace.info(s_0970b76c);
        CPhonebookDeleteRequest request;
        deleteStorage(pending.m_storage, pending.m_deviceId, pending.m_type);
        request.reset();
        m_ctrl->getFSM().getDeleteRequest() = request;
    }
}
