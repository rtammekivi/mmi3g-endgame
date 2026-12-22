/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZWorkerThread.h"

void *CHBEZWorkerThread::allocate(int size)
{
    return m_memory.allocate(size);
}

void CHBEZWorkerThread::release(void *address)
{
    m_memory.release(address);
}
