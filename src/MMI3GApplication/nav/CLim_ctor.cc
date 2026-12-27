/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: _ZN4CLimC1Ev=0x08efa114 _ZN12CLimJobTableC1Ev=0x08f04fbc _ZN10CLimFilterC1Ev=0x08efe268 _ZN10CLwtSenderC1Et=0x08efc730 */
#include "CLim.h"

CLim::CLim()
    : m_isMost(0), m_sender(laneConfig.m_blockSize), m_reader(0), m_writer(0), m_isStarting(1), m_isReady(0),
      m_isConnected(0), m_isWaiting(0), m_hasRequest(0), m_isMediumNeeded(0)
{
    for (unsigned short i = 0; i < sizeof(m_functions) / sizeof(m_functions[0]); i++)
        m_functions[i] = 0;
    m_requestQueue = 0;
    m_resultQueue = 0;
}
