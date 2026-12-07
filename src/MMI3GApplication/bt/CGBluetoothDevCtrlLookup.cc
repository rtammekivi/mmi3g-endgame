/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CBTDeviceC1ERK9CHBString=0x08f6e968 _ZN9CBTDeviceD1Ev=0x08f6e730 */
#include "CHBTrace.h"
#include "CHBString.h"

class CHBTraceArg;
class CHBTraceCommand {
public:
    void getArg(const CHBTraceArg &arg, CHBString &value) __asm__("FUN_0807c09c");
    void getArg(const CHBTraceArg &arg, int &value) __asm__("FUN_0807c07c");
};

class CBTDevice {
public:
    CBTDevice(const CHBString &address);
    ~CBTDevice();
    CHBString getAddress() const __asm__("FUN_08f6e854");

private:
    int m_0[5];
};

extern const CHBTraceInfo traceLookup __asm__("d_09d77164");
struct DevObj;
DevObj *findDev(int key) __asm__("FUN_08f8a4c0");
int curDev() __asm__("FUN_08f889ec");

extern const char msgInfo08f8aa2c[] __asm__("s_0993be58");
extern const char msgWarn08f8aa2c[] __asm__("s_0993be8c");
int setDev08f8aa2c(DevObj *o, int v) __asm__("FUN_08fb3304");
int lookup08f8aa2c(int key) __asm__("FUN_08f8aa2c");
int lookup08f8aa2c(int key)
{
    CHBTrace trace(&traceLookup);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8aa2c);
        setDev08f8aa2c(o, curDev());
    } else
        trace.warning(msgWarn08f8aa2c, key);
    return 0;
}

extern const char msgInfo08f8af18[] __asm__("s_0993c164");
extern const char msgWarn08f8af18[] __asm__("s_0993c194");
int setDev08f8af18(DevObj *o, int v) __asm__("FUN_08fb30c0");
int lookup08f8af18(int key) __asm__("FUN_08f8af18");
int lookup08f8af18(int key)
{
    CHBTrace trace(&traceLookup);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8af18);
        setDev08f8af18(o, curDev());
    } else
        trace.warning(msgWarn08f8af18, key);
    return 0;
}

extern const char msgInfo08f8c024[] __asm__("s_0993cc0c");
extern const char msgWarn08f8c024[] __asm__("s_0993cc38");
int setDev08f8c024(DevObj *o, int v) __asm__("FUN_08fb2a00");
int lookup08f8c024(int key) __asm__("FUN_08f8c024");
int lookup08f8c024(int key)
{
    CHBTrace trace(&traceLookup);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8c024);
        setDev08f8c024(o, curDev());
    } else
        trace.warning(msgWarn08f8c024, key);
    return 0;
}

extern const char msgInfo08f8bcbc[] __asm__("s_0993ca20");
extern const char msgWarn08f8bcbc[] __asm__("s_0993ca48");
void setDev08f8bcbc(DevObj *o) __asm__("FUN_08fb2b80");
int lookup08f8bcbc(int key) __asm__("FUN_08f8bcbc");
int lookup08f8bcbc(int key)
{
    CHBTrace trace(&traceLookup);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8bcbc);
        setDev08f8bcbc(o);
    } else
        trace.warning(msgWarn08f8bcbc, key);
    return 0;
}

extern CHBTraceCommand cmd08f8b59c __asm__("d_09d76ee8");
extern const CHBTraceArg arg08f8b59c __asm__("d_09d76ed8");
extern const char msgInfo08f8b59c[] __asm__("s_0993c5e0");
extern const char msgWarn08f8b59c[] __asm__("s_0993c620");
void setDev08f8b59c(DevObj *o, const CHBString &s) __asm__("FUN_08fb2e70");
int lookup08f8b59c(int key) __asm__("FUN_08f8b59c");
int lookup08f8b59c(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString name((const char *)0);
    cmd08f8b59c.getArg(arg08f8b59c, name);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8b59c, name.c_str());
        setDev08f8b59c(o, name);
    } else
        trace.warning(msgWarn08f8b59c, key);
    return 0;
}

