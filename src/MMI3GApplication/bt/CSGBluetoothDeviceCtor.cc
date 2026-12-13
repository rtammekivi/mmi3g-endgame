/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV18CSGBluetoothDevice=0x0951e644 _ZN14C_09638914_480C2Ev=0x08075388 _ZN19CSGBluetoothApiBaseC2EP10CBSSClientRK9CHBStringi=0x08481ef8 _ZN25CSGBluetoothCallbacksBaseC2Ev=0x08489330 _ZN18CSGBluetoothDeviceC2Ev=0x0847f884 _ZN10CBSSClientC1ERK9CHBStringS2_S2_i=0x08f70834 */
#include "CHBString.h"
#include "CSGBluetoothDeviceClass.h"

extern const char nameThread[] __asm__("s_0951e7d8");
extern const char nameBluetooth[] __asm__("s_0951e7f4");
extern const char nameApi[] __asm__("s_0951e800");
const char *bssHost() __asm__("FUN_0897a7d8");
int bssPort() __asm__("FUN_0897a7ec");
extern int deviceInstances __asm__("d_09cdcac4");

class CBSSClient {
public:
    CBSSClient(const CHBString &thread, const CHBString &name, const CHBString &host, int port);
    void *operator new(unsigned n) throw() __asm__("FUN_0807e738");

private:
    char m_0[0xb8];
};

CSGBluetoothDevice::CSGBluetoothDevice()
    : CSGBluetoothApiBase(new CBSSClient(CHBString(nameThread), CHBString(nameBluetooth), CHBString(bssHost()),
                                         bssPort()),
                          CHBString(nameApi), 1)
{
    deviceInstances = 42;
}
