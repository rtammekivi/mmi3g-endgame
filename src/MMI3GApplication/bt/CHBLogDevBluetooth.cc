/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN18CHBLogDevBluetoothC1EhjPv=0x08ffb7f0 */
class CHBLogDevBluetooth {
public:
    CHBLogDevBluetooth(unsigned char device, unsigned instance, void *context);
    static CHBLogDevBluetooth *instance(unsigned instance, void *context, int options) __asm__("FUN_08f83eb8");
    static CHBLogDevBluetooth *defaultInstance(void (*key)(), void *context, int options) __asm__("FUN_08f83de0");
    static const void *name() __asm__("FUN_08ff94e2");
    void setContext(void *context) __asm__("FUN_08c6ecd0");

private:
    char m_0[19036];
};

class CHBLogDevMap {
public:
    CHBLogDevBluetooth *find(int key) const __asm__("FUN_0808e6f4");

private:
    int m_0[4];
};

class CHBLogDevRegistry {
public:
    void insert(int key, CHBLogDevBluetooth *device) __asm__("FUN_08067824");

    int m_0;
    CHBLogDevMap m_devices;
};

class CMostDeviceNames;

CMostDeviceNames *deviceNames() __asm__("FUN_0804d424");
int deviceIndex(CMostDeviceNames *names, const void *name) __asm__("FUN_08074ca0");
int selectRegistry(const void *name) __asm__("FUN_08074ad4");
CHBLogDevRegistry *deviceRegistry() __asm__("FUN_08182a38");
int isSimulation() __asm__("FUN_08556770");
void defaultDeviceKey() __asm__("FUN_0808b008");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char logDevListenerSource[] __asm__("s_09937814");

CHBLogDevBluetooth *CHBLogDevBluetooth::instance(unsigned instance, void *context, int options)
{
    CHBLogDevBluetooth *device;
    if (options)
        hbAssertFailed(673, logDevListenerSource);
    CMostDeviceNames *names = deviceNames();
    unsigned char index = deviceIndex(names, name());
    if ((isSimulation() == 0) & (instance == 0)) {
        device = defaultInstance(defaultDeviceKey, context, options);
    } else {
        selectRegistry(name());
        int key = index << 8 | instance;
        CHBLogDevRegistry *devices = deviceRegistry();
        device = devices->m_devices.find(key);
        if (!device) {
            device = new CHBLogDevBluetooth(index, instance, context);
            devices->insert(key, device);
        } else {
            device->setContext(context);
        }
    }
    return device;
}
