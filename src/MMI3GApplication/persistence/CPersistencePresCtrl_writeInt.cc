/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPersistencePresCtrl.h"

extern const CHBTraceInfo traceWriteInt __asm__("d_09d02f54");
extern const char textWriteInt[] __asm__("s_096b15a0");

void CPersistencePresCtrl::requestWriteInt(const int &nameSpace, const long long &key, const int &value)
{
    CHBTrace trace(&traceWriteInt);
    trace.info(textWriteInt, nameSpace, key, value);
    switch (nameSpace) {
    case 1:
        engineering()->requestWriteInt(key, value);
        break;
    case 2:
        dtc()->requestWriteInt(key, value);
        break;
    case 3:
        database()->requestWriteInt(4, 1, int(++m_iocWriteCount));
        ioc()->requestWriteInt(key, value);
        break;
    case 5:
        irc()->requestWriteInt(key, value);
        break;
    case 6:
        rac()->requestWriteInt(key, value);
        break;
    case 7:
        responseWriteInt(nameSpace, key, 1);
        break;
    case 4: {
        int result;
        switch (key) {
        case 0x2002:
            result = database()->requestStoreDB(0);
            responseWriteInt(nameSpace, key, result);
            break;
        case 0x2003:
            result = database()->requestRestartDB();
            responseWriteInt(nameSpace, key, result);
            break;
        case 0x1005:
            database()->enterDiagnoseMode();
            responseWriteInt(nameSpace, key, 0);
            break;
        case 0x1006:
            database()->exitDiagnoseMode();
            responseWriteInt(nameSpace, key, 0);
            break;
        default:
            database()->requestWriteInt(nameSpace, key, value);
            break;
        }
        break;
    }
    default:
        database()->requestWriteInt(nameSpace, key, value);
        break;
    }
}
