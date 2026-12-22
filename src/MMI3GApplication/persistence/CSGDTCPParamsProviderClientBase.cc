/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSGPersistencyMessages.h"

extern const char sSourceFile[] __asm__("s_0954f760");

void CSGDTCPParamsProviderClientBase::handleEvent(const CHBClientEvent &event)
{
    if (!m_proxy) {
        hbAssertFailed(141, sSourceFile);
    } else {
        unsigned type = event.m_type;
        unsigned id = event.m_id;
        m_sequence = event.m_sequence;
        switch (type) {
        case CHBProxyMessage::RequestRejected:
        case CHBProxyMessage::RequestCancelled:
            switch (id) {
            case 1:
                errorGetParams(type);
                break;
            case 0:
                errorStoreParams(type);
                break;
            case 2:
                errorClearParams(type);
                break;
            }
            break;
        case CHBProxyMessage::Response:
        case CHBProxyMessage::RequestError:
            switch (id) {
            case 0x80000001:
                if (type == CHBProxyMessage::Response) {
                    int certificateState = m_proxy->m_certificateState;
                    const CHBByteStream &certificate = m_proxy->m_certificate;
                    int hasCertificate = 0;
                    if (certificateState == 2)
                        hasCertificate = 1;
                    int keyState = m_proxy->m_keyState;
                    const CHBByteStream &key = m_proxy->m_key;
                    int hasKey = 0;
                    if (hasCertificate) {
                        if (keyState == 2)
                            hasKey = 1;
                    }
                    int constantsState = m_proxy->m_constantsState;
                    const CHBByteStream &constants = m_proxy->m_constants;
                    if (hasKey) {
                        if (constantsState == 2) {
                            responseGetParams(certificate, key, constants);
                            return;
                        }
                    }
                }
                break;
            case 0x80000000:
                if (type == CHBProxyMessage::Response) {
                    int state = m_proxy->m_resultState;
                    const int &result = m_proxy->m_result;
                    if (state == 2) {
                        responseStoreParams(result);
                        return;
                    }
                }
                break;
            }
            unexpectedMessage(id);
            break;
        }
    }
}
