/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN18CSyncSourceRequestC1Eihhih9CHBString=0x081c8428 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CSSDevImpl.h"

extern const char disConnectText[] __asm__("s_0940e0d0");
extern const char disConnectUnknown[] __asm__("s_0940e110");
extern const char deAllocateText[] __asm__("s_0940e14c");
extern const char deAllocateUnknown[] __asm__("s_0940e188");
extern const char allocateText[] __asm__("s_0940e2d8");
extern const char allocateNotPrepared[] __asm__("s_0940e314");
extern const char allocateUnknown[] __asm__("s_0940e348");
extern const char connectText[] __asm__("s_0940e380");
extern const char connectNotPrepared[] __asm__("s_0940e3bc");
extern const char connectUnknown[] __asm__("s_0940e3f4");

void CSSDevImpl::disConnect(int function, int sender, unsigned char source, int net, unsigned char subNet)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(disConnectText, source, net, subNet);
    if (m_mode != MODE_ALLOCATE) {
        m_mode = MODE_CONNECT;
        if (m_request.m_sender != -1) {
            sendErr(function, sender, ERROR_PENDING);
        } else {
            int index = m_sources.indexOf(source);
            if (index != -1) {
                CHBString handle = sourceHandle(m_sources.valueAt(index).m_name, net);
                m_proxy->disconnect(m_client, handle);
                m_request = CSyncSourceRequest(function, net, subNet, sender, source, handle);
            } else {
                trace.warning(disConnectUnknown, source);
                CHBMemoryStream info;
                info << (unsigned char)1;
                info << (unsigned char)source;
                sendErrWithInfo(function, sender, ERROR_INVALID_PARAMETER, info);
            }
        }
    } else {
        sendErr(function, sender, ERROR_WRONG_MODE);
    }
}

void CSSDevImpl::deAllocate(int function, int sender, unsigned char source, int net, unsigned char subNet)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(deAllocateText, source, net, subNet);
    if (m_mode != MODE_CONNECT) {
        m_mode = MODE_ALLOCATE;
        if (m_request.m_sender != -1) {
            sendErr(function, sender, ERROR_PENDING);
        } else {
            int index = m_sources.indexOf(source);
            if (index != -1) {
                CHBString handle = sourceHandle(m_sources.valueAt(index).m_name, net);
                m_proxy->disconnect(m_client, handle);
                m_request = CSyncSourceRequest(function, net, subNet, sender, source, handle);
            } else {
                trace.warning(deAllocateUnknown, source);
                CHBMemoryStream info;
                info << (unsigned char)1;
                info << (unsigned char)source;
                sendErrWithInfo(function, sender, ERROR_INVALID_PARAMETER, info);
            }
        }
    } else {
        sendErr(function, sender, ERROR_WRONG_MODE);
    }
}

void CSSDevImpl::allocate(int function, int sender, unsigned char source, int net, unsigned char subNet)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(allocateText, source, net, subNet);
    if (m_mode != MODE_CONNECT) {
        m_mode = MODE_ALLOCATE;
        if (m_request.m_sender != -1) {
            sendErr(function, sender, ERROR_PENDING);
        } else {
            int index = m_sources.indexOf(source);
            if (index != -1) {
                if (isAllocated(source) || prepareAllocate(source)) {
                    CHBMemoryStream channels;
                    CHBString handle = sourceHandle(m_sources.valueAt(index).m_name, net);
                    CHBMemoryStream device;
                    device << m_fblock->block();
                    device << m_fblock->instance();
                    m_proxy->connect(m_client, handle, channels, device);
                    m_request = CSyncSourceRequest(function, net, subNet, sender, source, handle);
                } else {
                    trace.warning(allocateNotPrepared);
                    sendErr(function, sender, ERROR_NOT_PREPARED);
                }
            } else {
                trace.warning(allocateUnknown, source);
                CHBMemoryStream info;
                info << (unsigned char)1;
                info << (unsigned char)source;
                sendErrWithInfo(function, sender, ERROR_INVALID_PARAMETER, info);
            }
        }
    } else {
        sendErr(function, sender, ERROR_WRONG_MODE);
    }
}

void CSSDevImpl::connect(int function, int sender, unsigned char source, int net, unsigned char subNet, const CHBMemoryStream &channels)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(connectText, source, net, subNet);
    if (m_mode != MODE_ALLOCATE) {
        m_mode = MODE_CONNECT;
        if (m_request.m_sender != -1) {
            sendErr(function, sender, ERROR_PENDING);
        } else {
            int index = m_sources.indexOf(source);
            if (index != -1) {
                if (isAllocated(source) || prepareConnect(source)) {
                    m_channels.insert(source, channels);
                    CHBString handle = sourceHandle(m_sources.valueAt(index).m_name, net);
                    CHBMemoryStream device;
                    device << m_fblock->block();
                    device << m_fblock->instance();
                    m_proxy->connect(m_client, handle, channels, device);
                    m_request = CSyncSourceRequest(function, net, subNet, sender, source, handle);
                } else {
                    trace.warning(connectNotPrepared);
                    sendErr(function, sender, ERROR_NOT_PREPARED);
                }
            } else {
                trace.warning(connectUnknown, source);
                CHBMemoryStream info;
                info << (unsigned char)1;
                info << (unsigned char)source;
                sendErrWithInfo(function, sender, ERROR_INVALID_PARAMETER, info);
            }
        }
    } else {
        sendErr(function, sender, ERROR_WRONG_MODE);
    }
}
