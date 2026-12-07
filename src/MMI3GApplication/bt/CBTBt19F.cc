/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CBTDeviceC1ERK9CHBString=0x08f6e968 _ZN9CBTDeviceD1Ev=0x08f6e730 */
#include "CHBTrace.h"
#include "CHBString.h"

class CBTDevice {
public:
    CBTDevice(const CHBString &address);
    ~CBTDevice();
    CHBString getAddress() const __asm__("FUN_08f6e854");

private:
    int m_0[5];
};

extern const CHBTraceInfo traceReq __asm__("d_09cdccf8");
extern "C" int lookupName(int, CHBString *) __asm__("FUN_08484efc");
extern "C" int getHandler() __asm__("FUN_08483f60");
extern const char found084858d4[] __asm__("s_09521530");
extern const char missing084858d4[] __asm__("s_09521568");
extern "C" int use084858d4(int, int, int) __asm__("FUN_0848a624");

int req084858d4(int self) __asm__("FUN_084858d4");
int req084858d4(int self)
{
    CHBTrace trace(&traceReq);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found084858d4, name.c_str());
        use084858d4(obj, 0x80000004, getHandler());
        use084858d4(obj, 0x80000005, getHandler());
        use084858d4(obj, 0x8000000c, getHandler());
        use084858d4(obj, 0x8000000d, getHandler());
    } else {
        trace.warning(missing084858d4, self);
    }
    return 0;
}

extern char cfg08484fbc[] __asm__("d_09cdcad8");
extern char key08484fbc[] __asm__("d_09cdcac8");
extern "C" void readConfig(char *, char *, CHBString *) __asm__("FUN_0807c09c");
extern const char found08484fbc[] __asm__("s_09520fe0");
extern const char missing08484fbc[] __asm__("s_09521028");
extern "C" int use08484fbc(int, int, CHBString *) __asm__("FUN_0848a93c");

int req08484fbc(int self) __asm__("FUN_08484fbc");
int req08484fbc(int self)
{
    CHBTrace trace(&traceReq);
    CHBString role;
    readConfig(cfg08484fbc, key08484fbc, &role);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        trace.info(found08484fbc, role.c_str(), name.c_str());
        use08484fbc(obj, getHandler(), &role);
    } else {
        trace.warning(missing08484fbc, self);
    }
    return 0;
}

extern char cfg084855e4[] __asm__("d_09cdcc50");
extern char key084855e4[] __asm__("d_09cdcc40");
extern const char found084855e4[] __asm__("s_0952132c");
extern const char missing084855e4[] __asm__("s_09521370");
extern "C" int use084855e4(int, int, CBTDevice *) __asm__("FUN_0848a78c");

int req084855e4(int self) __asm__("FUN_084855e4");
int req084855e4(int self)
{
    CHBTrace trace(&traceReq);
    CHBString role;
    readConfig(cfg084855e4, key084855e4, &role);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        CBTDevice dev(role);
        {
            CHBString addr = dev.getAddress();
            trace.info(found084855e4, addr.c_str(), name.c_str());
        }
        use084855e4(obj, getHandler(), &dev);
    } else {
        trace.warning(missing084855e4, self);
    }
    return 0;
}

extern char cfg08485374[] __asm__("d_09cdcbec");
extern char key08485374[] __asm__("d_09cdcbdc");
extern char keyInt08485374[] __asm__("d_09cdcbcc");
extern "C" void readConfigInt(char *, char *, int *) __asm__("FUN_0807c07c");
extern const char found08485374[] __asm__("s_09521188");
extern const char missing08485374[] __asm__("s_095211e8");
extern "C" int use08485374(int, int, CBTDevice *, const short &) __asm__("FUN_0848a880");

int req08485374(int self) __asm__("FUN_08485374");
int req08485374(int self)
{
    CHBTrace trace(&traceReq);
    CHBString role;
    readConfig(cfg08485374, key08485374, &role);
    int value;
    readConfigInt(cfg08485374, keyInt08485374, &value);
    CHBString name;
    int obj = lookupName(self, &name);
    if (obj) {
        CBTDevice dev(role);
        {
            CHBString addr = dev.getAddress();
            trace.info(found08485374, addr.c_str(), value, name.c_str());
        }
        use08485374(obj, getHandler(), &dev, (short)value);
    } else {
        trace.warning(missing08485374, self);
    }
    return 0;
}
