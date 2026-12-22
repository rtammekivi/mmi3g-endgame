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
    unsigned char m_instance;
    char m_5[27];
    CMostPropertyMap m_properties;
    char m_21[5819];
};

class CSpeechConnectSyncProperty : public CMostProperty {
    char m_0[548];
};

class CSpeechDisconnectSyncProperty : public CMostProperty {
};

class CSpeechFblock : public CMostFblock {
public:
    void registerProperties(unsigned char instance) __asm__("FUN_089f040c");

private:
    CSpeechConnectSyncProperty m_connectSync;
    CSpeechDisconnectSyncProperty m_disconnectSync;
};

void CSpeechFblock::registerProperties(unsigned char instance)
{
    m_instance = instance;
    m_connectSync.setFblock(this);
    m_disconnectSync.setFblock(this);
    unsigned short id = 0;
    id = m_connectSync.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_connectSync);
    id = m_disconnectSync.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_disconnectSync);
}
