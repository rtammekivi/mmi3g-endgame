#include "framework/core/itc/CHBEventQueue.hpp"

void CHBEventQueuePair::removeMatching(void const* pReceiver, HBEventFilter const& filter, void const* pArgument)
{
    mPosted.removeMatching(pReceiver, filter, pArgument);
    mPending.removeMatching(pReceiver, filter, pArgument);
}
