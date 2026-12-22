/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CMostFblock.h"

template <int Words> class CAmpProperty : public CMostPropertyBase {
private:
    int m_0[Words];
};

class CAmplifierFblock : public CMostFblock {
public:
    CAmplifierFblock(unsigned char instance);
    void registerProperties() __asm__("FUN_083759e4");

private:
    CAmpProperty<117> m_property113;
    CAmpProperty<124> m_property114;
    CAmpProperty<118> m_property202;
    CAmpProperty<118> m_property203;
    CAmpProperty<156> m_property450;
    CAmpProperty<122> m_property467;
    CAmpProperty<118> m_propertyd10;
    CAmpProperty<118> m_property402;
    CAmpProperty<111> m_property46b;
    CAmpProperty<124> m_propertyd12;
    CAmpProperty<125> m_propertyd1d;
    CAmpProperty<269> m_propertyd19;
    CAmpProperty<129> m_propertyd1a;
    CAmpProperty<111> m_property404;
    CAmpProperty<115> m_propertyced;
    CAmpProperty<111> m_propertyd13;
    CAmpProperty<111> m_propertyd15;
    CAmpProperty<115> m_propertyd16;
    CAmpProperty<112> m_propertyd17;
    CAmpProperty<111> m_propertyd18;
    CAmpProperty<156> m_propertyd20;
    CAmpProperty<100> m_propertycfd;
};

void CAmplifierFblock::registerProperties()
{
    m_property113.setFblock(this);
    m_property114.setFblock(this);
    m_property202.setFblock(this);
    m_property203.setFblock(this);
    m_property450.setFblock(this);
    m_property467.setFblock(this);
    m_propertyd10.setFblock(this);
    m_property402.setFblock(this);
    m_property46b.setFblock(this);
    m_propertyd12.setFblock(this);
    m_propertyd1d.setFblock(this);
    m_propertyd19.setFblock(this);
    m_propertyd1a.setFblock(this);
    m_property404.setFblock(this);
    m_propertyced.setFblock(this);
    m_propertyd13.setFblock(this);
    m_propertyd15.setFblock(this);
    m_propertyd16.setFblock(this);
    m_propertyd17.setFblock(this);
    m_propertyd18.setFblock(this);
    m_propertyd20.setFblock(this);
    m_propertycfd.setFblock(this);
    unsigned short id = 0;
    id = m_property113.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property113);
    id = m_property114.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property114);
    id = m_property202.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property202);
    id = m_property203.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property203);
    id = m_property450.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property450);
    id = m_property467.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property467);
    id = m_propertyd10.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd10);
    id = m_property402.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property402);
    id = m_property46b.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property46b);
    id = m_propertyd12.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd12);
    id = m_propertyd1d.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd1d);
    id = m_propertyd19.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd19);
    id = m_propertyd1a.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd1a);
    id = m_property404.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property404);
    id = m_propertyced.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyced);
    id = m_propertyd13.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd13);
    id = m_propertyd15.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd15);
    id = m_propertyd16.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd16);
    id = m_propertyd17.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd17);
    id = m_propertyd18.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd18);
    id = m_propertyd20.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertyd20);
    id = m_propertycfd.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_propertycfd);
}
