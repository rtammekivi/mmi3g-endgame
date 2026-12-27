#include <pthread.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/oswrapper/CHBThread.hpp"

static bool sTLSKeyInitialized = false;
static pthread_key_t sKey;

CHBThread* CHBThread::getCurrentThread()
{
    return sTLSKeyInitialized ? static_cast<CHBThread*>(pthread_getspecific(sKey)) : 0;
}

CHBThreadLocalStorage::TLSEntry* CHBThread::getTLSEntry(Int32 idx)
{
    CHBThreadLocalStorage::TLSEntry* p = 0;
    CHBThread* pCurrent = static_cast<CHBThread*>(pthread_getspecific(sKey));
#line 253
    HB_CHEAP_ASSERT(idx >= 0 && idx < CHBThreadLocalStorage::sNumKeys && pCurrent != 0)
    {
        p = pCurrent->mTLS + idx;
    }
    return p;
}
