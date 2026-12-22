/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CMostAvFblock.h"

void CMostAvFblock::registerProperties(unsigned char instance)
{
    m_instance = instance;
    m_function103.setFblock(this);
    m_function107.setFblock(this);
    m_function116.setFblock(this);
    m_function200.setFblock(this);
    m_function201.setFblock(this);
    m_function202.setFblock(this);
    unsigned short id = 0;
    id = m_function103.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function103);
    id = m_function107.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function107);
    id = m_function116.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function116);
    id = m_function200.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function200);
    id = m_function201.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function201);
    id = m_function202.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_function202);
}
