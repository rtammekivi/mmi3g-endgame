#include "framework/core/oswrapper/CHBThread.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"

TRACE_SCOPE_DEF(framework_core_oswrapper_CHBThread_runThreadProc);

CHBThreadLocalStorage* CHBThreadLocalStorage::spHead = 0;
CHBThreadLocalStorage* CHBThreadLocalStorage::spTail = 0;
Int32 CHBThreadLocalStorage::sNumKeys = 0;
bool CHBThreadLocalStorage::sClosed = false;

CHBThreadParam const CHBThread::sInvalidThreadParam(
    HBOSTypes::noThreadContextID, 0, -1, 0, HBOSTypes::noThreadContextID, HBOSTypes::noComponentIndex);

CHBThreadLocalStorage::CHBThreadLocalStorage()
    : mpPrev(0), mpNext(0), mIdx(-1)
{
    if (!sClosed)
    {
        mIdx = sNumKeys++;
        mpPrev = spTail;
        if (spHead == 0)
        {
            spHead = this;
        }
        if (spTail != 0)
        {
            spTail->mpNext = this;
        }
        spTail = this;
    }
}

CHBThreadLocalStorage::~CHBThreadLocalStorage()
{
    if (mIdx >= 0)
    {
        if (mpPrev != 0)
        {
            mpPrev->mpNext = mpNext;
        }
        else
        {
            spHead = mpNext;
        }
        if (mpNext != 0)
        {
            mpNext->mpPrev = mpPrev;
        }
        else
        {
            spTail = mpPrev;
        }
    }
    mpNext = 0;
    mpPrev = 0;
}

void CHBThreadLocalStorage::initialize(TLSEntry&)
{
}

void CHBThreadLocalStorage::destroy(TLSEntry&)
{
}

HBOSTypes::ThreadContextID const CHBThread::currentContextID()
{
    HBOSTypes::ThreadContextID result = HBOSTypes::noThreadContextID;
    CHBThread* pThread = getCurrentThread();
    if (pThread != 0)
    {
        result = pThread->getContextIndex();
    }
    return result;
}
