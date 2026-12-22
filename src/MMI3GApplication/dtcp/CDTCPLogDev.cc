/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZTV11CDTCPLogDev=0x099711f8 _ZN11CDTCPLogDevC1EtP15CHBEventHandler=0x08fe5b44 _ZN13CHBLogDevBaseC2EhhP15CHBEventHandler=0x08c6ed74 _ZN21CSyncDataInfoFunctionC1Ev=0x08fe418c _ZN16CDTCPFunction120C1Ev=0x08fe43a4 _ZN26CDTCPControlPacketFunctionC1Ev=0x08fe4670 _ZN19CDTCPStatusFunctionC1Ev=0x08fe4a50 _ZN25CDTCPCipherStatusFunctionC1Ev=0x08fe4e30 _ZN17CDTCPInfoFunctionC1Ev=0x08fe5134 _ZN16CDTCPFunction125C1Ev=0x08fe5404 */
#include "CDTCPLogDev.h"



CDTCPLogDev::CDTCPLogDev(unsigned short address, CHBEventHandler *handler)
    : CHBLogDevBase(address >> 8, address, handler)
{
    registerFunctions(255);
}

void CDTCPLogDev::registerFunctions(int reserved)
{
    m_syncDataInfo.setDevice(this);
    m_function120.setDevice(this);
    m_controlPacket.setDevice(this);
    m_status.setDevice(this);
    m_cipherStatus.setDevice(this);
    m_info.setDevice(this);
    m_function125.setDevice(this);
    unsigned short id = 0;
    id = m_syncDataInfo.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_syncDataInfo);
    id = m_function120.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function120);
    id = m_controlPacket.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_controlPacket);
    id = m_status.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_status);
    id = m_cipherStatus.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_cipherStatus);
    id = m_info.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_info);
    id = m_function125.functionId();
    if (m_functions.find(id) != -1)
        m_functions.remove(id);
    m_functions.insert(id, &m_function125);
}
