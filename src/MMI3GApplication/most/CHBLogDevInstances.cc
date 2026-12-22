/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CHBMOSTAddressListC1Ev=0x08063668 _ZN18CHBMOSTAddressListD1Ev=0x080636a8 */

struct CHBMOSTInstanceEntry {
    unsigned short m_address;
    unsigned short m_id;
    int m_4[2];
};

class CHBMOSTInstanceTable {
public:
    const CHBMOSTInstanceEntry &at(int i) const __asm__("FUN_08063e7c");
    int count() const { return m_count; }

private:
    int m_count;
};

class CHBMOSTAddressList {
public:
    CHBMOSTAddressList();
    CHBMOSTAddressList(const CHBMOSTAddressList &other);
    ~CHBMOSTAddressList();
    void insert(const CHBMOSTInstanceEntry &entry) __asm__("FUN_08064044");

private:
    int m_0[6];
};

struct CHBMOSTInstances {
    int m_0;
    const CHBMOSTInstanceTable *m_devices;
    const CHBMOSTInstanceTable *m_ids;
};

class CHBMOSTManager {
public:
    CHBMOSTAddressList instancesOf(unsigned block) const __asm__("FUN_08064060");

private:
    int m_0[95];
    CHBMOSTInstances m_instances;
};

CHBMOSTAddressList CHBMOSTManager::instancesOf(unsigned block) const
{
    CHBMOSTAddressList found;
    for (int i = 0; i < m_instances.m_ids->count(); i++) {
        const CHBMOSTInstanceEntry &entry = m_instances.m_ids->at(i);
        unsigned id = entry.m_id;
        if (((block == id >> 8) | (id == 0xffff)) != 0)
            found.insert(entry);
    }
    return found;
}
