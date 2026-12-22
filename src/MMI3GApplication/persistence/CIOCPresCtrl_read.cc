/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceReadString __asm__("d_09d03170");
extern const CHBTraceInfo traceReadInt __asm__("d_09d031a0");
extern const char textReadString[] __asm__("s_096b9944");
extern const char textInvalidKey[] __asm__("s_096b9970");
extern const char textReadInt[] __asm__("s_096b99e0");
extern const char textWrongReadKey[] __asm__("s_096b98e8");

void CIOCPresCtrl::requestReadString(const long long &key)
{
    CHBTrace trace(&traceReadString);
    trace.info(textReadString, key);
    if (key >= 0x100000 && key <= 0x1fffff) {
        persistence()->requestReadString(key);
    } else if (key >= 0x300000 && key <= 0x300019) {
        onOff()->requestReadString(key);
    } else if (key >= 0x400000 && key <= 0x400008) {
        gateway()->requestReadString(key);
    } else if (key >= 0x500000 && key <= 0x50000a) {
        front()->requestReadString(key);
    } else if (key >= 0x10000 && key <= 0x1ffff) {
        lin()->requestReadString(key);
    } else if (key == 2) {
        bootloaderIOC()->requestReadString(key);
    } else if (key == 1) {
        softwareApplication()->requestReadString(key);
    } else if (key == 38) {
        versionMostData()->requestReadString(key);
    } else if (key == 39) {
        versionMostData()->requestReadString(key);
    } else {
        CHBString text(textInvalidKey);
        trace.warning(textWrongReadKey);
        m_stub->responseReadString(3, key, text, 2);
    }
}

void CIOCPresCtrl::requestReadInt(const long long &key)
{
    CHBTrace trace(&traceReadInt);
    trace.info(textReadInt, key);
    if (key == 4) {
        softwareVersionMU()->requestReadInt(key);
    } else if (key >= 0x100000 && key <= 0x1fffff) {
        persistence()->requestReadInt(key);
    } else if (key >= 0x300000 && key <= 0x300019) {
        onOff()->requestReadInt(key);
    } else if (key >= 0x400000 && key <= 0x400008) {
        gateway()->requestReadInt(key);
    } else if (key >= 0x500000 && key <= 0x50000a) {
        front()->requestReadInt(key);
    } else if (key >= 0x10000 && key <= 0x1ffff) {
        lin()->requestReadInt(key);
    } else if (key == 35) {
        hardwareVersionIOC()->requestReadInt(key);
    } else if (key == 36) {
        softwareVersionIOC()->requestReadInt(key);
    } else {
        trace.warning(textWrongReadKey);
        m_stub->responseReadInt(3, key, 0, 2);
    }
}