extern CHBTraceCommand cmd08f8a568 __asm__("d_09d76ba4");
extern const CHBTraceArg arg08f8a568 __asm__("d_09d76b94");
extern const char msgInfo08f8a568[] __asm__("s_0993ba20");
extern const char msgWarn08f8a568[] __asm__("s_0993ba5c");
void setDev08f8a568(DevObj *o, int v) __asm__("FUN_08f88a2c");
int lookup08f8a568(int key) __asm__("FUN_08f8a568");
int lookup08f8a568(int key)
{
    CHBTrace trace(&traceLookup);
    int v = 0;
    cmd08f8a568.getArg(arg08f8a568, v);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8a568, v);
        setDev08f8a568(o, v != 0);
    } else
        trace.warning(msgWarn08f8a568, key);
    return 0;
}

extern CHBTraceCommand cmd08f8bf6c __asm__("d_09d7712c");
extern const CHBTraceArg arg08f8bf6c __asm__("d_09d7711c");
extern const char msgInfo08f8bf6c[] __asm__("s_0993cb94");
extern const char msgWarn08f8bf6c[] __asm__("s_0993cbcc");
void setDevA08f8bf6c(DevObj *o, int v) __asm__("FUN_08f88a2c");
int setDevB08f8bf6c(DevObj *o, int c, int f) __asm__("FUN_08fb2a48");
int lookup08f8bf6c(int key) __asm__("FUN_08f8bf6c");
int lookup08f8bf6c(int key)
{
    CHBTrace trace(&traceLookup);
    int v = 0;
    cmd08f8bf6c.getArg(arg08f8bf6c, v);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8bf6c, v);
        setDevA08f8bf6c(o, 1);
        setDevB08f8bf6c(o, curDev(), v != 0);
    } else
        trace.warning(msgWarn08f8bf6c, key);
    return 0;
}

extern CHBTraceCommand cmd08f8b6f8 __asm__("d_09d76f50");
extern const CHBTraceArg argA08f8b6f8 __asm__("d_09d76f40");
extern const CHBTraceArg argB08f8b6f8 __asm__("d_09d76f30");
extern const char msgInfo08f8b6f8[] __asm__("s_0993c6d4");
extern const char msgWarn08f8b6f8[] __asm__("s_0993c724");
int setDev08f8b6f8(DevObj *o, int c, unsigned char a, unsigned short b) __asm__("FUN_08fb2dcc");
int lookup08f8b6f8(int key) __asm__("FUN_08f8b6f8");
int lookup08f8b6f8(int key)
{
    CHBTrace trace(&traceLookup);
    int a = 0;
    int b = 0;
    cmd08f8b6f8.getArg(argA08f8b6f8, a);
    cmd08f8b6f8.getArg(argB08f8b6f8, b);
    DevObj *o = findDev(key);
    if (o) {
        trace.info(msgInfo08f8b6f8, a, b);
        setDev08f8b6f8(o, curDev(), a, b);
    } else
        trace.warning(msgWarn08f8b6f8, key);
    return 0;
}

extern CHBTraceCommand cmd08f8aba4 __asm__("d_09d76c44");
extern const CHBTraceArg argA08f8aba4 __asm__("d_09d76c34");
extern const CHBTraceArg argB08f8aba4 __asm__("d_09d76c24");
extern const char msgInfo08f8aba4[] __asm__("s_0993bf48");
extern const char msgWarn08f8aba4[] __asm__("s_0993bf98");
int conv08f8aba4(int v) __asm__("FUN_08f6d1b0");
int setDev08f8aba4(DevObj *o, int c, const int &t, unsigned char b) __asm__("FUN_08fb3238");
int lookup08f8aba4(int key) __asm__("FUN_08f8aba4");
int lookup08f8aba4(int key)
{
    CHBTrace trace(&traceLookup);
    int a = 0;
    int b = 0;
    cmd08f8aba4.getArg(argA08f8aba4, a);
    cmd08f8aba4.getArg(argB08f8aba4, b);
    DevObj *o = findDev(key);
    if (o) {
        const int t = a;
        trace.info(msgInfo08f8aba4, conv08f8aba4(a), b);
        setDev08f8aba4(o, curDev(), t, b);
    } else
        trace.warning(msgWarn08f8aba4, key);
    return 0;
}

