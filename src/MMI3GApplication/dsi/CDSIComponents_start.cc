/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_startTrace __asm__("d_09cf5d90");
extern const char s_notFound[] __asm__("s_095d33b4");
extern const char s_anyVersion[] __asm__("d_095d33dc");
extern const char s_matchDisabled[] __asm__("s_095d33e0");
extern const char s_versionFormat[] __asm__("s_095d3430");
extern const char s_matchFailed[] __asm__("s_095d3440");
extern const char s_minorDiffers[] __asm__("s_095d3494");
extern const char s_versionDiffers[] __asm__("s_095d3514");
extern const char s_started[] __asm__("s_095d3590");

extern "C" int sscanf(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

struct CDSIComponent {
    const char *version() __asm__("FUN_086fd618");
    const char *name() __asm__("FUN_086fd3e8");
    int start() __asm__("FUN_086fd4c0");
};

struct CDSIComponents {
    CDSIComponent *find(short type, short instance) __asm__("FUN_086f9c0c");
    void start(const short *type, const int *instance, const CHBString &version) __asm__("FUN_086f9d44");
};

void CDSIComponents::start(const short *type, const int *instance, const CHBString &version)
{
    CHBTrace trace(&s_startTrace);
    CDSIComponent *component = find(*type, *instance);
    if (!component) {
        trace.error(s_notFound, *type, *instance);
        return;
    }
    CHBString own(component->version());
    if (version == CHBString(s_anyVersion)) {
        do {
            trace.error(s_matchDisabled, component->name(), *instance, own.c_str(), version.c_str());
        } while (0);
    } else if (own != version) {
        int major = 0, minor = 0, generation = 0, release = 0, build = 0;
        sscanf(version.c_str(), s_versionFormat, &major, &minor, &generation, &release, &build);
        int ownMajor = 0, ownMinor = 0, ownGeneration = 0, ownRelease = 0, ownBuild = 0;
        sscanf(own.c_str(), s_versionFormat, &ownMajor, &ownMinor, &ownGeneration, &ownRelease, &ownBuild);
        if (major != ownMajor || generation != ownGeneration || release != ownRelease) {
            do {
                trace.error(s_matchFailed, component->name(), *instance, own.c_str(), version.c_str());
            } while (0);
            return;
        }
        if (minor != ownMinor || build != ownBuild)
            trace.warning(s_minorDiffers, component->name(), *instance, own.c_str(), version.c_str());
        else
            trace.warning(s_versionDiffers, component->name(), *instance, own.c_str(), version.c_str());
    }
    trace.info(s_started, component->name());
    component->start();
}
