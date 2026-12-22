/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CMostAudioSourceFblock=0x0954569c */
#include "CMostAudioSourceFblock.h"

void CMostAudioSourceFblock::registerProperties(unsigned char instance)
{
    m_instance = instance;
    m_property116.setFblock(this);
    m_property120.setFblock(this);
    m_property121.setFblock(this);
    m_property122.setFblock(this);
    m_property123.setFblock(this);
    m_property124.setFblock(this);
    m_property125.setFblock(this);
    unsigned short id = 0;
    id = m_property116.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property116);
    id = m_property120.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property120);
    id = m_property121.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property121);
    id = m_property122.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property122);
    id = m_property123.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property123);
    id = m_property124.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property124);
    id = m_property125.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_property125);
}
