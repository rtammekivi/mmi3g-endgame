#include "framework/core/oswrapper/CHBCriticalSection.hpp"

CHBCriticalSection::CHBCriticalSection()
{
    pthread_mutex_init(&mMutex, 0);
}

CHBCriticalSection::~CHBCriticalSection()
{
    pthread_mutex_destroy(&mMutex);
}
