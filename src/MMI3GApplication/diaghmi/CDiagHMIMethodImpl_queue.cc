/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN12SMethodQueueC1ERKiRK13CRequestQueue=0x088c83bc */
#include "CDiagHMIMethodImpl.h"

SMethodQueue::SMethodQueue(const int &method, const CRequestQueue &queue) : m_method(method), m_queue(queue)
{
}

SMethodQueue &SMethodQueue::operator=(const SMethodQueue &other)
{
    if (this != &other) {
        m_method = other.m_method;
        m_queue = other.m_queue;
    }
    return *this;
}

void CRequestQueue::append(CRequest *request)
{
    if (!request && !hbCheckFailed(1, 190))
        return;
    if (m_count == 0) {
        m_head = request;
        m_tail = request;
    } else {
        m_tail->setNext(request);
        m_tail = request;
    }
    m_count++;
    if (!m_tail->next())
        m_tail->next();
    else
        hbCheckFailed(1, 207);
    m_tail->setNext((CRequest *)-1);
}
