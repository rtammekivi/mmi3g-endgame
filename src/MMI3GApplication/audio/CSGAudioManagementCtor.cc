/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CSGAudioManagementC1Ei=0x0838bf10 _ZN18CSGAudioManagementD1Ev=0x0838be8c _ZN18CSGAudioManagementD0Ev=0x0838be24 _ZTV18CSGAudioManagement=0x094e51ec _ZN22CSGAudioManagementBaseC2Ev=0x0838f578 _ZN22CSGAudioManagementBaseD2Ev=0x0838f4d0 _ZN11CClientListC1Ev=0x0838bef0 _ZN11CClientListD1Ev=0x0805f374 _ZN17CListenerRegistryC1Ev=0x08389578 _ZN17CListenerRegistryD1Ev=0x083895f4 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"

void *operator new(unsigned n) throw();

extern const CHBTraceInfo traceSGClients __asm__("d_09cd9644");
extern const char msgUnregisterClient[] __asm__("s_094e6610");

struct CRegName {
    char *m_data;
};

int nameEquals(const CRegName &a, const CRegName &b) __asm__("FUN_0806d7e8");

class CAudioListener {
public:
    virtual ~CAudioListener();

    int m_registered;
    CRegName m_name;
};

class CClientList {
public:
    CClientList();
    ~CClientList();
    CAudioListener **at(int i) __asm__("FUN_0805f3e4");
    void erase(int from, int to) __asm__("FUN_080772e0");

    int m_count;
};

class CListenerRegistry {
public:
    CListenerRegistry();
    ~CListenerRegistry();
    void remove(CAudioListener *l) __asm__("FUN_083896b4");

    void *m_slots[64];
};

class CSGAudioManagementBase {
public:
    CSGAudioManagementBase();
    virtual ~CSGAudioManagementBase();
    void setState(int state) __asm__("FUN_08390210");

    char m_4[0x100];
};

class CSGAudioManagement : public CSGAudioManagementBase {
public:
    CSGAudioManagement(int owner);
    virtual ~CSGAudioManagement();
    void UnregisterClientInterface(const CRegName &name) __asm__("FUN_0838c03c");

    CClientList m_clients;
    char m_108[0x0c];
    CListenerRegistry *m_registry;
    int m_118;
    int m_owner;
};

CSGAudioManagement::CSGAudioManagement(int owner)
{
    m_registry = new CListenerRegistry;
    m_118 = 0;
    m_owner = owner;
    setState(0);
}

CSGAudioManagement::~CSGAudioManagement()
{
    delete m_registry;
    m_118 = 0;
}

void CSGAudioManagement::UnregisterClientInterface(const CRegName &name)
{
    CHBTrace t(&traceSGClients);
    t.info(msgUnregisterClient, name.m_data + 17);
    int i = m_clients.m_count;
    while (i-- > 0) {
        CAudioListener *c = *m_clients.at(i);
        if (c && nameEquals(name, c->m_name)) {
            m_registry->remove(c);
            m_clients.erase(i, i);
            delete c;
            break;
        }
    }
}
