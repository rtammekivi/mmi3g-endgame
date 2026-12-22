/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CDTCPPersistentDataC1EPv=0x08441a20 _ZN19CDTCPPersistentDataD1Ev=0x08441a98 */
#pragma interface

struct CDMSError {
    short m_module;
    short m_code;
};

class CValueBuffer {
public:
    int size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
};

class CDTCPPersistentData {
public:
    CDTCPPersistentData(void *owner);
    ~CDTCPPersistentData();
    CDTCPPersistentData &operator=(const CDTCPPersistentData &data) __asm__("FUN_08441ee4");
    int isAddressedBy(const unsigned char &id, const CDMSError &error) __asm__("FUN_0836a740");
    int id() const { return m_id; }

private:
    char m_0[16];
    unsigned short m_id;
    char m_18[78];
};

int operator>>(const CValueBuffer &buffer, CDTCPPersistentData &data) __asm__("FUN_08441ec8");

class CDTCPPersistenceListener {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void onDataLoaded();
    virtual void onRead(const unsigned char &id, const CDMSError &error, const CValueBuffer &buffer);
    virtual void vf4();
    virtual void onReady();
    virtual void vf6();
    virtual void onAllRead();
};

class CDTCPPersistence {
public:
    void onRead(const unsigned char &id, const CDMSError &error, const CValueBuffer &buffer) __asm__("FUN_08441f30");

private:
    char m_0[24];
    CDTCPPersistenceListener *m_listener;
    CDTCPPersistentData m_data;
};

void CDTCPPersistence::onRead(const unsigned char &id, const CDMSError &error, const CValueBuffer &buffer)
{
    if (id == m_data.id()) {
        if (m_data.isAddressedBy(id, error)) {
            buffer >> m_data;
            if (m_listener)
                m_listener->onDataLoaded();
        } else if (error.m_module == 0 && error.m_code == 0 && buffer.size() == 0) {
            m_data = CDTCPPersistentData(this);
            if (m_listener)
                m_listener->onDataLoaded();
        }
    }
    if (id == 0 && error.m_module == 0 && error.m_code == 0) {
        if (m_listener)
            m_listener->onReady();
    }
    if (m_listener)
        m_listener->onRead(id, error, buffer);
    if (id == 255 && error.m_module == 0 && error.m_code == 0) {
        if (m_listener)
            m_listener->onAllRead();
    }
}
