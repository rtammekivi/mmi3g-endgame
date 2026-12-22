/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most -fno-omit-frame-pointer */
/* asmtree-syms: _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN15CHBLogFuncEventC1Ei=0x0808e734 _ZN15CHBLogFuncEventD1Ev=0x0808e7ba _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN10CHBParaTagC1Ei=0x0809cbd0 _ZN10CHBParaTagD1Ev=0x0809cfb4 _ZN10CHBParaTagC1EiPKv=0x0809cc98 _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 _ZN28CHBLogFuncMethodUnclassifiedD2Ev=0x08c64c44 _ZN27CHBLogFuncCreateDataChannel12createParamsEP16CHBMethodSession=0x08c6c2a4 _ZN27CHBLogFuncCreateDataChannel10initParamsEP16CHBMethodSession=0x08c6c35c _ZN27CHBLogFuncCreateDataChannel19readERRORACKMessageEP16CHBMessageStream=0x08c6ce94 _ZN27CHBLogFuncCreateDataChannel20readRESULTACKMessageEP16CHBMessageStream=0x08c6d068 */
#include "CHBLogFuncCreateDataChannel.h"
#include "CHBLogFuncMotherDataChannel.h"

extern const int functionIdRange __asm__("d_09a6b9f8");

enum {
    EVENT_ERRORACK = 0
};

void CHBLogFuncCreateDataChannel::createParams(CHBMethodSession *session)
{
    if (session) {
        CHBParaTag *mother = new CHBParaTag(0, &functionIdRange);
        session->m_params.append(mother);
        CHBParaTag *functionId = new CHBParaTag(0, &functionIdRange);
        session->m_params.append(functionId);
        session->m_resultParams.append(functionId);
        session->m_startResultParams.append(mother);
        session->m_startMask.resize(1, 0);
        session->m_resultMask.resize(1, 0);
    }
}

void CHBLogFuncCreateDataChannel::initParams(CHBMethodSession *session)
{
    if (session) {
        resetAckProtocols(session->m_senderHandle);
        session->m_params.at(0)->initialize();
        session->m_params.at(1)->initialize();
    }
}

void CHBLogFuncCreateDataChannel::readERRORACKMessage(CHBMessageStream *stream)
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
            CHBLogFuncMotherDataChannel *mother = m_requests.at(index).m_mother;
            if (mother) {
                mother->sendChannelError(4, m_functionId, session->m_errorCode, session->m_errorInfo);
                m_requests.remove(senderHandle);
            }
            removeSession(senderHandle);
        } else {
            CHBLogFuncEvent event(EVENT_ERRORACK);
            unsigned short device = this->device()->address();
            event.m_device = device;
            event.m_functionId = m_functionId;
            event.m_8 = -1;
            event.m_12 = -1;
            event.m_16 = senderHandle;
            notify(&event);
        }
    }
}

void CHBLogFuncCreateDataChannel::readRESULTACKMessage(CHBMessageStream *stream)
{
    int valid = 1;
    if (supports(SUPPORTS_RESULTACK)) {
        unsigned short senderHandle = 0xffff;
        CHBParaTag handle(0);
        if (!handle.read(stream, 0))
            return;
        senderHandle = handle.currentValue();
        CHBMethodSession *session = this->session(senderHandle);
        if (session) {
            int i = 0;
            int count = session->m_resultParams.count();
            for (; i < count;) {
                if (!session->m_resultParams.at(i)->validateStream(stream)) {
                    valid = 0;
                    sendErrorByte(OPTYPE_ERRORACK, ERROR_WRONG_PARAMETER, i + 1);
                }
                i++;
                if (i >= count)
                    break;
                if (!valid)
                    break;
            }
            stream->m_position = 0;
            if (valid) {
                handle.read(stream, 0);
                for (int i = 0; i < count; i++)
                    session->m_resultParams.at(i)->readFromStream(stream, 0);
            }
            unsigned short functionId = channelFunctionId(senderHandle);
            int index = m_requests.find(senderHandle);
            if (index >= 0) {
                CHBLogFuncMotherDataChannel *mother = m_requests.at(index).m_mother;
                if (mother) {
                    mother->addChannel(senderHandle, functionId);
                    m_requests.remove(senderHandle);
                }
            }
            removeSession(senderHandle);
        }
    }
}
