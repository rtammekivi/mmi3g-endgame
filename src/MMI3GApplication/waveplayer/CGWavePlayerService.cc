/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGWavePlayerServiceC1EP19CGWavePlayerDevImpli=0x0854abe4 _ZTV19CGWavePlayerService=0x09555788 _ZN17CMOSTEventHandlerC2Ev=0x08182f60 _ZN15CMOSTEventQueueC1Ei=0x0854b2bc _ZN15CFunctionIdListC1Ei=0x0806b5d4 */
#include "CGWavePlayerDevImpl.h"

enum {
    FUNCTION_SRC_ACTIVITY = 0x103,
    FUNCTION_SRC_ROUTING = 0x107,
    FUNCTION_SYN_DATA_INFO = 0x116,
    FUNCTION_WAVE_SETUP = 0x200,
    FUNCTION_WAVE_PLAY = 0x201,
    FUNCTION_WAVE_SYNTHESIZER = 0x202
};

CGWavePlayerService::CGWavePlayerService(CGWavePlayerDevImpl *owner, int queueSize)
    : m_owner(owner), m_queue(queueSize), m_functionIds(6)
{
    m_queue.setOwner(owner);
    m_functionIds.append(FUNCTION_SRC_ACTIVITY);
    m_functionIds.append(FUNCTION_SRC_ROUTING);
    m_functionIds.append(FUNCTION_SYN_DATA_INFO);
    m_functionIds.append(FUNCTION_WAVE_SETUP);
    m_functionIds.append(FUNCTION_WAVE_PLAY);
    m_functionIds.append(FUNCTION_WAVE_SYNTHESIZER);
}
