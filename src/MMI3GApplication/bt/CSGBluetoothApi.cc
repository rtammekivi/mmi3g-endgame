/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CBSSMessageC1EP15CSGBluetoothApi13CBSSMessageId=0x0848227c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGBluetoothApi.h"


extern const CHBTraceInfo traceSendHCICommand __asm__("d_09cdc9e0");
extern const CHBTraceInfo traceServiceListGet __asm__("d_09cdca70");
extern const CHBTraceInfo traceSupportedServicesGet __asm__("d_09cdc9f8");
extern const CHBTraceInfo traceDatabaseDelete __asm__("d_09cdca40");
extern const CHBTraceInfo traceDatabaseStore __asm__("d_09cdca58");
extern const CHBTraceInfo traceConnectionHistoryGet __asm__("d_09cdca88");
extern const CHBTraceInfo traceClose __asm__("d_09cdcaa0");
extern const CHBTraceInfo traceOpen __asm__("d_09cdcab8");

extern const char msgSendHCICommand[] __asm__("s_0951f898");
extern const char msgServiceListGet[] __asm__("s_0951fa6c");
extern const char msgSupportedServicesGet[] __asm__("s_0951f8f4");
extern const char msgDatabaseDelete[] __asm__("s_0951f9cc");
extern const char msgDatabaseStore[] __asm__("s_0951fa1c");
extern const char msgConnectionHistoryGet[] __asm__("s_0951fabc");
extern const char msgClose[] __asm__("s_0951fb1c");
extern const char msgOpen[] __asm__("s_0951fb5c");

extern const CBSSMessageId idSendHCICommand __asm__("d_0951f8c8");
extern const CBSSMessageId idServiceListGet __asm__("d_0951fa9c");
extern const CBSSMessageId idSupportedServicesGet __asm__("d_0951f92c");
extern const CBSSMessageId idDatabaseDelete __asm__("d_0951f9fc");
extern const CBSSMessageId idDatabaseStore __asm__("d_0951fa4c");
extern const CBSSMessageId idConnectionHistoryGet __asm__("d_0951faf4");
extern const CBSSMessageId idClose __asm__("d_0951fb44");
extern const CBSSMessageId idOpen __asm__("d_0951fb84");

extern const char nameSendHCICommand[] __asm__("s_0951f8d0");
extern const char nameServiceListGet[] __asm__("s_0951faa4");
extern const char strSendHCICommand[] __asm__("s_0951f8e8");
extern const char strServiceListGet[] __asm__("s_0951f6c4");
extern const char nameSupportedServicesGet[] __asm__("s_0951f934");
extern const char nameDatabaseDelete[] __asm__("s_0951fa04");
extern const char nameDatabaseStore[] __asm__("s_0951fa54");
extern const char nameConnectionHistoryGet[] __asm__("s_0951fafc");
extern const char nameClose[] __asm__("s_0951fb4c");
extern const char nameOpen[] __asm__("s_0951fb8c");

int CSGBluetoothApi::Call_BSS_GAP_SupportedServicesGet(int a)
{
    CHBTrace trace(&traceSupportedServicesGet);
    trace.info(msgSupportedServicesGet);
    CBSSMessage msg(this, idSupportedServicesGet);
    return send(lookup(nameSupportedServicesGet), a, &msg);
}

int CSGBluetoothApi::Call_BSS_GAP_DatabaseDelete(int a)
{
    CHBTrace trace(&traceDatabaseDelete);
    trace.info(msgDatabaseDelete);
    CBSSMessage msg(this, idDatabaseDelete);
    return send(lookup(nameDatabaseDelete), a, &msg);
}

int CSGBluetoothApi::Call_BSS_GAP_DatabaseStore(int a)
{
    CHBTrace trace(&traceDatabaseStore);
    trace.info(msgDatabaseStore);
    CBSSMessage msg(this, idDatabaseStore);
    return send(lookup(nameDatabaseStore), a, &msg);
}

int CSGBluetoothApi::Call_BSS_GAP_ConnectionHistoryGet(int a)
{
    CHBTrace trace(&traceConnectionHistoryGet);
    trace.info(msgConnectionHistoryGet);
    CBSSMessage msg(this, idConnectionHistoryGet);
    return send(lookup(nameConnectionHistoryGet), a, &msg);
}

int CSGBluetoothApi::Call_BSS_GAP_Close(int a)
{
    CHBTrace trace(&traceClose);
    trace.info(msgClose);
    CBSSMessage msg(this, idClose);
    return send(lookup(nameClose), a, &msg);
}

int CSGBluetoothApi::Call_BSS_GAP_Open(int a)
{
    CHBTrace trace(&traceOpen);
    trace.info(msgOpen);
    CBSSMessage msg(this, idOpen);
    return send(lookup(nameOpen), a, &msg);
}

int CSGBluetoothApi::Call_BSS_GAP_SendHCICommand(const CHBString &a, int b)
{
    CHBTrace trace(&traceSendHCICommand);
    trace.info(msgSendHCICommand);
    CBSSMessage msg(this, idSendHCICommand);
    CBSSHandle *handle = lookup(nameSendHCICommand);
    if (handle != 0 && handle->check(strSendHCICommand, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}

int CSGBluetoothApi::Call_BSS_GAP_ServiceListGet(const CHBString &a, int b)
{
    CHBTrace trace(&traceServiceListGet);
    trace.info(msgServiceListGet);
    CBSSMessage msg(this, idServiceListGet);
    CBSSHandle *handle = lookup(nameServiceListGet);
    if (handle != 0 && handle->check(strServiceListGet, a) == 0) {
        delete handle;
        handle = 0;
    }
    return send(handle, b, &msg);
}
