/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV20CHBDmsClientRegistry=0x099306ec _ZN20CHBDmsClientRegistryD1Ev=0x08f6050c _ZN20CHBDmsClientRegistryD0Ev=0x08f604b0 _ZN16CHBDmsClientListD1Ev=0x08f60498 _ZN20CHBDmsClientRegistryC1Ev=0x08f60638 _ZN14CHBThreadLocalI20CHBDmsClientRegistryE3setERKPS0_=0x08063b48 */
#pragma interface
#include "CHBString.h"

class CHBDmsClient;

struct CHBDmsClientEntry {
    CHBString m_name;
    CHBDmsClient *m_client;
};

class CHBDmsClientList {
public:
    ~CHBDmsClientList();
    int find(const CHBString &name) const __asm__("FUN_08f6080c");
    const CHBDmsClientEntry &operator[](int index) const __asm__("FUN_08f60668");
    void remove(int first, int last) __asm__("FUN_08f60c90");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[6];
};

void *operator new(unsigned size) throw();

class CHBDmsClientRegistry {
public:
    CHBDmsClientRegistry();
    virtual ~CHBDmsClientRegistry();
    CHBDmsClient *lookup(const char *name) __asm__("FUN_08f60850");
    void add(CHBDmsClient *client, const char *name) __asm__("FUN_08f60c00");
    void remove(CHBDmsClient *client, const char *name) __asm__("FUN_08f60d08");

private:
    CHBDmsClientList m_clients;
};

void **hbThreadSlot(int key) __asm__("FUN_08080f34");

template <class T> class CHBThreadLocal {
public:
    T *get() const { return *(T **)hbThreadSlot(m_key); }
    void set(T *const &value);

private:
    char m_0[12];
    int m_key;
};

extern CHBThreadLocal<CHBDmsClientRegistry> dmsClientRegistry __asm__("d_09d7695c");

CHBDmsClient *hbDmsLookupClient(const char *name) __asm__("FUN_08f608c4");
void hbDmsRegisterClient(CHBDmsClient *client, const char *name) __asm__("FUN_08f60c48");
void hbDmsUnregisterClient(CHBDmsClient *client, const char *name) __asm__("FUN_08f60da0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFileDmsSqlFacadeMux[] __asm__("s_09930714");

CHBDmsClientRegistry::~CHBDmsClientRegistry()
{
    if (dmsClientRegistry.get() == this)
        dmsClientRegistry.set(0);
}

CHBDmsClient *CHBDmsClientRegistry::lookup(const char *name)
{
    CHBDmsClient *client = 0;
    CHBString key(name);
    int index = m_clients.find(CHBString(name));
    if (index >= 0)
        client = m_clients[index].m_client;
    return client;
}

void CHBDmsClientRegistry::remove(CHBDmsClient *client, const char *name)
{
    CHBString key(name);
    int index = m_clients.find(CHBString(name));
    if (index >= 0)
        m_clients.remove(index, index);
    if (m_clients.count() == 0)
        delete dmsClientRegistry.get();
}

CHBDmsClient *hbDmsLookupClient(const char *name)
{
    if (!dmsClientRegistry.get()) {
        CHBDmsClientRegistry *registry = new CHBDmsClientRegistry;
        dmsClientRegistry.set(registry);
    }
    CHBDmsClientRegistry *registry = dmsClientRegistry.get();
    if (registry)
        return registry->lookup(name);
    return 0;
}

void hbDmsRegisterClient(CHBDmsClient *client, const char *name)
{
    CHBDmsClientRegistry *registry = dmsClientRegistry.get();
    if (registry)
        registry->add(client, name);
}

void hbDmsUnregisterClient(CHBDmsClient *client, const char *name)
{
    CHBDmsClientRegistry *registry = dmsClientRegistry.get();
    if (!registry)
        hbAssertFailed(50, sourceFileDmsSqlFacadeMux);
    else
        registry->remove(client, name);
}