extern CHBTraceCommand cmd08f8b8c8 __asm__("d_09d76fc8");
extern const CHBTraceArg argA08f8b8c8 __asm__("d_09d76fb8");
extern const CHBTraceArg argB08f8b8c8 __asm__("d_09d76fa8");
extern const char msgInfo08f8b8c8[] __asm__("s_0993c7f0");
extern const char msgWarn08f8b8c8[] __asm__("s_0993c840");
int setDev08f8b8c8(DevObj *o, int c, const int &t, unsigned char b) __asm__("FUN_08fb2cf4");
int lookup08f8b8c8(int key) __asm__("FUN_08f8b8c8");
int lookup08f8b8c8(int key)
{
    CHBTrace trace(&traceLookup);
    int a = 0;
    int b = 0;
    cmd08f8b8c8.getArg(argA08f8b8c8, a);
    cmd08f8b8c8.getArg(argB08f8b8c8, b);
    DevObj *o = findDev(key);
    if (o) {
        const int t = a;
        trace.info(msgInfo08f8b8c8, conv08f8aba4(a), b);
        setDev08f8b8c8(o, curDev(), t, b);
    } else
        trace.warning(msgWarn08f8b8c8, key);
    return 0;
}

extern CHBTraceCommand cmd08f8aab0 __asm__("d_09d76c08");
extern const CHBTraceArg arg08f8aab0 __asm__("d_09d76bf8");
extern const char msgInfo08f8aab0[] __asm__("s_0993bed4");
extern const char msgWarn08f8aab0[] __asm__("s_0993bf0c");
int setDev08f8aab0(DevObj *o, int c, const CBTDevice &d) __asm__("FUN_08fb32a0");
int lookup08f8aab0(int key) __asm__("FUN_08f8aab0");
int lookup08f8aab0(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    cmd08f8aab0.getArg(arg08f8aab0, addr);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        trace.info(msgInfo08f8aab0, dev.getAddress().c_str());
        setDev08f8aab0(o, curDev(), dev);
    } else
        trace.warning(msgWarn08f8aab0, key);
    return 0;
}

extern CHBTraceCommand cmd08f8bad4 __asm__("d_09d77040");
extern const CHBTraceArg arg08f8bad4 __asm__("d_09d77030");
extern const char msgInfo08f8bad4[] __asm__("s_0993c91c");
extern const char msgWarn08f8bad4[] __asm__("s_0993c960");
int setDev08f8bad4(DevObj *o, int c, const CBTDevice &d) __asm__("FUN_08fb2c0c");
int lookup08f8bad4(int key) __asm__("FUN_08f8bad4");
int lookup08f8bad4(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    cmd08f8bad4.getArg(arg08f8bad4, addr);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        trace.info(msgInfo08f8bad4, dev.getAddress().c_str());
        setDev08f8bad4(o, curDev(), dev);
    } else
        trace.warning(msgWarn08f8bad4, key);
    return 0;
}

