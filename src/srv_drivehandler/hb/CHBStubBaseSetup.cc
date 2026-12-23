/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN14CHBThreadAgentC2Ev=0x0804c80c _ZN17CHBStubClientListC1Eii=0x080715a8 _ZN17CHBNotifierIdListC1Ev=0x080718b4 _ZTV11CHBStubBase=0x0807dbc4 _ZN11CHBStubBaseC1EPKci=0x080718cc */
#pragma interface
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");
extern const char stubBaseFile[] __asm__("s_0807dbd8");

struct CHBThreadAddress {
    CHBThreadAddress(const CHBThreadAddress &other);
    bool operator!=(const CHBThreadAddress &other) const __asm__("FUN_080490a0");

    int m_process;
    unsigned short m_thread;
};

extern const CHBThreadAddress noThread __asm__("d_08080504");

class CHBThreadAgent {
public:
    CHBThreadAgent();
    virtual ~CHBThreadAgent();

private:
    int m_4[3];
};

CHBThreadAddress hbRegisterComponent(const char *name, CHBThreadAgent *agent) __asm__("FUN_0805cac8");

class CHBStubClientList {
public:
    CHBStubClientList(int sorted, int capacity);
    void compact(int notifier) __asm__("FUN_08063280");

private:
    int m_0[9];
};

class CHBNotifierIdList {
public:
    CHBNotifierIdList();
    int insert(const int &id, int notifier);

private:
    int m_0[10];
};

class CHBStubBase : public CHBThreadAgent {
public:
    CHBStubBase(const char *name, int capacity);
    virtual ~CHBStubBase();
    int storeNotifier();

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
