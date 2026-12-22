/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memset=0x0804b7cc _ZTV11CGrmMostMsg=0x0941bf3c _ZN11CGrmMostMsgC1EPKc=0x082071b8 _ZN14CMostMsgBufferC1EPci=0x08e9e928 _ZN14CMostMsgStreamC1EP14CMostMsgBuffer=0x08207168 */
#include "CGrmMostMsg.h"
#include "navTrace.h"

extern "C" void *memset(void *data, int value, unsigned size);

extern char messageInfo[] __asm__("d_09b9e6cc");
extern char messageQueue[] __asm__("d_09b9e6dc");
extern char messageError[] __asm__("d_09b9e6ec");
extern const char s_sendError[] __asm__("s_0941bf6c");
extern const char s_unknownType[] __asm__("s_0941bfc0");
extern const char s_empty[] __asm__("s_0941bff8");
extern const char s_vicinity[] __asm__("s_0941c030");
extern const char s_callback[] __asm__("s_0941c06c");
extern const char s_queue[] __asm__("s_0941c0c8");

CGrmCommunication *grmCommunication() __asm__("FUN_08208448");

static inline void *clear(void *data, unsigned size)
{
    return memset(data, 0, size);
}

CGrmMostMsg::CGrmMostMsg(const char *name)
    : m_count(0), m_isWritable(1), m_buffer(m_data, eData), m_stream(&m_buffer), m_name(name), m_orderNumber(0),
      m_orderType(0), m_sender(), m_callback(0), m_60(0), m_resultOption(0)
{
    m_stream.clear();
    clear(&m_sender, sizeof m_sender);
}

int CGrmMostMsg::resultType(int orderType) const
{
    int result;
    switch (orderType) {
    case CGrmCommunication::GetRouteSectionsStart:
        result = 114;
        break;
    case CGrmCommunication::ReorderTripDefinitionStart:
        result = 116;
        break;
    case CGrmCommunication::GetSegmentsStart:
        result = 115;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

void CGrmMostMsg::sendError()
{
    navTrace(messageError, s_sendError, m_name, m_orderNumber, m_orderType, m_resultOption);
    if (m_orderType == CGrmCommunication::VicinityDescriptionStart) {
        SGrmQueueHeader header;
        clear(&header, sizeof header);
        header.m_orderNumber = m_orderNumber;
        header.m_orderType = CGrmCommunication::VicinityDescriptionResult;
        header.m_result = -1;
        header.m_sender = m_sender;
        grmCommunication()->sendToQueue(&header);
    } else {
        SGrmResult result;
        clear(&result, sizeof result);
        result.m_orderNumber = m_orderNumber;
        result.m_orderType = m_orderType;
        result.m_result = -1;
        switch (result.m_orderType) {
        case CGrmCommunication::GetRouteSectionsStart:
            result.m_orderType = CGrmCommunication::GetRouteSectionsResult;
            result.m_sender = m_sender;
            break;
        case CGrmCommunication::GetSegmentsStart:
            result.m_orderType = CGrmCommunication::GetSegmentsResult;
            result.m_sender = m_sender;
            break;
        case CGrmCommunication::ReorderTripDefinitionStart:
            result.m_orderType = CGrmCommunication::ReorderTripDefinitionResult;
            result.m_sender = m_sender;
            break;
        default:
            navTrace(messageError, s_unknownType, m_name, result.m_orderType);
            result.m_orderType = 0;
            result.m_result = -2;
            break;
        }
        grmCommunication()->sendToQueue(&result);
    }
}

void CGrmMostMsg::send()
{
    if (!m_stream.size()) {
        navTrace(messageError, s_empty, m_name, m_stream.size());
        sendError();
    } else if (m_orderType == CGrmCommunication::VicinityDescriptionStart) {
        navTrace(messageInfo, s_vicinity, m_name, m_stream.size());
        const SGrmQueueHeader *header = (const SGrmQueueHeader *)m_data;
        grmCommunication()->sendToQueue(header);
    } else if (m_callback) {
        int result = m_callback(&m_sender, m_data, m_stream.size());
        navTrace(messageInfo, s_callback, m_name, m_stream.size(), m_count, m_resultOption, result);
    } else {
        navTrace(messageQueue, s_queue, m_name, m_stream.size(), m_count, m_resultOption);
        int type = resultType(m_orderType);
        if (type)
            grmCommunication()->sendBuffer(m_orderNumber, type, &m_sender, m_data, m_stream.size());
    }
}
