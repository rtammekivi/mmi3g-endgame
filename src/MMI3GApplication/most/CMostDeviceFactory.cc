/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBComponentD1Ev=0x08075598 _ZN26CEnhancedTestabilityDeviceC1EhiiP8CMostBusPv=0x0874d83c _ZN19CRemoteAccessDeviceC1EhiiP8CMostBusPv=0x0875cb68 _ZN23CResourceManagerMostDevC1EhiiP8CMostBusPv=0x0904e17c */

extern const char testabilityFile[] __asm__("d_095da578");
extern const char remoteAccessFile[] __asm__("d_095de7e4");
extern const char resourceManagerFile[] __asm__("d_09981d8c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int currentProcess() __asm__("FUN_0804d424");
int instanceOf(int process, int function) __asm__("FUN_08074c60");

struct CHBComponent {
    CHBComponent()
    {
        m_0 = current();
        enter();
    }
    ~CHBComponent();
    static int current() __asm__("FUN_0807543c");
    static void enter() __asm__("FUN_08182a78");
    int m_0;
};

struct CMostBus {
    static CMostBus *instance() __asm__("FUN_08182aa8");
};

class CEnhancedTestabilityDevice {
public:
    CEnhancedTestabilityDevice(unsigned char instance, int function, int client, CMostBus *bus, void *previous);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    char m_0[1152];
};

class CRemoteAccessDevice {
public:
    CRemoteAccessDevice(unsigned char instance, int function, int client, CMostBus *bus, void *previous);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    char m_0[12780];
};

class CResourceManagerMostDev {
public:
    CResourceManagerMostDev(unsigned char instance, int function, int client, CMostBus *bus, void *previous);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    char m_0[2332];
};

struct CMostDeviceMap {
    static CMostDeviceMap *instance() __asm__("FUN_08182a58");
    void *find(int key) __asm__("FUN_08068f70");
    void insert(int key, void *device) __asm__("FUN_080692e8");
};

void attachClient(void *device, int client) __asm__("FUN_0808fb60");

void *createEnhancedTestability(int function, int client, int options) __asm__("FUN_08739aa4");
void *createRemoteAccess(int function, int client, int options) __asm__("FUN_08742dd8");
void *createResourceManager(int function, int client, int options) __asm__("FUN_09042108");

void *createEnhancedTestability(int function, int client, int options)
{
    if (options)
        hbAssertFailed(763, testabilityFile);
    unsigned char instance = instanceOf(currentProcess(), 250);
    int key = instance << 8 | function;
    CMostDeviceMap *map = CMostDeviceMap::instance();
    void *existing = map->find(key);
    void *device = existing;
    if (!existing) {
        CHBComponent component;
        CMostBus *bus = CMostBus::instance();
        device = new CEnhancedTestabilityDevice(instance, function, client, bus, existing);
        map->insert(key, device);
    } else {
        attachClient(device, client);
    }
    return device;
}

void *createRemoteAccess(int function, int client, int options)
{
    if (options)
        hbAssertFailed(763, remoteAccessFile);
    unsigned char instance = instanceOf(currentProcess(), 227);
    int key = instance << 8 | function;
    CMostDeviceMap *map = CMostDeviceMap::instance();
    void *existing = map->find(key);
    void *device = existing;
    if (!existing) {
        CHBComponent component;
        CMostBus *bus = CMostBus::instance();
        device = new CRemoteAccessDevice(instance, function, client, bus, existing);
        map->insert(key, device);
    } else {
        attachClient(device, client);
    }
    return device;
}

void *createResourceManager(int function, int client, int options)
{
    if (options)
        hbAssertFailed(763, resourceManagerFile);
    unsigned char instance = instanceOf(currentProcess(), 247);
    int key = instance << 8 | function;
    CMostDeviceMap *map = CMostDeviceMap::instance();
    void *existing = map->find(key);
    void *device = existing;
    if (!existing) {
        CHBComponent component;
        CMostBus *bus = CMostBus::instance();
        device = new CResourceManagerMostDev(instance, function, client, bus, existing);
        map->insert(key, device);
    } else {
        attachClient(device, client);
    }
    return device;
}
