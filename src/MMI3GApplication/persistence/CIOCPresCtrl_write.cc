/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceWriteString __asm__("d_09d0317c");
extern const CHBTraceInfo traceWriteBuffer __asm__("d_09d03194");
extern const CHBTraceInfo traceWriteInt __asm__("d_09d031ac");
extern const char textWriteString[] __asm__("s_096b98bc");
extern const char textWriteBuffer[] __asm__("s_096b9918");
extern const char textWriteInt[] __asm__("s_096b997c");
extern const char textWrongReadKey[] __asm__("s_096b98e8");
extern const char textWrongWriteKey[] __asm__("s_096b99b0");

void CIOCPresCtrl::requestWriteString(const long long &key, const CHBString &text)
{
    CHBTrace trace(&traceWriteString);
    trace.info(textWriteString, key);
    if (key >= 0x100000 && key <= 0x1fffff) {
        persistence()->requestWriteString(key, text);
    } else if (key >= 0x300000 && key <= 0x300019) {
        onOff()->requestWriteString(key, text);
    } else if (key >= 0x400000 && key <= 0x400008) {
        gateway()->requestWriteString(key, text);
    } else if (key >= 0x500000 && key <= 0x50000a) {
        front()->requestWriteString(key, text);
    } else {
        trace.warning(textWrongReadKey);
        m_stub->responseWriteString(3, key, 2);
    }
}

void CIOCPresCtrl::requestWriteBuffer(const long long &key, const CPersistenceData &data)
{
    CHBTrace trace(&traceWriteBuffer);
    trace.info(textWriteBuffer, key);
    if (key >= 0x100000 && key <= 0x1fffff) {
        persistence()->requestWriteBuffer(key, data);
    } else if (key >= 0x300000 && key <= 0x300019) {
        onOff()->requestWriteBuffer(key, data);
    } else if (key >= 0x400000 && key <= 0x400008) {
        gateway()->requestWriteBuffer(key, data);
    } else if (key >= 0x500000 && key <= 0x50000a) {
        front()->requestWriteBuffer(key, data);
    } else {
        trace.warning(textWrongReadKey);
        m_stub->responseWriteBuffer(3, key, 2);
    }
}

void CIOCPresCtrl::requestWriteInt(const long long &key, const int &value)
{
    CHBTrace trace(&traceWriteInt);
    trace.info(textWriteInt, key, value);
    if (key >= 0x100000 && key <= 0x1fffff) {
        persistence()->requestWriteInt(key, value);
    } else if (key >= 0x300000 && key <= 0x300019) {
        onOff()->requestWriteInt(key, value);
    } else if (key >= 0x400000 && key <= 0x400008) {
        gateway()->requestWriteInt(key, value);
    } else if (key >= 0x500000 && key <= 0x50000a) {
        front()->requestWriteInt(key, value);
    } else if (key == 37) {
        hardwareVersionMU()->requestWriteInt(key, value);
    } else if (key >= 0x10000 && key <= 0x1ffff) {
        lin()->requestWriteInt(key, value);
    } else {
        trace.warning(textWrongWriteKey);
        m_stub->responseWriteInt(3, key, 2);
    }
}
