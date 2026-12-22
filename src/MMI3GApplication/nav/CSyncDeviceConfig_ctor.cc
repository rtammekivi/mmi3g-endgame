/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV17CSyncDeviceConfig=0x0940d150 _ZN17CSyncDeviceConfigC2EiPKciRK14CSyncSourceMap=0x081cbcec _ZN18CSyncFblockFactoryC2Ev=0x081cbc8c _ZN14CSyncSourceMapC1ERKS_=0x081c4e1c _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 */
#include "CNavDeviceSourceSinkCtrl.h"

class CHBStringList {
public:
    CHBStringList();
    ~CHBStringList();
    int indexOf(const CHBString &value) const __asm__("FUN_080af8b8");
    void append(const CHBString &value) __asm__("FUN_08064d54");

private:
    int m_0[4];
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char configFile[] __asm__("s_0940e6b4");

CSyncDeviceConfig::CSyncDeviceConfig(int id, const char *proxy, int flags, const CSyncSourceMap &sources)
    : m_id(id), m_proxy(proxy), m_flags(flags), m_sources(sources)
{
    CHBStringList names;
    for (int i = 0; i < sources.size(); i++) {
        if (names.indexOf(sources.valueAt(i).name()) != -1)
            hbAssertFailed(38, configFile);
        else
            names.append(sources.valueAt(i).name());
    }
}
