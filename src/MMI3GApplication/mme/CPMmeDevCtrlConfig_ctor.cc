/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 fopen=0x0804b778 fclose=0x0804b98c getenv=0x08049494 _ZN19CPMmeDevCtrlConfigC1Ev=0x085fd2f8 _ZN18CPMmeDevCtrlConfigC1Ev=0x085fd2f8 _ZN17CMmeDevCtrlConfigC2Ev=0x083e7828 _ZTV18CPMmeDevCtrlConfig=0x0959c020 */
#include "CHBString.h"
#include "CHBTrace.h"

struct FILE;

extern "C" {
FILE *fopen(const char *name, const char *mode);
int fclose(FILE *file);
const char *getenv(const char *name);
}

class CMmeDevCtrlConfig {
public:
    CMmeDevCtrlConfig();
    virtual ~CMmeDevCtrlConfig();
    void setName(const char *name) __asm__("FUN_083e75e8");
    void setSlot(unsigned char slot) __asm__("FUN_083e7624");
    void setEnabled(int isEnabled) __asm__("FUN_083e7636");
    void setPriority(unsigned char slot, int isEnabled, int event, int priority) __asm__("FUN_083e7b00");
    void setDevice(const char *device) __asm__("FUN_083e7440");
    void setDatabasePath(const char *path) __asm__("FUN_083e747c");
    void setTemporaryPath(const char *path) __asm__("FUN_083e74b8");
    void setDatabaseConfig(const char *config) __asm__("FUN_083e74f4");
    void setDatabaseName(int index, const char *name) __asm__("FUN_083e7530");
    void setCharacterData(const char *file) __asm__("FUN_083e75d0");
    void setCharacterDataUsed(int isUsed) __asm__("FUN_083e7688");
};

class CPMmeDevCtrlConfig : public CMmeDevCtrlConfig {
public:
    CPMmeDevCtrlConfig();
    virtual ~CPMmeDevCtrlConfig();
};

extern const CHBTraceInfo traceConfig __asm__("d_09ce2b9c");
extern const unsigned char deviceSlot __asm__("d_0998d8a4");
extern const char *const basicVariantFile __asm__("d_09a383c0");
extern const char *const variant9304File __asm__("d_09a383bc");
extern const char sName[] __asm__("s_0959bf10");
extern const char sRead[] __asm__("s_0959bf1c");
extern const char sBasic[] __asm__("s_0959bf20");
extern const char s9304[] __asm__("s_0959bf48");
extern const char s9308[] __asm__("s_0959bf6c");
extern const char sDevice[] __asm__("s_0959bf90");
extern const char sDatabasePath[] __asm__("s_0959bfa4");
extern const char sCharacterData[] __asm__("s_0959bfb0");
extern const char sTemporaryPath[] __asm__("s_0959bfc0");
extern const char sSlash[] __asm__("s_0959bfcc");
extern const char sDatabaseName[] __asm__("s_0959bfd0");
extern const char sDatabaseConfig[] __asm__("s_0959bfdc");

CPMmeDevCtrlConfig::CPMmeDevCtrlConfig()
{
    CHBTrace trace(&traceConfig);
    setName(sName);
    setSlot(deviceSlot);
    setEnabled(1);
    setPriority(deviceSlot, 1, 22, 6);
    setPriority(deviceSlot, 1, 84, 6);
    setPriority(deviceSlot, 1, 18, 6);
    setPriority(deviceSlot, 1, 26, 6);
    setPriority(deviceSlot, 1, 28, 6);
    setPriority(deviceSlot, 1, 163, 6);
    setPriority(deviceSlot, 1, 123, 6);
    setPriority(deviceSlot, 1, 113, 6);
    setPriority(deviceSlot, 1, 112, 6);
    setPriority(deviceSlot, 1, 111, 6);
    setPriority(deviceSlot, 1, 114, 6);
    setPriority(deviceSlot, 1, 115, 6);
    setPriority(deviceSlot, 1, 116, 6);
    setPriority(deviceSlot, 1, 117, 6);
    setPriority(deviceSlot, 1, 118, 6);
    setPriority(deviceSlot, 1, 119, 6);
    setPriority(deviceSlot, 1, 120, 6);
    setPriority(deviceSlot, 1, 121, 6);
    setPriority(deviceSlot, 1, 122, 6);
    setPriority(deviceSlot, 1, 91, 6);
    setPriority(deviceSlot, 1, 92, 6);
    setPriority(deviceSlot, 1, 93, 6);
    setPriority(deviceSlot, 1, 14, 6);
    setPriority(deviceSlot, 1, 95, 6);
    setPriority(deviceSlot, 1, 96, 6);
    FILE *file = fopen(basicVariantFile, sRead);
    if (file) {
        trace.info(sBasic);
        setPriority(deviceSlot, 1, 17, 2);
        fclose(file);
    } else {
        file = fopen(variant9304File, sRead);
        if (file) {
            trace.info(s9304);
            setPriority(deviceSlot, 1, 17, 1);
            fclose(file);
        } else {
            trace.info(s9308);
            setPriority(deviceSlot, 1, 17, 2);
        }
    }
    setPriority(deviceSlot, 1, 90, 1);
    setPriority(deviceSlot, 1, 85, 1);
    setPriority(deviceSlot, 1, 27, 7);
    setPriority(deviceSlot, 1, 164, 7);
    setDevice(sDevice);
    CHBString path(getenv(sDatabasePath));
    setCharacterDataUsed(1);
    setCharacterData(sCharacterData);
    setTemporaryPath(sTemporaryPath);
    path.append(sSlash);
    setDatabaseName(3, sDatabaseName);
    setDatabaseConfig(sDatabaseConfig);
    setDatabasePath(path.c_str());
}
