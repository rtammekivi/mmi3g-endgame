/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/irc */
/* asmtree-syms: _ZN20CRemoteControlDeviceC1EhhPv=0x092171e8 _ZN11CMostFblockC2EhhPv=0x08c6ed74 _ZTV20CRemoteControlDevice=0x099e3ac0 _ZN18CRemoteProperty200C1Ev=0x09211dfc _ZN18CRemoteProperty201C1Ev=0x09212068 _ZN18CRemoteProperty202C1Ev=0x09212288 _ZN18CRemoteProperty400C1Ev=0x092124a8 _ZN18CRemoteProperty401C1Ev=0x09212724 _ZN18CRemoteProperty423C1Ev=0x09212934 _ZN18CRemoteProperty460C1Ev=0x09212b04 _ZN18CRemoteProperty461C1Ev=0x09212ce0 _ZN18CRemoteProperty462C1Ev=0x09212f4c _ZN18CRemoteProperty463C1Ev=0x092132c4 _ZN18CRemoteProperty464C1Ev=0x092134a0 _ZN18CRemoteProperty465C1Ev=0x092136c0 _ZN18CRemoteProperty466C1Ev=0x09213894 _ZN18CRemoteProperty4E0C1Ev=0x09213ab0 _ZN18CRemoteProperty4E1C1Ev=0x09213cec _ZN18CRemotePropertyCFFC1Ev=0x09213fb0 _ZN18CRemotePropertyE00C1Ev=0x09214204 _ZN18CRemotePropertyF20C1Ev=0x092144b8 _ZN18CRemotePropertyF21C1Ev=0x09214694 _ZN18CRemotePropertyF22C1Ev=0x09214868 _ZN18CRemotePropertyF23C1Ev=0x09214a3c _ZN18CRemotePropertyF24C1Ev=0x09214c10 _ZN18CRemotePropertyF25C1Ev=0x09214de4 _ZN18CRemotePropertyF26C1Ev=0x09214fb8 _ZN18CRemotePropertyF27C1Ev=0x0921518c _ZN18CRemotePropertyF28C1Ev=0x09215360 _ZN18CRemotePropertyF29C1Ev=0x09215534 _ZN18CRemotePropertyF30C1Ev=0x09215708 _ZN18CRemotePropertyF31C1Ev=0x092158e4 _ZN18CRemotePropertyF32C1Ev=0x09215ab0 _ZN18CRemotePropertyF33C1Ev=0x09215c7c _ZN18CRemotePropertyF34C1Ev=0x09215f30 _ZN18CRemotePropertyF50C1Ev=0x092161e4 */
#include "CRemoteControlDevice.h"

CRemoteControlDevice::CRemoteControlDevice(unsigned char fblock, unsigned char instance, void *handler)
    : CMostFblock(fblock, instance, handler)
{
    registerProperties(fblock);
}

void CRemoteControlDevice::registerProperties(unsigned char)
{
    m_property200.setFblock(this);
    m_property201.setFblock(this);
    m_property202.setFblock(this);
    m_property400.setFblock(this);
    m_property401.setFblock(this);
    m_property423.setFblock(this);
    m_property460.setFblock(this);
    m_property461.setFblock(this);
    m_property462.setFblock(this);
    m_property463.setFblock(this);
    m_property464.setFblock(this);
    m_property465.setFblock(this);
    m_property466.setFblock(this);
    m_property4e0.setFblock(this);
    m_property4e1.setFblock(this);
    m_propertycff.setFblock(this);
    m_propertye00.setFblock(this);
    m_propertyf20.setFblock(this);
    m_propertyf21.setFblock(this);
    m_propertyf22.setFblock(this);
    m_propertyf23.setFblock(this);
    m_propertyf24.setFblock(this);
    m_propertyf25.setFblock(this);
    m_propertyf26.setFblock(this);
    m_propertyf27.setFblock(this);
    m_propertyf28.setFblock(this);
    m_propertyf29.setFblock(this);
    m_propertyf30.setFblock(this);
    m_propertyf31.setFblock(this);
    m_propertyf32.setFblock(this);
    m_propertyf33.setFblock(this);
    m_propertyf34.setFblock(this);
    m_propertyf50.setFblock(this);
    unsigned short id = 0;
    id = m_property200.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property200);
    id = m_property201.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property201);
    id = m_property202.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property202);
    id = m_property400.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property400);
    id = m_property401.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property401);
    id = m_property423.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property423);
    id = m_property460.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property460);
    id = m_property461.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property461);
    id = m_property462.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property462);
    id = m_property463.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property463);
    id = m_property464.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property464);
    id = m_property465.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property465);
    id = m_property466.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property466);
    id = m_property4e0.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property4e0);
    id = m_property4e1.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property4e1);
    id = m_propertycff.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertycff);
    id = m_propertye00.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertye00);
    id = m_propertyf20.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf20);
    id = m_propertyf21.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf21);
    id = m_propertyf22.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf22);
    id = m_propertyf23.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf23);
    id = m_propertyf24.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf24);
    id = m_propertyf25.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf25);
    id = m_propertyf26.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf26);
    id = m_propertyf27.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf27);
    id = m_propertyf28.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf28);
    id = m_propertyf29.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf29);
    id = m_propertyf30.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf30);
    id = m_propertyf31.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf31);
    id = m_propertyf32.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf32);
    id = m_propertyf33.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf33);
    id = m_propertyf34.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf34);
    id = m_propertyf50.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyf50);
}
