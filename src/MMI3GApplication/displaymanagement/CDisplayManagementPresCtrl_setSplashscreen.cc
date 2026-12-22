/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CDisplayManagementPresCtrl.h"

int unlink(const char *path) __asm__("FUN_0804b1e4");
int symlink(const char *target, const char *path) __asm__("FUN_0804b708");
int formatText(char *buffer, const char *format, ...) __asm__("FUN_0804bf58");
int *getErrnoPtr() __asm__("FUN_0804acc0") __attribute__((const));
extern const char *const errorList[] __asm__("d_09a61238");

struct HBOSCalls {
    static int exists(const char *path) __asm__("FUN_085d0d84");
    static int copy(const char *from, const char *to) __asm__("FUN_085d0b34");
};

extern const CHBTraceInfo traceSetSplashscreen __asm__("d_09d01644");
extern const char textCreateLink[] __asm__("s_096a2c18");
extern const char fileGeneric[] __asm__("s_096a2c44");
extern const char nameGeneric[] __asm__("s_096a2c58");
extern const char nameS5[] __asm__("s_096a2c60");
extern const char fileS5[] __asm__("s_096a2c64");
extern const char nameS6[] __asm__("s_096a2c74");
extern const char fileS6[] __asm__("s_096a2c78");
extern const char nameRS[] __asm__("s_096a2c88");
extern const char fileRS[] __asm__("s_096a2c8c");
extern const char nameRS6[] __asm__("s_096a2c9c");
extern const char fileRS6[] __asm__("s_096a2ca0");
extern const char nameS4[] __asm__("s_096a2cb0");
extern const char fileS4[] __asm__("s_096a2cb4");
extern const char nameS[] __asm__("s_096a2cc4");
extern const char fileS[] __asm__("s_096a2cc8");
extern const char linkPath[] __asm__("s_096a2cd8");
extern const char textUnlink[] __asm__("s_096a2cf8");
extern const char formatPath[] __asm__("s_096a2d38");
extern const char textSetting[] __asm__("s_096a2d50");
extern const char textSymlink[] __asm__("s_096a2da0");
extern const char backupPath[] __asm__("s_096a2df8");
extern const char textBackup[] __asm__("s_096a2e1c");
extern const char textNotAble[] __asm__("s_096a2e6c");
extern const char textLinkBackup[] __asm__("s_096a2edc");
extern const char textCritical[] __asm__("s_096a2efc");

enum ESplashscreen {
    SPLASHSCREEN_GENERIC,
    SPLASHSCREEN_S5,
    SPLASHSCREEN_S6,
    SPLASHSCREEN_RS,
    SPLASHSCREEN_RS6,
    SPLASHSCREEN_S4,
    SPLASHSCREEN_S
};

void CDisplayManagementPresCtrl::setSplashscreen()
{
    CHBTrace trace(&traceSetSplashscreen);
    int splashscreen;
    switch (m_lineCoding) {
    case 2:
        switch (m_modelCoding) {
        case 2:
        case 3:
            splashscreen = SPLASHSCREEN_S6;
            break;
        case 6:
            switch (m_derivatCoding) {
            case 0:
            case 1:
            case 5:
                splashscreen = SPLASHSCREEN_S4;
                break;
            case 2:
            case 3:
            case 4:
                splashscreen = SPLASHSCREEN_S5;
                break;
            default:
                splashscreen = SPLASHSCREEN_S;
                break;
            }
            break;
        case 0:
            splashscreen = SPLASHSCREEN_GENERIC;
            break;
        default:
            splashscreen = SPLASHSCREEN_S;
            break;
        }
        break;
    case 3:
        switch (m_modelCoding) {
        case 2:
        case 3:
            splashscreen = SPLASHSCREEN_RS6;
            break;
        default:
            splashscreen = SPLASHSCREEN_RS;
            break;
        }
        break;
    default:
        splashscreen = SPLASHSCREEN_GENERIC;
        break;
    }
    trace.info(textCreateLink);
    const char *file = fileGeneric;
    const char *name = nameGeneric;
    switch (splashscreen) {
    case SPLASHSCREEN_S5:
        name = nameS5;
        file = fileS5;
        break;
    case SPLASHSCREEN_S6:
        name = nameS6;
        file = fileS6;
        break;
    case SPLASHSCREEN_RS:
        name = nameRS;
        file = fileRS;
        break;
    case SPLASHSCREEN_RS6:
        name = nameRS6;
        file = fileRS6;
        break;
    case SPLASHSCREEN_S4:
        name = nameS4;
        file = fileS4;
        break;
    case SPLASHSCREEN_S:
        name = nameS;
        file = fileS;
        break;
    }
    int result = unlink(linkPath);
    if (result)
        trace.warning(textUnlink, result);
    char path[128];
    formatText(path, formatPath, file);
    if (HBOSCalls::exists(path) == 1) {
        trace.info(textSetting, name, m_lineCoding, m_modelCoding, m_derivatCoding);
        result = symlink(path, linkPath);
        if (result) {
            trace.error(textSymlink, result, *getErrnoPtr(), errorList[*getErrnoPtr()]);
            requestCheckSetSplashscreenFailed(0);
            return;
        }
        if (!HBOSCalls::copy(path, backupPath)) {
            trace.error(textBackup);
            requestCheckSetSplashscreenFailed(0);
            return;
        }
    } else {
        trace.error(textNotAble, name, m_lineCoding, m_modelCoding, m_derivatCoding, path);
        if (HBOSCalls::exists(backupPath)) {
            trace.error(textLinkBackup);
            result = symlink(path, linkPath);
            if (result)
                trace.error(textSymlink, result, *getErrnoPtr(), errorList[*getErrnoPtr()]);
        } else {
            trace.error(textCritical);
        }
        requestCheckSetSplashscreenFailed(0);
        return;
    }
    responseSplashscreenSet();
}
