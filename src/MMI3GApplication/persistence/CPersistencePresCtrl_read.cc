/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20CPersistenceIntArrayC1Ev=0x08099b5c _ZN20CPersistenceIntArrayD1Ev=0x080728e0 */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceReadInt __asm__("d_09d02f48");
extern const CHBTraceInfo traceReadBuffer __asm__("d_09d02f30");
extern const CHBTraceInfo traceReadString __asm__("d_09d02f18");
extern const CHBTraceInfo traceReadArray __asm__("d_09d02f00");
extern const char textReadInt[] __asm__("s_096b155c");
extern const char textReadBuffer[] __asm__("s_096b1484");
extern const char textReadString[] __asm__("s_096b13fc");
extern const char textReadArray[] __asm__("s_096b1838");

void CPersistencePresCtrl::requestReadString(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&traceReadString);
    trace.info(textReadString, nameSpace, key);
    switch (nameSpace) {
    case 1:
        engineering()->requestReadString(key);
        break;
    case 2:
        dtc()->requestReadString(key);
        break;
    case 3:
        ioc()->requestReadString(key);
        break;
    case 5:
        irc()->requestReadString(key);
        break;
    case 6:
        rac()->requestReadString(key);
        break;
    case 7:
        sis()->requestReadString(key);
        break;
    default:
        database()->requestReadString(nameSpace, key);
        break;
    }
}

void CPersistencePresCtrl::requestReadBuffer(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&traceReadBuffer);
    trace.info(textReadBuffer, nameSpace, key);
    switch (nameSpace) {
    case 1:
        engineering()->requestReadBuffer(key);
        break;
    case 2:
        dtc()->requestReadBuffer(key);
        break;
    case 3:
        ioc()->requestReadBuffer(key);
        break;
    case 5:
        irc()->requestReadBuffer(key);
        break;
    case 6:
        rac()->requestReadBuffer(key);
        break;
    case 7:
        sis()->requestReadBuffer(key);
        break;
    default:
        database()->requestReadBuffer(nameSpace, key);
        break;
    }
}

void CPersistencePresCtrl::requestReadInt(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&traceReadInt);
    trace.info(textReadInt, nameSpace, key);
    switch (nameSpace) {
    case 1:
        engineering()->requestReadInt(key);
        break;
    case 2:
        dtc()->requestReadInt(key);
        break;
    case 3:
        ioc()->requestReadInt(key);
        break;
    case 5:
        irc()->requestReadInt(key);
        break;
    case 6:
        rac()->requestReadInt(key);
        break;
    case 7:
        sis()->requestReadInt(key);
        break;
    default:
        database()->requestReadInt(nameSpace, key);
        break;
    }
}

void CPersistencePresCtrl::requestReadArray(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&traceReadArray);
    trace.info(textReadArray, nameSpace, key);
    switch (nameSpace) {
    case 1:
        engineering()->requestReadArray(key);
        break;
    case 2: {
        CPersistenceIntArray data;
        responseReadArray(nameSpace, key, data, 1);
        break;
    }
    case 3:
        ioc()->requestReadArray(key);
        break;
    case 5:
        irc()->requestReadArray(key);
        break;
    case 6:
        rac()->requestReadArray(key);
        break;
    case 7:
        sis()->requestReadArray(key);
        break;
    default:
        database()->requestReadArray(nameSpace, key);
        break;
    }
}