extern CHBTraceCommand cmd08f8bbc8 __asm__("d_09d7706c");
extern const CHBTraceArg arg08f8bbc8 __asm__("d_09d7705c");
extern const char msgInfo08f8bbc8[] __asm__("s_0993c9a4");
extern const char msgWarn08f8bbc8[] __asm__("s_0993c9e0");
int setDev08f8bbc8(DevObj *o, int c, const CBTDevice &d) __asm__("FUN_08fb2ba8");
int lookup08f8bbc8(int key) __asm__("FUN_08f8bbc8");
int lookup08f8bbc8(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    cmd08f8bbc8.getArg(arg08f8bbc8, addr);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        trace.info(msgInfo08f8bbc8, dev.getAddress().c_str());
        setDev08f8bbc8(o, curDev(), dev);
    } else
        trace.warning(msgWarn08f8bbc8, key);
    return 0;
}

extern CHBTraceCommand cmd08f8bd34 __asm__("d_09d770b4");
extern const CHBTraceArg arg08f8bd34 __asm__("d_09d770a4");
extern const char msgInfo08f8bd34[] __asm__("s_0993ca88");
extern const char msgWarn08f8bd34[] __asm__("s_0993cac4");
int setDev08f8bd34(DevObj *o, int c, const CBTDevice &d) __asm__("FUN_08fb2b1c");
int lookup08f8bd34(int key) __asm__("FUN_08f8bd34");
int lookup08f8bd34(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    cmd08f8bd34.getArg(arg08f8bd34, addr);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        trace.info(msgInfo08f8bd34, dev.getAddress().c_str());
        setDev08f8bd34(o, curDev(), dev);
    } else
        trace.warning(msgWarn08f8bd34, key);
    return 0;
}

extern CHBTraceCommand cmd08f8af9c __asm__("d_09d76d44");
extern const CHBTraceArg argA08f8af9c __asm__("d_09d76d34");
extern const CHBTraceArg argB08f8af9c __asm__("d_09d76d24");
extern const char msgInfo08f8af9c[] __asm__("s_0993c1dc");
extern const char msgWarn08f8af9c[] __asm__("s_0993c228");
int setDev08f8af9c(DevObj *o, int c, const CBTDevice &d, const CHBString &s) __asm__("FUN_08fb303c");
int lookup08f8af9c(int key) __asm__("FUN_08f8af9c");
int lookup08f8af9c(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    CHBString pin((const char *)0);
    cmd08f8af9c.getArg(argA08f8af9c, addr);
    cmd08f8af9c.getArg(argB08f8af9c, pin);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        trace.info(msgInfo08f8af9c, dev.getAddress().c_str(), pin.c_str());
        setDev08f8af9c(o, curDev(), dev, pin);
    } else
        trace.warning(msgWarn08f8af9c, key);
    return 0;
}

extern CHBTraceCommand cmd08f8b7b4 __asm__("d_09d76f8c");
extern const CHBTraceArg argA08f8b7b4 __asm__("d_09d76f7c");
extern const CHBTraceArg argB08f8b7b4 __asm__("d_09d76f6c");
extern const char msgInfo08f8b7b4[] __asm__("s_0993c760");
extern const char msgWarn08f8b7b4[] __asm__("s_0993c7b0");
int setDev08f8b7b4(DevObj *o, int c, const CBTDevice &d, int f) __asm__("FUN_08fb2d5c");
int lookup08f8b7b4(int key) __asm__("FUN_08f8b7b4");
int lookup08f8b7b4(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    int v = 0;
    cmd08f8b7b4.getArg(argA08f8b7b4, addr);
    cmd08f8b7b4.getArg(argB08f8b7b4, v);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        trace.info(msgInfo08f8b7b4, dev.getAddress().c_str(), v);
        setDev08f8b7b4(o, curDev(), dev, v != 0);
    } else
        trace.warning(msgWarn08f8b7b4, key);
    return 0;
}

