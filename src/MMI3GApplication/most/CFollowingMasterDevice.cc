/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
class CFollowingMasterDevice;

class CMostProperty {
public:
    void setFblock(CFollowingMasterDevice *fblock) __asm__("FUN_08186e9c");
    unsigned short functionId() const __asm__("FUN_08186e88");
};

class CMostPropertyMap {
public:
    int find(const unsigned short &functionId) const __asm__("FUN_081abe88");
    int remove(const unsigned short &functionId) __asm__("FUN_081abf60");
    void insert(const unsigned short &functionId, CMostProperty *const &property) __asm__("FUN_081ac20c");

private:
    int m_0[7];
};

class CFollowingMasterControl : public CMostProperty {
    char m_0[564];
};

class CFollowingMasterState : public CMostProperty {
    char m_0[496];
};

class CFollowingMasterExtraState : public CMostProperty {
    char m_0[520];
};

class CFollowingMasterSettings : public CMostProperty {
    char m_0[548];
};

class CFollowingMasterFMQuality : public CMostProperty {
    char m_0[472];
};

class CFollowingMasterDABQuality : public CMostProperty {
    char m_0[308];
};

class CFollowingMasterDevice {
public:
    void registerProperties() __asm__("FUN_092102a4");

private:
    char m_0[32];
    CMostPropertyMap m_properties;
    char m_60[32];
    CFollowingMasterControl m_control;
    CFollowingMasterState m_state;
    CFollowingMasterExtraState m_extraState;
    CFollowingMasterSettings m_settings;
    CFollowingMasterFMQuality m_fmQuality;
    CFollowingMasterDABQuality m_dabQuality;
};

void CFollowingMasterDevice::registerProperties()
{
    m_control.setFblock(this);
    m_state.setFblock(this);
    m_extraState.setFblock(this);
    m_settings.setFblock(this);
    m_fmQuality.setFblock(this);
    m_dabQuality.setFblock(this);
    unsigned short id = 0;
    id = m_control.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_control);
    id = m_state.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_state);
    id = m_extraState.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_extraState);
    id = m_settings.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_settings);
    id = m_fmQuality.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_fmQuality);
    id = m_dabQuality.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_dabQuality);
}
