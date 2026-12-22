/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceWriteBuffer __asm__("d_09d02f3c");
extern const CHBTraceInfo traceWriteString __asm__("d_09d02f24");
extern const CHBTraceInfo traceWriteArray __asm__("d_09d02f0c");
extern const char textWriteBuffer[] __asm__("s_096b14c8");
extern const char textBufferSize[] __asm__("s_096b150c");
extern const char textWriteString[] __asm__("s_096b1440");
extern const char textWriteArray[] __asm__("s_096b13bc");

void CPersistencePresCtrl::requestWriteArray(const int &nameSpace, const long long &key, const CPersistenceIntArray &data)
{
    CHBTrace trace(&traceWriteArray);
    trace.info(textWriteArray, nameSpace, key);
    if (data.size() == 0) {
        responseWriteArray(nameSpace, key, 5);
        return;
    }
    switch (nameSpace) {
    case 1:
        engineering()->requestWriteArray(key, data);
        break;
    case 2:
        responseWriteArray(nameSpace, key, 1);
        break;
    case 3:
        database()->requestWriteInt(4, 1, int(++m_iocWriteCount));
        ioc()->requestWriteArray(key, data);
        break;
    case 5:
        irc()->requestWriteArray(key, data);
        break;
    case 6:
        rac()->requestWriteArray(key, data);
        break;
    case 7:
        responseWriteArray(nameSpace, key, 1);
        break;
    default:
        database()->requestWriteArray(nameSpace, key, data);
        break;
    }
}

void CPersistencePresCtrl::requestWriteString(const int &nameSpace, const long long &key, const CHBString &text)
{
    CHBTrace trace(&traceWriteString);
    trace.info(textWriteString, nameSpace, key);
    switch (nameSpace) {
    case 1:
        engineering()->requestWriteString(key, text);
        break;
    case 2:
        dtc()->requestWriteString(key, text);
        break;
    case 3:
        database()->requestWriteInt(4, 1, int(++m_iocWriteCount));
        ioc()->requestWriteString(key, text);
        break;
    case 5:
        irc()->requestWriteString(key, text);
        break;
    case 6:
        rac()->requestWriteString(key, text);
        break;
    case 7:
        responseWriteString(nameSpace, key, 1);
        break;
    default:
        database()->requestWriteString(nameSpace, key, text);
        break;
    }
}

void CPersistencePresCtrl::requestWriteBuffer(const int &nameSpace, const long long &key, const CPersistenceData &data)
{
    CHBTrace trace(&traceWriteBuffer);
    trace.info(textWriteBuffer, nameSpace, key);
    if (data.size() == 0) {
        responseWriteBuffer(nameSpace, key, 5);
        return;
    }
    if (data.size() > 1000)
        trace.error(textBufferSize, nameSpace, key, data.size());
    switch (nameSpace) {
    case 1:
        engineering()->requestWriteBuffer(key, data);
        break;
    case 2:
        dtc()->requestWriteBuffer(key, data);
        break;
    case 3:
        database()->requestWriteInt(4, 1, int(++m_iocWriteCount));
        ioc()->requestWriteBuffer(key, data);
        break;
    case 5:
        irc()->requestWriteBuffer(key, data);
        break;
    case 6:
        rac()->requestWriteBuffer(key, data);
        break;
    case 7:
        responseWriteBuffer(nameSpace, key, 1);
        break;
    default:
        database()->requestWriteBuffer(nameSpace, key, data);
        break;
    }
}
