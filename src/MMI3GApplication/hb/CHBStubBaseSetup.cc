/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBThreadAgentC2Ev=0x08073b84 _ZN14CHBThreadAgentD2Ev=0x08073ba8 _ZN17CHBStubClientListC1Eii=0x0806ed0c _ZN17CHBNotifierIdListC1Ev=0x0806f11c _ZTV11CHBStubBase=0x093d4a90 _ZN11CHBStubBaseC1EPKci=0x0806f134 */
#pragma interface
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char stubBaseFile[] __asm__("s_093d4aa4");

struct CHBThreadAddress {
    CHBThreadAddress(const CHBThreadAddress &other);
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_0806d740");

    int m_process;
    unsigned short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_09a6b3b0");

class CHBThreadAgent {
public:
    CHBThreadAgent();
    virtual ~CHBThreadAgent();

private:
    int m_4[3];
};

CHBThreadAddress hbRegisterComponent(const char *name, CHBThreadAgent *agent) __asm__("FUN_08073264");

class CHBStubClientList {
public:
    CHBStubClientList(int sorted, int capacity);
    void compact(int notifier) __asm__("FUN_080616a4");

private:
    int m_0[9];
};

class CHBNotifierIdList {
public:
    CHBNotifierIdList();
    int insert(const int &id, int notifier) __asm__("FUN_0806fac4");

private:
    int m_0[10];
};

class CHBStubBase : public CHBThreadAgent {
public:
    CHBStubBase(const char *name, int capacity);
    virtual ~CHBStubBase();
    int storeNotifier() __asm__("FUN_0806fb00");

private:
    CHBStubClientList m_clients;
    CHBThreadAddress m_address;
    CHBNotifierIdList m_notifiers;
    int m_notifier;
    int m_notifierId;
};

CHBStubBase::CHBStubBase(const char *name, int capacity)
    : m_clients(1, capacity), m_address(hbRegisterComponent(name, this)), m_notifier(0), m_notifierId(0)
{
    if (!(m_address != noThread))
        hbAssertFailed(43, stubBaseFile);
}

int CHBStubBase::storeNotifier()
{
    int id = -1;
    if (m_notifier) {
        m_clients.compact(m_notifier);
        id = ++m_notifierId;
        m_notifiers.insert(id, m_notifier);
        m_notifier = 0;
    }
    return id;
}
