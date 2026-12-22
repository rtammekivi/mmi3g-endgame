/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */

class CMostFblock;

class CMostProperty {
public:
    void setFblock(CMostFblock *fblock) __asm__("FUN_08186e9c");
    unsigned short functionId() const __asm__("FUN_08186e88");
};

class CMostPropertyMap {
public:
    int find(const unsigned short &functionId) const __asm__("FUN_081abe88");
    int remove(const unsigned short &functionId) __asm__("FUN_081abf60");
    void insert(const unsigned short &functionId, CMostProperty *const &property) __asm__("FUN_081ac20c");
};

class CMostFblock {
protected:
    void *m_vtable;
    int m_4[7];
    CMostPropertyMap m_properties;
    char m_33[59];
};

class CTMCInformationProperty : public CMostProperty {
    int m_0[135];
};

class CTMCConfigurationProperty : public CMostProperty {
    int m_0[111];
};

class CTMCServicesProperty : public CMostProperty {
    int m_0[126];
};

class CTMCStationsProperty : public CMostProperty {
    int m_0[134];
};

class CTMCFilterProperty : public CMostProperty {
    int m_0[123];
};

class CTMCSelectionProperty : public CMostProperty {
    int m_0[112];
};

class CTMCSwitchProperty : public CMostProperty {
    int m_0[111];
};

class CTMCTunerFblock : public CMostFblock {
public:
    void registerProperties() __asm__("FUN_081ba240");

private:
    CTMCInformationProperty m_information;
    CTMCConfigurationProperty m_configuration;
    CTMCServicesProperty m_services;
    CTMCStationsProperty m_stations;
    CTMCFilterProperty m_filter;
    CTMCSelectionProperty m_selection;
    CTMCSwitchProperty m_switch;
};

void CTMCTunerFblock::registerProperties()
{
    m_information.setFblock(this);
    m_configuration.setFblock(this);
    m_services.setFblock(this);
    m_stations.setFblock(this);
    m_filter.setFblock(this);
    m_selection.setFblock(this);
    m_switch.setFblock(this);
    unsigned short id = 0;
    id = m_information.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_information);
    id = m_configuration.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_configuration);
    id = m_services.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_services);
    id = m_stations.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_stations);
    id = m_filter.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_filter);
    id = m_selection.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_selection);
    id = m_switch.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_switch);
}
