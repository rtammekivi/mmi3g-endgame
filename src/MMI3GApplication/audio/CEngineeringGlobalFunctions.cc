/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTrace9isEnabledEj=0x080796b0 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 __udivdi3_i4=0x0804c428 */
#include "CHBTrace.h"
#include "CHBString.h"
typedef struct _FILE FILE;
extern "C" {
FILE *fopen(const char *, const char *) __asm__("FUN_0804b778");
int fclose(FILE *) __asm__("FUN_0804b98c");
char *fgets(char *, int, FILE *) __asm__("FUN_080497a4");
int filePuts(const char *, FILE *) __asm__("FUN_0804ce38");
}
extern const CHBTraceInfo traceCopyComponent __asm__("d_09d7e388");
extern const CHBTraceInfo traceCreateEmptyFile __asm__("d_09d7e37c");
extern const char modeRead[] __asm__("s_0998d8d0");
extern const char modeWrite[] __asm__("s_0998d8e8");
extern const char msgCantOpenSource[] __asm__("s_0998d8d4");
extern const char msgCantOpenDest[] __asm__("s_0998d8ec");
extern const char msgDet1[] __asm__("s_0998d908");
extern const char strSlash[] __asm__("s_0998d914");
extern const char msgDet2[] __asm__("s_0998d918");
extern const char msgDet3[] __asm__("s_0998d924");
extern const char msgCantCreate[] __asm__("s_0998d930");

bool copyComponent(const char *src, const char *dst) __asm__("FUN_09078718");
bool copyComponent(const char *src, const char *dst)
{
    CHBTrace trace(&traceCopyComponent);
    char buf[256];
    FILE *in = fopen(src, modeRead);
    if (!in) {
        trace.info(msgCantOpenSource, src);
        return false;
    }
    FILE *out = fopen(dst, modeWrite);
    if (!out) {
        fclose(in);
        trace.info(msgCantOpenDest, dst);
        return false;
    }
    while (fgets(buf, 256, in))
        filePuts(buf, out);
    fclose(out);
    fclose(in);
    return true;
}

bool createEmptyFile(const CHBString &name, const CHBString &dir) __asm__("FUN_090787f4");
bool createEmptyFile(const CHBString &name, const CHBString &dir)
{
    CHBTrace trace(&traceCreateEmptyFile);
    CHBString path(dir);
    if (trace.isEnabled(64))
        trace.debug(msgDet1, path.c_str());
    if (path.at(path.length() - 1) != '/') {
        path.append(strSlash);
        if (trace.isEnabled(64))
            trace.debug(msgDet2, path.c_str());
    }
    path.append(name);
    if (trace.isEnabled(64))
        trace.debug(msgDet3, path.c_str());
    FILE *f = fopen(path.c_str(), modeWrite);
    if (!f) {
        if (trace.isEnabled(64))
            trace.debug(msgCantCreate, name.c_str());
        return false;
    }
    fclose(f);
    return true;
}

extern "C" int remove(const char *) __asm__("FUN_08049c04");
extern const CHBTraceInfo traceRemoveFile __asm__("d_09d7e370");
extern const char msgDeleteError[] __asm__("s_0998d954");
extern const char msgDeleted[] __asm__("s_0998d96c");
bool removeFile(const CHBString &name, const CHBString &dir) __asm__("FUN_09078924");
bool removeFile(const CHBString &name, const CHBString &dir)
{
    CHBTrace trace(&traceRemoveFile);
    CHBString path(dir);
    if (trace.isEnabled(64))
        trace.debug(msgDet1, path.c_str());
    if (path.at(path.length() - 1) != '/') {
        path.append(strSlash);
        if (trace.isEnabled(64))
            trace.debug(msgDet2, path.c_str());
    }
    path.append(name);
    if (trace.isEnabled(64))
        trace.debug(msgDet3, path.c_str());
    if (remove(path.c_str()) == -1) {
        if (trace.isEnabled(64))
            trace.debug(msgDeleteError, path.c_str());
        return false;
    }
    if (trace.isEnabled(64))
        trace.debug(msgDeleted, path.c_str());
    return true;
}

extern "C" {
int ClockId(int pid, int tid) __asm__("FUN_0804ca2c");
int ClockTime(int id, const unsigned long long *nw, unsigned long long *old) __asm__("FUN_0804aa74");
unsigned delay(unsigned ms) __asm__("FUN_0804be08");
}
extern const CHBTraceInfo traceGetCPUUsage __asm__("d_09d7e34c");
extern const char msgCPUUsage[] __asm__("s_0998d9ac");
unsigned getCPUUsage(unsigned ms) __asm__("FUN_09078bc4");
unsigned getCPUUsage(unsigned ms)
{
    CHBTrace trace(&traceGetCPUUsage);
    int id = ClockId(1, 1);
    unsigned long long idle0, total0, idle1, total1;
    idle0 = 0;
    idle1 = 0;
    total0 = 0;
    total1 = 0;
    ClockTime(id, 0, &idle0);
    ClockTime(2, 0, &total0);
    delay(ms);
    ClockTime(id, 0, &idle1);
    ClockTime(2, 0, &total1);
    unsigned long long usage = ((total1 - total0) - (idle1 - idle0)) * 100 / (total1 - total0);
    trace.info(msgCPUUsage, usage);
    return usage;
}

extern const CHBTraceInfo traceGetCRC16 __asm__("d_09d7e358");
unsigned short getCRC16(unsigned short crc, const unsigned char *buf, unsigned int len) __asm__("FUN_09078b24");
unsigned short getCRC16(unsigned short init, const unsigned char *buf, unsigned int len)
{
    CHBTrace trace(&traceGetCRC16);
    unsigned short crc = init;
    if (!buf)
        return init;
    for (unsigned short i = 0; i < len; i++) {
        unsigned short b = buf[i] << 8;
        for (unsigned short k = 0; k < 8; k++) {
            if ((crc ^ b) & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
            b <<= 1;
        }
    }
    return crc;
}

extern const CHBTraceInfo traceFileExists __asm__("d_09d7e364");
extern const char msgFileExists[] __asm__("s_0998d988");
extern "C" int access(const char *path, int mode) __asm__("FUN_0804c620");
bool fileExists(const CHBString &name, const CHBString &dir) __asm__("FUN_09078a5c");
bool fileExists(const CHBString &name, const CHBString &dir)
{
    CHBTrace trace(&traceFileExists);
    CHBString path(dir);
    if (path.at(path.length() - 1) != '/')
        path.append(strSlash);
    path.append(name);
    int r = access(path.c_str(), 0);
    if (trace.isEnabled(64))
        trace.debug(msgFileExists, path.c_str(), r);
    return r != -1;
}
