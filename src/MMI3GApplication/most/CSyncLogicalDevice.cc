/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CSyncLogicalDeviceBaseC2EhhP16CMostEventClient=0x08c6ed74 _ZTV18CSyncLogicalDevice=0x09981bc0 _ZN18CSyncLogicalDeviceC1EtP16CMostEventClient=0x09041334 _ZN16CSyncFunction120C1Ev=0x0903d8e8 _ZN16CSyncFunction124C1Ev=0x0903dbb4 _ZN16CSyncFunction125C1Ev=0x0903de84 _ZN16CSyncFunction106C1Ev=0x0903e29c _ZN16CSyncFunction105C1Ev=0x0903e558 _ZN23CSyncSourceInfoFunctionC1Ev=0x0903e8bc _ZN21CSyncAllocateFunctionC1Ev=0x0903eb28 _ZN23CSyncDeallocateFunctionC1Ev=0x0903eea0 _ZN21CSyncSinkInfoFunctionC1Ev=0x0903f15c _ZN20CSyncConnectFunctionC1Ev=0x0903f3c8 _ZN23CSyncDisconnectFunctionC1Ev=0x0903f718 _ZN21CSyncSinkNameFunctionC1Ev=0x0903f9d4 _ZN16CSyncFunctionF00C1Ev=0x0903fbec _ZN16CSyncFunctionFE1C1Ev=0x0903fddc _ZN16CSyncFunctionFE2C1Ev=0x090401f0 _ZN16CSyncFunctionFE3C1Ev=0x09040564 _ZN16CSyncFunctionFE4C1Ev=0x090408f4 */
#include "CSyncLogicalDevice.h"

CSyncLogicalDevice::CSyncLogicalDevice(unsigned short key, CMostEventClient *client)
    : CSyncLogicalDeviceBase(key >> 8, key, client)
{
    registerProperties(255);
}

void CSyncLogicalDevice::registerProperties(unsigned)
{
    m_function120.setFblock(this);
    m_function124.setFblock(this);
    m_function125.setFblock(this);
    m_function106.setFblock(this);
    m_function105.setFblock(this);
    m_sourceInfo.setFblock(this);
    m_allocate.setFblock(this);
    m_deallocate.setFblock(this);
    m_sinkInfo.setFblock(this);
    m_connect.setFblock(this);
    m_disconnect.setFblock(this);
    m_sinkName.setFblock(this);
    m_functionF00.setFblock(this);
    m_functionFE1.setFblock(this);
    m_functionFE2.setFblock(this);
    m_functionFE3.setFblock(this);
    m_functionFE4.setFblock(this);
    unsigned short id = 0;
    id = m_function120.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function120);
    id = m_function124.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function124);
    id = m_function125.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function125);
    id = m_function106.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function106);
    id = m_function105.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function105);
    id = m_sourceInfo.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_sourceInfo);
    id = m_allocate.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_allocate);
    id = m_deallocate.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_deallocate);
    id = m_sinkInfo.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_sinkInfo);
    id = m_connect.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_connect);
    id = m_disconnect.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_disconnect);
    id = m_sinkName.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_sinkName);
    id = m_functionF00.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_functionF00);
    id = m_functionFE1.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_functionFE1);
    id = m_functionFE2.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_functionFE2);
    id = m_functionFE3.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_functionFE3);
    id = m_functionFE4.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_functionFE4);
}
