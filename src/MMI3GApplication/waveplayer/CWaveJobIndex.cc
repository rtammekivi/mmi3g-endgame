/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGWavePlayerDevImpl.h"

SWaveJobIndex &SWaveJobIndex::operator=(const SWaveJobIndex &other)
{
    if (this != &other) {
        m_threadId = other.m_threadId;
        m_index = other.m_index;
    }
    return *this;
}
