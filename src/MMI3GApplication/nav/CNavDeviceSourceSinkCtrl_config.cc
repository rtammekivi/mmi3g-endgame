/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN14CSyncSourceMapC1Ev=0x081c419c _ZN14CSyncSourceMapC2Ev=0x081c419c _ZN14CSyncSourceMapC1ERKS_=0x081c4e1c _ZN14CSyncSourceMapD1Ev=0x081c412c _ZN11CSyncSourceC1ERK9CHBStringiS2_ihh=0x081c3bcc _ZN11CSyncSourceD1Ev=0x081c3cc4 _ZN17CNavSyncSourceMapC1ERK9CHBStringhi=0x081c46a4 _ZTV20CNavSyncDeviceConfig=0x0940d13c _ZN20CNavSyncDeviceConfigC1EiPKciRK14CSyncSourceMap=0x081c4e30 _ZN17CSyncDeviceConfigC2EiPKciRK14CSyncSourceMap=0x081cbcec */
#include "CNavDeviceSourceSinkCtrl.h"

extern const char navigationSink[] __asm__("s_0940d09c");

CNavSyncSourceMap::CNavSyncSourceMap(const CHBString &name, unsigned char id, int kind)
{
    CHBString sink(navigationSink);
    CSyncSource source(name, kind, sink, 0, 0, 0);
    insert(id, source);
}

CNavSyncDeviceConfig::CNavSyncDeviceConfig(int id, const char *proxy, int flags, const CSyncSourceMap &sources)
    : CSyncDeviceConfig(id, proxy, flags, CSyncSourceMap(sources))
{
}
