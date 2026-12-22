/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBComponentD1Ev=0x08075598 _ZN14CMmeMostDeviceC1EiiiP8CMostBusPv=0x08758940 */

extern const char configFile[] __asm__("d_095db374");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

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

class CMmeMostDevice {
public:
    CMmeMostDevice(int instance, int function, int client, CMostBus *bus, void *previous);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    char m_0[16332];
};

struct CMostDeviceMap {
    static CMostDeviceMap *instance() __asm__("FUN_08182a58");
    void *find(int key) __asm__("FUN_08068f70");
    void insert(int key, void *device) __asm__("FUN_080692e8");
};

void attachClient(void *device, int client) __asm__("FUN_0808fb60");

void *createMmeMostDevice(int instance, int function, int client, int options) __asm__("FUN_0873bc84");

void *createMmeMostDevice(int instance, int function, int client, int options)
{
    if (options)
        hbAssertFailed(796, configFile);
    int key = instance << 8 | function;
    CMostDeviceMap *map = CMostDeviceMap::instance();
    void *existing = map->find(key);
    void *device = existing;
    if (!existing) {
        CHBComponent component;
        CMostBus *bus = CMostBus::instance();
        device = new CMmeMostDevice(instance, function, client, bus, existing);
        map->insert(key, device);
    } else {
        attachClient(device, client);
    }
    return device;
}
