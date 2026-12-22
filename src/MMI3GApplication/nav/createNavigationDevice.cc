/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBComponentD1Ev=0x08075598 _ZN23CNavigationRemoteDeviceC1EiiiP8CMostBusPv=0x08e1e0b0 */

extern const char fblockFile[] __asm__("s_0940b3d4");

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

class CNavigationRemoteDevice {
public:
    CNavigationRemoteDevice(int instance, int function, int client, CMostBus *bus, void *previous);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    char m_0[84880];
};

struct CMostDeviceMap {
    static CMostDeviceMap *instance() __asm__("FUN_08182a58");
    void *find(int key) __asm__("FUN_08068f70");
    void insert(int key, void *device) __asm__("FUN_080692e8");
};

void attachClient(void *device, int client) __asm__("FUN_0808fb60");

int currentProcess() __asm__("FUN_0804d424");
int instanceOf(int process, int function) __asm__("FUN_08074c60");

void *createNavigationDevice(int instance, int client, int options) __asm__("FUN_081bb6bc");

void *createNavigationDevice(int instance, int client, int options)
{
    if (options)
        hbAssertFailed(763, fblockFile);
    unsigned char function = instanceOf(currentProcess(), 82);
    int key = function << 8 | instance;
    CMostDeviceMap *map = CMostDeviceMap::instance();
    void *existing = map->find(key);
    void *device = existing;
    if (!existing) {
        CHBComponent component;
        CMostBus *bus = CMostBus::instance();
        device = new CNavigationRemoteDevice(function, instance, client, bus, existing);
        map->insert(key, device);
    } else {
        attachClient(device, client);
    }
    return device;
}
