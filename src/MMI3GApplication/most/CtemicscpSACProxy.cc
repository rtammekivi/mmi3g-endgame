/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN21CtemicscpEventHandlerC2EPKc=0x08182f60 _ZN21CtemicscpEventHandlerD2Ev=0x08182f1c _ZN9CHBObjectC2Ev=0x08075388 _ZN9CHBObjectD2Ev=0x080753b4 _ZN17CInterfaceVersionD1Ev=0x08084da2 */
#include "CtemicscpSACProxy.h"

void CtemicscpSACProxy::handleMessage(const CtemicscpSACNotification &message)
{
    unsigned id = message.m_id;
    unsigned type = message.m_type;
    unsigned request = id;
    int valid = 0;
    switch (type) {
    case 0x202:
        valid = 1;
    case 0x203:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0xfffffffe:
                m_version = message.interfaceVersion();
                break;
            case 0xc0000000:
                m_text = message.m_text;
                break;
            }
        }
        break;
    case 0x200:
        valid = 1;
    case 0x201:
        setAttributeState(id, valid ? 2 : 1);
        if (valid) {
            switch (id) {
            case 0x80000000:
                m_result = message.m_result;
                break;
            case 0x80000001:
                m_sendResult = message.sendResult();
                m_data = message.m_data;
                m_sequence = message.sequence();
                break;
            case 0x80000002:
                m_result = message.m_result;
                break;
            }
        }
        break;
    case 0x204:
    case 0x205: {
        unsigned reply = sacReplyMap.m_ids[id];
        if (reply < 0xc0000000) {
            setAttributeState(reply, 1);
            request = reply;
        }
        break;
    }
    }
    dispatch(request, id, type, message.m_seq);
}
