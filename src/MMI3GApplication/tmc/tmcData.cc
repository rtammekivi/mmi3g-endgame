/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "tmcDriver.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textHolding[] __asm__("s_0942f690");
extern const char textWrongMagic[] __asm__("s_0942f6b4");
extern const char textWrongMagic2[] __asm__("s_0942f6e8");
extern const char textSetMagic[] __asm__("s_0942f708");
extern const char textTooSmall[] __asm__("s_0942f728");
extern const char textDataFailed[] __asm__("s_0942f7f4");
extern const char textSharedMemoryFailed[] __asm__("s_0942f760");
extern const char textRouteFailed[] __asm__("s_0942f78c");
extern const char textScoutFailed[] __asm__("s_0942f7ac");
extern const char textTunerFailed[] __asm__("s_0942f7d4");

enum { TmcMagic = 0x544d4331, TmcMagic2 = 0xabb2bcce };

class CTmcVersionInfo {
public:
    void load() __asm__("FUN_082585d4");
    int version(int database) __asm__("FUN_0825879c");

private:
    char m_text[524];
};

extern int tmcLastCheckCounter __asm__("d_09a32bf4");
extern int tmcTableVersion __asm__("d_09a32bf0");

int tmcGetTableVersion() __asm__("FUN_08261868");
void tmcInitSharedData(int restarted) __asm__("FUN_082619a4");
int tmcInitStorage(char *base, unsigned offset, unsigned size, int restarted, int fresh, unsigned *used) __asm__("FUN_08250080");
int tmcInitMessageData(char *base, unsigned offset, unsigned size, int restarted, int fresh, unsigned *used) __asm__("FUN_08258ce8");
int tmcEventClass(int code) __asm__("FUN_08261bbc");
int tmcStartModules(int stage, int restarted) __asm__("FUN_08261c00");
int tmcInitData(int restarted) __asm__("FUN_08261cd4");
int tmcInitSharedMemory() __asm__("FUN_08258c78");
int tmcInitRoute(int stage, int restarted) __asm__("FUN_08263de4");
int tmcInitScout(int stage, int restarted) __asm__("FUN_0824cbac");
int tmcInitTuner(int stage, int restarted) __asm__("FUN_0826d1ac");
void tmcInitScoutData(int restarted) __asm__("FUN_0824d7d0");
int tmcInitDatabase(int restarted) __asm__("FUN_08252ff8");
int tmcInitClock(int restarted) __asm__("FUN_08261dac");
void tmcInitTables(int restarted) __asm__("FUN_08257bb8");

int tmcGetTableVersion()
{
    int version;
    CTmcVersionInfo info;
    int counter = tmcDbmCheckCounter();
    if (counter >= 0) {
        if (counter != tmcLastCheckCounter) {
            tmcLastCheckCounter = counter;
            info.load();
            tmcTableVersion = info.version(1);
        }
        version = tmcTableVersion;
    } else {
        version = -1;
    }
    return version;
}

unsigned tmcReadWord(const char *data, unsigned size, unsigned offset)
{
    unsigned value = 0xffffffff;
    if (!data)
        return value;
    if (offset + 4 > size)
        return value;
    if (offset & 3)
        return value;
    return ((const unsigned *)data)[offset / 4];
}

int tmcWriteWord(char *data, unsigned size, unsigned offset, unsigned value)
{
    if (!data)
        return -1;
    if (offset + 4 > size)
        return -1;
    if (offset & 3)
        return -1;
    ((unsigned *)data)[offset / 4] = value;
    return 0;
}

unsigned tmcAlign(unsigned size)
{
    return (size + 3) & ~3u;
}

void tmcInitSharedData(int restarted)
{
    char *base;
    unsigned size;
    unsigned used;
    navSharedMemory(8, &base, &size);
    if (base && size >= 12) {
        int fresh = 0;
        unsigned end = tmcReadWord(base, size, 4);
        navTrace(&tmcNotice, textHolding, base, size);
        unsigned magic = tmcReadWord(base, size, 0);
        if (magic != TmcMagic) {
            navTrace(&tmcInfo, textWrongMagic, magic, TmcMagic);
            fresh = 1;
        } else if (tmcReadWord(base, size, end) != TmcMagic2) {
            navTrace(&tmcInfo, textWrongMagic2);
            fresh = 1;
        }
        unsigned offset = tmcAlign(8);
        tmcInitDriverData(base, offset, size, restarted, fresh, &used);
        offset += tmcAlign(used);
        tmcInitStorage(base, offset, size, restarted, fresh, &used);
        offset += tmcAlign(used);
        tmcInitMessageData(base, offset, size, restarted, fresh, &used);
        offset += tmcAlign(used);
        if (fresh || tmcReadWord(base, size, 0) != TmcMagic)
            tmcWriteWord(base, size, 0, TmcMagic);
        if (fresh || (offset != end || tmcReadWord(base, size, offset) != TmcMagic2)) {
            navTrace(&tmcInfo, textSetMagic, offset);
            tmcWriteWord(base, size, 4, offset);
            tmcWriteWord(base, size, offset, TmcMagic2);
        }
    } else {
        navTrace(&tmcError, textTooSmall, base, 12, size);
    }
}

int tmcEventClass(int code)
{
    switch (code) {
    case 23 ... 73:
        return 22;
    case 114 ... 126:
        return 78;
    case 14 ... 16:
        return 13;
    default:
        return code;
    }
}

int tmcStartModules(int stage, int restarted)
{
    int errors = 0;
    int result = tmcInitSharedMemory();
    if (result < 0) {
        navTrace(&tmcError, textSharedMemoryFailed, stage, result);
        if (stage)
            return result;
        errors--;
    }
    result = tmcInitRoute(stage, restarted);
    if (result < 0) {
        navTrace(&tmcError, textRouteFailed, stage, result);
        if (stage)
            return result;
        errors--;
    }
    result = tmcInitScout(stage, restarted);
    if (result < 0) {
        navTrace(&tmcError, textScoutFailed, stage, result);
        if (stage)
            return result;
        errors--;
    }
    result = tmcInitTuner(stage, restarted);
    if (result < 0) {
        navTrace(&tmcError, textTunerFailed, stage, result);
        if (stage)
            return result;
        errors--;
    }
    return errors;
}

int tmcInitData(int restarted)
{
    tmcInitTrace(restarted);
    tmcInitSharedData(restarted);
    tmcInitScoutData(restarted);
    if (tmcInitDatabase(restarted) < 0) {
        navTrace(&tmcInfo, textDataFailed);
        return -111;
    }
    tmcInitClock(restarted);
    tmcInitTables(restarted);
    return tmcStartModules(0, restarted);
}