extern CHBTraceCommand cmd08f8be28 __asm__("d_09d77100");
extern const CHBTraceArg argA08f8be28 __asm__("d_09d770f0");
extern const CHBTraceArg argB08f8be28 __asm__("d_09d770e0");
extern const CHBTraceArg argC08f8be28 __asm__("d_09d770d0");
extern const char msgInfo08f8be28[] __asm__("s_0993cb04");
extern const char msgWarn08f8be28[] __asm__("s_0993cb58");
int setDev08f8be28(DevObj *o, int c, const CBTDevice &d, const CHBString &s, int f) __asm__("FUN_08fb2a98");
int lookup08f8be28(int key) __asm__("FUN_08f8be28");
int lookup08f8be28(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    CHBString pin((const char *)0);
    int v = 0;
    cmd08f8be28.getArg(argA08f8be28, addr);
    cmd08f8be28.getArg(argB08f8be28, pin);
    cmd08f8be28.getArg(argC08f8be28, v);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        trace.info(msgInfo08f8be28, dev.getAddress().c_str(), pin.c_str(), v);
        setDev08f8be28(o, curDev(), dev, pin, v != 0);
    } else
        trace.warning(msgWarn08f8be28, key);
    return 0;
}

extern CHBTraceCommand cmd08f8b990 __asm__("d_09d77014");
extern const CHBTraceArg argA08f8b990 __asm__("d_09d77004");
extern const CHBTraceArg argB08f8b990 __asm__("d_09d76ff4");
extern const CHBTraceArg argC08f8b990 __asm__("d_09d76fe4");
extern const char msgInfo08f8b990[] __asm__("s_0993c880");
extern const char msgWarn08f8b990[] __asm__("s_0993c8dc");
int conv08f8b990(int v) __asm__("FUN_08f6d1b0");
int setDev08f8b990(DevObj *o, int c, const CBTDevice &d, const int &t, unsigned char b) __asm__("FUN_08fb2c70");
int lookup08f8b990(int key) __asm__("FUN_08f8b990");
int lookup08f8b990(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    int a = 0;
    int b = 0;
    cmd08f8b990.getArg(argA08f8b990, addr);
    cmd08f8b990.getArg(argB08f8b990, a);
    cmd08f8b990.getArg(argC08f8b990, b);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        const int t = a;
        trace.info(msgInfo08f8b990, dev.getAddress().c_str(), conv08f8b990(t), b);
        setDev08f8b990(o, curDev(), dev, t, b);
    } else
        trace.warning(msgWarn08f8b990, key);
    return 0;
}

extern CHBTraceCommand cmd08f8ac6c __asm__("d_09d76ca0");
extern const CHBTraceArg argA08f8ac6c __asm__("d_09d76c90");
extern const CHBTraceArg argB08f8ac6c __asm__("d_09d76c80");
extern const CHBTraceArg argC08f8ac6c __asm__("d_09d76c70");
extern const CHBTraceArg argD08f8ac6c __asm__("d_09d76c60");
extern const char msgInfo08f8ac6c[] __asm__("s_0993bfdc");
extern const char msgWarn08f8ac6c[] __asm__("s_0993c050");
int setDev08f8ac6c(DevObj *o, int c, const CBTDevice &d, const unsigned short &a, const int &t, unsigned char f) __asm__("FUN_08fb3198");
int lookup08f8ac6c(int key) __asm__("FUN_08f8ac6c");
int lookup08f8ac6c(int key)
{
    CHBTrace trace(&traceLookup);
    CHBString addr((const char *)0);
    int a = 0;
    int b = 0;
    int c = 0;
    cmd08f8ac6c.getArg(argA08f8ac6c, addr);
    cmd08f8ac6c.getArg(argB08f8ac6c, a);
    cmd08f8ac6c.getArg(argC08f8ac6c, b);
    cmd08f8ac6c.getArg(argD08f8ac6c, c);
    DevObj *o = findDev(key);
    if (o) {
        CBTDevice dev(addr);
        const int t = b;
        trace.info(msgInfo08f8ac6c, dev.getAddress().c_str(), a, conv08f8b990(t), c);
        setDev08f8ac6c(o, curDev(), dev, a, t, c);
    } else
        trace.warning(msgWarn08f8ac6c, key);
    return 0;
}
