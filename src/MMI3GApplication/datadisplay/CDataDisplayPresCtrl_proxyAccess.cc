/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CDataDisplayProxy {
public:
    void setNotification(unsigned int fktId, void *listener) __asm__("FUN_091720d0");
};

class CDataDisplayBlockProxy {
public:
    void setBlocked(int on) __asm__("FUN_09173e3c");
};

CDataDisplayProxy *getDataDisplayProxy(const char *name) __asm__("FUN_09172044");
CDataDisplayBlockProxy *getDataDisplayBlockProxy(const char *name) __asm__("FUN_09173d68");
void hbReadInt(const void *key, const void *section, int *value) __asm__("FUN_0807c07c");

extern CDataDisplayProxy *g_ddProxy __asm__("d_09a5028c");
extern CDataDisplayBlockProxy *g_ddBlockProxy __asm__("d_09a50288");
extern int g_ddBlockedElements __asm__("d_09a50290");
extern char g_ddListener[] __asm__("d_09d00980");
extern const char g_ddBlockKey[] __asm__("d_09d00cdc");
extern const char g_ddBlockSection[] __asm__("d_09d00ccc");
extern const char g_ddBlockCountKey[] __asm__("d_09d00c94");
extern const char g_ddBlockCountSection[] __asm__("d_09d00c84");

extern const CHBTraceInfo traceSetNotification __asm__("d_09d00df4");
extern const CHBTraceInfo traceBlockMost __asm__("d_09d00de8");
extern const CHBTraceInfo traceUnblockMost __asm__("d_09d00ddc");

extern const char strProxyName[] __asm__("s_09699870");
extern const char strSetNotification[] __asm__("s_09699884");
extern const char strNoProxy[] __asm__("s_0969989c");
extern const char strBlockMost[] __asm__("s_096998ac");
extern const char strBlockMostNoProxy[] __asm__("s_096998d0");
extern const char strUnblockMost[] __asm__("s_09699900");
extern const char strUnblockMostNoProxy[] __asm__("s_09699918");

int ddCheckProxy() __asm__("FUN_088bd8d4");
int ddCheckBlockProxy() __asm__("FUN_088bd90c");
int ddSetNotification() __asm__("FUN_088bd944");
int ddApplyBlockSetting() __asm__("FUN_088bda3c");
int ddBlockMost() __asm__("FUN_088bdac8");
int ddUnblockMost() __asm__("FUN_088bdb48");

int ddCheckProxy()
{
    if (g_ddProxy == 0)
        g_ddProxy = getDataDisplayProxy(strProxyName);
    return g_ddProxy != 0;
}

int ddCheckBlockProxy()
{
    if (g_ddBlockProxy == 0)
        g_ddBlockProxy = getDataDisplayBlockProxy(strProxyName);
    return g_ddBlockProxy != 0;
}

int ddSetNotification()
{
    CHBTrace trace(&traceSetNotification);
    if (ddCheckProxy() == 1) {
        trace.info(strSetNotification);
        g_ddProxy->setNotification(0xc0000000, g_ddListener);
        g_ddProxy->setNotification(0xc0000001, g_ddListener);
        g_ddProxy->setNotification(0xc0000002, g_ddListener);
        g_ddProxy->setNotification(0xc0000006, g_ddListener);
        g_ddProxy->setNotification(0xc0000003, g_ddListener);
        g_ddProxy->setNotification(0xc0000004, g_ddListener);
        g_ddProxy->setNotification(0xc0000005, g_ddListener);
    } else {
        trace.info(strNoProxy);
    }
    return 0;
}

int ddApplyBlockSetting()
{
    if (ddCheckBlockProxy() == 1) {
        int value = 0;
        hbReadInt(g_ddBlockKey, g_ddBlockSection, &value);
        if (value == 1)
            g_ddBlockProxy->setBlocked(1);
        else
            g_ddBlockProxy->setBlocked(0);
    }
    return 0;
}

int ddBlockMost()
{
    CHBTrace trace(&traceBlockMost);
    if (ddCheckProxy() == 1) {
        hbReadInt(g_ddBlockCountKey, g_ddBlockCountSection, &g_ddBlockedElements);
        trace.info(strBlockMost, g_ddBlockedElements);
    } else {
        trace.info(strBlockMostNoProxy);
    }
    return 0;
}

int ddUnblockMost()
{
    CHBTrace trace(&traceUnblockMost);
    if (ddCheckProxy() == 1) {
        g_ddBlockedElements = 0;
        trace.info(strUnblockMost);
    } else {
        trace.info(strUnblockMostNoProxy);
    }
    return 0;
}
