/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN17CHBRemoveRequestsD1Ev=0x08c59e88 _ZTV27CHBLogFuncRemoveDataChannel=0x09801c68 _ZN27CHBLogFuncRemoveDataChannel19readERRORACKMessageEP16CHBMessageStream=0x08c5a2cc _ZN27CHBLogFuncRemoveDataChannel20readRESULTACKMessageEP16CHBMessageStream=0x08c5a448 _ZN27CHBLogFuncRemoveDataChannelD0Ev=0x08c5a54c _ZN27CHBLogFuncRemoveDataChannelD1Ev=0x08c5a604 */
#include "CHBLogFuncRemoveDataChannel.h"
#include "CHBLogFuncConfigManager.h"
#include "CHBLogFuncMotherDataChannel.h"

void CHBLogFuncRemoveDataChannel::readERRORACKMessage(CHBMessageStream *stream)
{
    unsigned short senderHandle = 0xffff;
    CHBParaTag handle(0);
    if (!handle.read(stream, 0))
        return;
    senderHandle = handle.currentValue();
    CHBMethodSession *session = this->session(senderHandle);
    if (session) {
        stream->readByte(session->m_errorCode);
        session->m_errorInfo.clear();
        int size = stream->m_size - 3;
        if (size > 0) {
            unsigned char *data = new unsigned char[size];
            if (data) {
                int count = stream->read(data, size);
                if (count)
                    session->m_errorInfo.write(data, count);
                delete[] data;
            }
        }
        int index = m_requests.find(senderHandle);
        if (index >= 0) {
            CHBRemoveRequest *request = m_requests.at(index).m_request;
            if (request) {
                request->m_mother->sendChannelError(4, m_functionId, session->m_errorCode, session->m_errorInfo);
                m_requests.remove(senderHandle);
                delete request;
            }
        }
        removeSession(senderHandle);
    }
}

void CHBLogFuncRemoveDataChannel::readRESULTACKMessage(CHBMessageStream *stream)
{
    if (supports(SUPPORTS_RESULTACK)) {
        unsigned short senderHandle = 0xffff;
        CHBParaTag handle(0);
        if (!handle.read(stream, 0))
            return;
        senderHandle = handle.currentValue();
        if (session(senderHandle)) {
            int index = m_requests.find(senderHandle);
            if (index >= 0) {
                CHBRemoveRequest *request = m_requests.at(index).m_request;
                if (request) {
                    request->m_mother->removeChannel(request->m_functionId);
                    m_requests.remove(senderHandle);
                    delete request;
                }
            }
            removeSession(senderHandle);
        }
    }
}

CHBLogFuncRemoveDataChannel::~CHBLogFuncRemoveDataChannel()
{
    for (int i = m_requests.count() - 1; i >= 0; i--) {
        CHBRemoveRequest *request = m_requests.at(i).m_request;
        m_requests.removeAt(i);
        if (request)
            delete request;
    }
    CHBLogFuncConfigManager::instance()->release(m_config);
}

int CHBLogFuncRemoveDataChannel::start(CHBLogFuncMotherDataChannel *mother, unsigned short functionId)
{
    unsigned short senderHandle = createSession();
    CHBRemoveRequest *request = new CHBRemoveRequest;
    request->m_mother = mother;
    request->m_functionId = functionId;
    m_requests.insert(senderHandle, request);
    int result = setFunctionId(senderHandle, functionId);
    if (result) {
        result = selectResultParams(senderHandle);
        if (result)
            sendAck(senderHandle);
    }
    return result;
}
