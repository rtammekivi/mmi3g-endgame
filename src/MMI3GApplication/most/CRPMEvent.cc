/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV9CRPMEvent=0x099853bc _ZN9CRPMEventC2Ev=0x0904cd4c _ZN9CRPMEventC1Ev=0x0904cd9c _ZN9CRPMEventC1ERKS_=0x0904ce7c */
#include "CRPMEvent.h"

extern const CHBTraceInfo eventInfo __asm__("d_09d7dbb8");
extern const char eventFile[] __asm__("d_099853d0");
extern unsigned long long eventSequence __asm__("d_09a5cc60");

unsigned long long CRPMEvent::nextSequence()
{
    return eventSequence;
}

CRPMEvent::CRPMEvent()
    : m_priority(0), m_application(0), m_jobId(0), m_type(0), m_sequence(nextSequence())
{
    eventSequence++;
}

int CRPMEvent::priority() const
{
    return m_priority;
}

unsigned short CRPMEvent::application() const
{
    return m_application;
}

int CRPMEvent::jobId() const
{
    return m_jobId;
}

int CRPMEvent::type() const
{
    return m_type;
}

CRPMEvent::CRPMEvent(const CRPMEvent &other)
    : m_priority(other.priority()), m_application(other.application()), m_jobId(other.jobId()), m_type(other.type()), m_sequence(nextSequence())
{
    eventSequence++;
}

void CRPMEvent::setApplication(unsigned short application)
{
    m_application = application;
}

unsigned long long CRPMEvent::sequence() const
{
    return m_sequence;
}

void CRPMEvent::setPriority(int priority)
{
    m_priority = priority;
}

void CRPMEvent::setJobId(int id)
{
    m_jobId = id;
}

void CRPMEvent::setType(int type)
{
    m_type = type;
}

int CRPMEventCompare::operator()(CRPMEvent *const &left, CRPMEvent *const &right) const
{
    CHBTrace trace(&eventInfo);
    int result = 0;
    if (left->priority() < right->priority())
        result = 1;
    else if (right->priority() < left->priority())
        result = -1;
    else if (left->sequence() > right->sequence())
        result = -1;
    else if (left->sequence() < right->sequence())
        result = 1;
    if (left != right)
        if (!result)
            hbAssertFailed(168, eventFile);
    return result;
}
