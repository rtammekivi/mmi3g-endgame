/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZN20CHBDmsClientRegistryC1Ev=0x08f60638 _ZN14CHBThreadLocalI20CHBDmsClientRegistryE3setERKPS0_=0x08063b48 */
class CHBDmsClient;

void *operator new(unsigned size) throw();

class CHBDmsClientRegistry {
public:
    CHBDmsClientRegistry();
    CHBDmsClient *lookup(const char *name) __asm__("FUN_08f60850");
    void add(CHBDmsClient *client, const char *name) __asm__("FUN_08f60c00");

private:
    char m_0[32];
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
