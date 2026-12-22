/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN18CSyncSourceRequestC1Ev=0x081c83dc _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CSSDevImpl.h"

extern const char initText[] __asm__("s_0940e42c");
extern const char initStatusText[] __asm__("s_0940e44c");
extern const char initUnknownHandle[] __asm__("s_0940e484");
extern const char initUnexpected[] __asm__("s_0940e4d4");
extern const char deinitText[] __asm__("s_0940e500");
extern const char deinitUnknownHandle[] __asm__("s_0940e520");
extern const char deinitUnexpected[] __asm__("s_0940e570");

void CSSDevImpl::respSyncInitResp(const CHBString &handle, int request, const int &result, const CHBMemoryStream &channels, const CHBMemoryStream &status)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(initText);
    if (m_request.m_function) {
        if (handle == m_request.m_handle) {
            switch (result) {
            case 0:
                setAllocated(m_request.m_source, m_request.m_net, m_request.m_subNet, 1);
                switch (m_request.m_function) {
                case SYNC_ALLOCATE:
                    m_channels.insert(m_request.m_source, channels);
                    m_fblock->m_allocate.setSource(m_request.m_source);
                    m_fblock->m_allocate.setDelay(getCurrentNodeDelay());
                    m_fblock->m_allocate.setChannels(channels);
                    m_fblock->m_allocate.setTarget(m_request.m_sender);
                    m_fblock->m_allocate.send();
                    allocated(m_request.m_source, 1);
                    break;
                case SYNC_CONNECT:
                    m_fblock->m_connect.setSource(m_request.m_source);
                    m_fblock->m_connect.setDelay(getCurrentNodeDelay());
                    m_fblock->m_connect.setTarget(m_request.m_sender);
                    m_fblock->m_connect.send();
                    connected(m_request.m_source, 1);
                    break;
                case SYNC_EXT_ALLOCATE:
                    m_channels.insert(m_request.m_source, channels);
                    m_fblock->m_extAllocate.setSource(m_request.m_source);
                    m_fblock->m_extAllocate.setDelay(getCurrentNodeDelay());
                    m_fblock->m_extAllocate.setNet(m_request.m_net);
                    m_fblock->m_extAllocate.setSubNet(m_request.m_subNet);
                    m_fblock->m_extAllocate.setChannels(channels);
                    m_fblock->m_extAllocate.setTarget(m_request.m_sender);
                    m_fblock->m_extAllocate.send();
                    allocated(m_request.m_source, 1);
                    break;
                case SYNC_EXT_CONNECT:
                    m_fblock->m_extConnect.setSource(m_request.m_source);
                    m_fblock->m_extConnect.setDelay(getCurrentNodeDelay());
                    m_fblock->m_extConnect.setNet(m_request.m_net);
                    m_fblock->m_extConnect.setSubNet(m_request.m_subNet);
                    m_fblock->m_extConnect.setTarget(m_request.m_sender);
                    m_fblock->m_extConnect.send();
                    connected(m_request.m_source, 1);
                    break;
                }
                break;
            case 1:
            case 2: {
                if (status.size()) {
                    unsigned char code = *status.data();
                    trace.info(initStatusText, code);
                    if (code == 19) {
                        CHBMemoryStream info;
                        info << (unsigned char)m_request.m_source;
                        int index = m_sources.indexOf(m_request.m_source);
                        if (index != -1)
                            info << (unsigned char)m_sources.at(index).m_source.m_kind;
                        sendErrWithInfo(m_request.m_function, m_request.m_sender, ERROR_NO_CHANNELS, info);
                    } else {
                        sendErr(m_request.m_function, m_request.m_sender, ERROR_NOT_PREPARED);
                    }
                } else {
                    sendErr(m_request.m_function, m_request.m_sender, ERROR_NOT_PREPARED);
                }
                int isAllocate = m_request.m_function == SYNC_ALLOCATE;
                int isExtAllocate = m_request.m_function == SYNC_EXT_ALLOCATE;
                if (isAllocate | isExtAllocate)
                    allocated(m_request.m_source, 0);
                else
                    connected(m_request.m_source, 0);
                break;
            }
            }
        } else {
            trace.warning(initUnknownHandle, handle.c_str(), m_request.m_handle.c_str());
        }
        m_request = CSyncSourceRequest();
    } else {
        trace.warning(initUnexpected);
    }
}

void CSSDevImpl::respSyncDeinitRes(const CHBString &handle, const int &result)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(deinitText);
    if (m_request.m_function) {
        if (handle == m_request.m_handle) {
            switch (result) {
            case 0:
                m_channels.remove(m_request.m_source);
                setAllocated(m_request.m_source, m_request.m_net, m_request.m_subNet, 0);
                switch (m_request.m_function) {
                case SYNC_DEALLOCATE:
                    if (isAllocated(m_request.m_source) || prepareDeAllocate(m_request.m_source)) {
                        m_fblock->m_deAllocate.setSource(m_request.m_source);
                        m_fblock->m_deAllocate.setTarget(m_request.m_sender);
                        m_fblock->m_deAllocate.send();
                    } else {
                        sendErr(SYNC_DEALLOCATE, m_request.m_sender, ERROR_NOT_PREPARED);
                    }
                    break;
                case SYNC_DISCONNECT:
                    if (isAllocated(m_request.m_source) || prepareDisConnect(m_request.m_source)) {
                        m_fblock->m_disConnect.setSource(m_request.m_source);
                        m_fblock->m_disConnect.setTarget(m_request.m_sender);
                        m_fblock->m_disConnect.send();
                    } else {
                        sendErr(SYNC_DISCONNECT, m_request.m_sender, ERROR_NOT_PREPARED);
                    }
                    break;
                case SYNC_EXT_DEALLOCATE:
                    if (isAllocated(m_request.m_source) || prepareDeAllocate(m_request.m_source)) {
                        m_fblock->m_extDeAllocate.setSource(m_request.m_source);
                        m_fblock->m_extDeAllocate.setNet(m_request.m_net);
                        m_fblock->m_extDeAllocate.setSubNet(m_request.m_subNet);
                        m_fblock->m_extDeAllocate.setTarget(m_request.m_sender);
                        m_fblock->m_extDeAllocate.send();
                    } else {
                        sendErr(SYNC_EXT_DEALLOCATE, m_request.m_sender, ERROR_NOT_PREPARED);
                    }
                    break;
                case SYNC_EXT_DISCONNECT:
                    if (isAllocated(m_request.m_source) || prepareDisConnect(m_request.m_source)) {
                        m_fblock->m_extDisConnect.setSource(m_request.m_source);
                        m_fblock->m_extDisConnect.setNet(m_request.m_net);
                        m_fblock->m_extDisConnect.setSubNet(m_request.m_subNet);
                        m_fblock->m_extDisConnect.setTarget(m_request.m_sender);
                        m_fblock->m_extDisConnect.send();
                    } else {
                        sendErr(SYNC_EXT_DISCONNECT, m_request.m_sender, ERROR_NOT_PREPARED);
                    }
                    break;
                }
                break;
            case 1:
            case 2:
                sendErr(m_request.m_function, m_request.m_sender, ERROR_NOT_PREPARED);
                break;
            }
        } else {
            trace.warning(deinitUnknownHandle, handle.c_str(), m_request.m_handle.c_str());
        }
        m_request = CSyncSourceRequest();
    } else {
        trace.warning(deinitUnexpected);
    }
}
