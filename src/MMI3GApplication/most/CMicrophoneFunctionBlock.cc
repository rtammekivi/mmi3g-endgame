/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN11CMostFblockC2Eh=0x08c6ed74 _ZN22CMicrophoneFunction113C1Ev=0x09003da8 _ZN22CMicrophoneFunctionc00C1Ev=0x09004030 _ZN22CMicrophoneFunctionc21C1Ev=0x090042ec _ZTV24CMicrophoneFunctionBlock=0x09976c54 _ZN24CMicrophoneFunctionBlockC1Eh=0x090047d8 */
#include "CMicrophoneFunctionBlock.h"

CMicrophoneFunctionBlock::CMicrophoneFunctionBlock(unsigned char id)
    : CMostFblock(id)
{
    registerProperties(id);
}

void CMicrophoneFunctionBlock::registerProperties(unsigned char)
{
    m_function113.setFblock(this);
    m_functionc00.setFblock(this);
    m_functionc21.setFblock(this);
    unsigned short functionId = 0;
    functionId = m_function113.functionId();
    if (m_properties.find(functionId) != -1)
        m_properties.remove(functionId);
    m_properties.insert(functionId, &m_function113);
    functionId = m_functionc00.functionId();
    if (m_properties.find(functionId) != -1)
        m_properties.remove(functionId);
    m_properties.insert(functionId, &m_functionc00);
    functionId = m_functionc21.functionId();
    if (m_properties.find(functionId) != -1)
        m_properties.remove(functionId);
    m_properties.insert(functionId, &m_functionc21);
}
