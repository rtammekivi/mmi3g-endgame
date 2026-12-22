/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct CHBThreadAddress {
    bool operator<(const CHBThreadAddress &other) const __asm__("FUN_080726c4");

    int m_process;
    unsigned short m_thread;
};

class CHBServiceInstance {
public:
    bool operator<(const CHBServiceInstance &other) const __asm__("FUN_08060508");

private:
    int m_service;
    int m_instance;
    CHBThreadAddress m_address;
};

bool CHBServiceInstance::operator<(const CHBServiceInstance &other) const
{
    if (m_service != other.m_service)
        return m_service > other.m_service;
    if (m_instance != -1 && other.m_instance != -1) {
        if (m_instance != other.m_instance)
            return m_instance > other.m_instance;
        return m_address < other.m_address;
    }
    return false;
}
