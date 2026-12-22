/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInstanceNameListC1Ev=0x080642b0 _ZN17CInstanceNameListD1Ev=0x0804d4b0 */
#include "CHBString.h"

class CInstanceNameList {
public:
    CInstanceNameList();
    ~CInstanceNameList();
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    int size() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

class CDeviceProxyMap {
public:
    int find(const int &key) const __asm__("FUN_08484c08");
    int &valueAt(int position) __asm__("FUN_084849c8");
    int insert(const int &key, const int &value) __asm__("FUN_08484ec0");
};

void listDeviceNames(CInstanceNameList *names) __asm__("FUN_0848a540");
int createDeviceProxy(const char *name) __asm__("FUN_0848a580");

extern CDeviceProxyMap sDeviceProxies __asm__("d_09cdccdc");

int bluetoothDeviceProxyAt(int index, CHBString &name) __asm__("FUN_08484efc");

int bluetoothDeviceProxyAt(int index, CHBString &name)
{
    CInstanceNameList names;
    listDeviceNames(&names);
    if (index >= 0 && index < names.size()) {
        int proxy;
        int position = sDeviceProxies.find(index);
        if (position == -1) {
            proxy = createDeviceProxy(names[index].c_str());
            sDeviceProxies.insert(index, proxy);
        } else {
            proxy = sDeviceProxies.valueAt(position);
        }
        name = names[index];
        return proxy;
    }
    return 0;
}
