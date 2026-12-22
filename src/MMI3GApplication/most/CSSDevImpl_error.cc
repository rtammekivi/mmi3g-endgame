/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSSDevImpl.h"

extern const char sendErrWithInfoText[] __asm__("s_0940dd64");
extern const char noNodeDelayText[] __asm__("s_0940dd84");

void CSSDevImpl::sendErrWithInfo(int function, int sender, unsigned char code, const CHBMemoryStream &info)
{
    CHBTrace trace(&syncSourceTrace);
    trace.info(sendErrWithInfoText);
    CSyncMostProperty *property;
    switch (function) {
    case SYNC_ALLOCATE:
        property = (CSyncMostProperty *)m_fblock->m_allocate;
        break;
    case SYNC_DEALLOCATE:
        property = (CSyncMostProperty *)m_fblock->m_deAllocate;
        break;
    case SYNC_CONNECT:
        property = (CSyncMostProperty *)m_fblock->m_connect;
        break;
    case SYNC_DISCONNECT:
        property = (CSyncMostProperty *)m_fblock->m_disConnect;
        break;
    case SYNC_EXT_ALLOCATE:
        property = (CSyncMostProperty *)m_fblock->m_extAllocate;
        break;
    case SYNC_EXT_DEALLOCATE:
        property = (CSyncMostProperty *)m_fblock->m_extDeAllocate;
        break;
    case SYNC_EXT_CONNECT:
        property = (CSyncMostProperty *)m_fblock->m_extConnect;
        break;
    case SYNC_EXT_DISCONNECT:
        property = (CSyncMostProperty *)m_fblock->m_extDisConnect;
        break;
    default:
        property = 0;
        break;
    }
    if (property) {
        property->setErrorCode(code);
        property->setErrorData(info);
        property->setTarget(sender);
        property->send();
    }
}

unsigned char CSSDevImpl::getCurrentNodeDelay()
{
    CHBTrace trace(&syncSourceTrace);
    const CSyncSourceNodeInfo &info = m_node->info();
    int state = info.m_state;
    unsigned char delay = info.m_delay;
    if (state != 2) {
        trace.warning(noNodeDelayText);
        delay = 0;
    }
    return delay;
}
