/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CSMSMessageC1EP15CSGTelDevSMSApi13CBSSMessageId=0x084a2588 _ZN13CVCardMessageC1EP17CSGTelDevVCardApi13CBSSMessageId=0x084a038c _ZN19CVersionInfoMessageC1EP23CSGTelDevVersionInfoApi13CBSSMessageId=0x084a6c68 _ZN16CSWUpdateMessageC1EP20CSGTelDevSWUpdateApi13CBSSMessageId=0x084bc6c8 _ZN18CDeviceDataMessageC1EP22CSGTelDevDeviceDataApi13CBSSMessageId=0x084be644 */
#include "CHBTrace.h"
#include "CSGBluetoothApi.h"

class CSGTelDevSMSApi;

class CSMSMessage {
public:
    CSMSMessage(CSGTelDevSMSApi *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTelDevSMSApi {
public:
    int Call_GetMemState(int a) __asm__("FUN_084a25a4");
    int Call_ReadSCA(int a) __asm__("FUN_084a2714");
    int Call_GetSupportedStorages(int a) __asm__("FUN_084a2918");
    int Call_GetAvailableStorages(int a) __asm__("FUN_084a29a4");

private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, CSMSMessage *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevVCardApi;

class CVCardMessage {
public:
    CVCardMessage(CSGTelDevVCardApi *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTelDevVCardApi {
public:
    int Call_GetAvailableStorage(int a) __asm__("FUN_084a0464");

private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, CVCardMessage *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevVersionInfoApi;

class CVersionInfoMessage {
public:
    CVersionInfoMessage(CSGTelDevVersionInfoApi *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTelDevVersionInfoApi {
public:
    int Call_GetHWVersion(int a) __asm__("FUN_084a6c84");

private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, CVersionInfoMessage *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevSWUpdateApi;

class CSWUpdateMessage {
public:
    CSWUpdateMessage(CSGTelDevSWUpdateApi *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTelDevSWUpdateApi {
public:
    int Call_FinishUpdate(int a) __asm__("FUN_084bc6e4");

private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, CSWUpdateMessage *msg) __asm__("FUN_08f735c8");
};

class CSGTelDevDeviceDataApi;

class CDeviceDataMessage {
public:
    CDeviceDataMessage(CSGTelDevDeviceDataApi *api, CBSSMessageId id);

private:
    int m_0[4];
};

class CSGTelDevDeviceDataApi {
public:
    int Call_GetSupportedStorages(int a) __asm__("FUN_084be71c");
    int Call_GetAvailableStorages(int a) __asm__("FUN_084be7a8");

private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, CDeviceDataMessage *msg) __asm__("FUN_08f735c8");
};

extern const CHBTraceInfo traceSMSGetMemState __asm__("d_09cddb48");
extern const char msgSMSGetMemState[] __asm__("s_0952d0d8");
extern const CBSSMessageId idSMSGetMemState __asm__("d_0952d0fc");
extern const char nameSMSGetMemState[] __asm__("s_0952d104");
extern const CHBTraceInfo traceSMSReadSCA __asm__("d_09cddb78");
extern const char msgSMSReadSCA[] __asm__("s_0952d14c");
extern const CBSSMessageId idSMSReadSCA __asm__("d_0952d16c");
extern const char nameSMSReadSCA[] __asm__("s_0952d174");
extern const CHBTraceInfo traceSMSGetSupportedStorages __asm__("d_09cddc38");
extern const char msgSMSGetSupportedStorages[] __asm__("s_0952d1e0");
extern const CBSSMessageId idSMSGetSupportedStorages __asm__("d_0952d210");
extern const char nameSMSGetSupportedStorages[] __asm__("s_0952d218");
extern const CHBTraceInfo traceSMSGetAvailableStorages __asm__("d_09cddc50");
extern const char msgSMSGetAvailableStorages[] __asm__("s_0952d230");
extern const CBSSMessageId idSMSGetAvailableStorages __asm__("d_0952d260");
extern const char nameSMSGetAvailableStorages[] __asm__("s_0952d268");

int CSGTelDevSMSApi::Call_GetMemState(int a)
{
    CHBTrace trace(&traceSMSGetMemState);
    trace.info(msgSMSGetMemState);
    CSMSMessage msg(this, idSMSGetMemState);
    return send(lookup(nameSMSGetMemState), a, &msg);
}

int CSGTelDevSMSApi::Call_ReadSCA(int a)
{
    CHBTrace trace(&traceSMSReadSCA);
    trace.info(msgSMSReadSCA);
    CSMSMessage msg(this, idSMSReadSCA);
    return send(lookup(nameSMSReadSCA), a, &msg);
}

int CSGTelDevSMSApi::Call_GetSupportedStorages(int a)
{
    CHBTrace trace(&traceSMSGetSupportedStorages);
    trace.info(msgSMSGetSupportedStorages);
    CSMSMessage msg(this, idSMSGetSupportedStorages);
    return send(lookup(nameSMSGetSupportedStorages), a, &msg);
}

int CSGTelDevSMSApi::Call_GetAvailableStorages(int a)
{
    CHBTrace trace(&traceSMSGetAvailableStorages);
    trace.info(msgSMSGetAvailableStorages);
    CSMSMessage msg(this, idSMSGetAvailableStorages);
    return send(lookup(nameSMSGetAvailableStorages), a, &msg);
}
extern const CHBTraceInfo traceVCardGetAvailableStorage __asm__("d_09cddae8");
extern const char msgVCardGetAvailableStorage[] __asm__("s_0952c454");
extern const CBSSMessageId idVCardGetAvailableStorage __asm__("d_0952c484");
extern const char nameVCardGetAvailableStorage[] __asm__("s_0952c48c");

int CSGTelDevVCardApi::Call_GetAvailableStorage(int a)
{
    CHBTrace trace(&traceVCardGetAvailableStorage);
    trace.info(msgVCardGetAvailableStorage);
    CVCardMessage msg(this, idVCardGetAvailableStorage);
    return send(lookup(nameVCardGetAvailableStorage), a, &msg);
}
extern const CHBTraceInfo traceVersionInfoGetHWVersion __asm__("d_09cddc8c");
extern const char msgVersionInfoGetHWVersion[] __asm__("s_0952e2f0");
extern const CBSSMessageId idVersionInfoGetHWVersion __asm__("d_0952e320");
extern const char nameVersionInfoGetHWVersion[] __asm__("s_0952e328");

int CSGTelDevVersionInfoApi::Call_GetHWVersion(int a)
{
    CHBTrace trace(&traceVersionInfoGetHWVersion);
    trace.info(msgVersionInfoGetHWVersion);
    CVersionInfoMessage msg(this, idVersionInfoGetHWVersion);
    return send(lookup(nameVersionInfoGetHWVersion), a, &msg);
}
extern const CHBTraceInfo traceSWUpdateFinishUpdate __asm__("d_09cde25c");
extern const char msgSWUpdateFinishUpdate[] __asm__("s_09537788");
extern const CBSSMessageId idSWUpdateFinishUpdate __asm__("d_095377b4");
extern const char nameSWUpdateFinishUpdate[] __asm__("s_095377bc");

int CSGTelDevSWUpdateApi::Call_FinishUpdate(int a)
{
    CHBTrace trace(&traceSWUpdateFinishUpdate);
    trace.info(msgSWUpdateFinishUpdate);
    CSWUpdateMessage msg(this, idSWUpdateFinishUpdate);
    return send(lookup(nameSWUpdateFinishUpdate), a, &msg);
}
extern const CHBTraceInfo traceDeviceDataGetSupportedStorages __asm__("d_09cde370");
extern const char msgDeviceDataGetSupportedStorages[] __asm__("s_09538c74");
extern const CBSSMessageId idDeviceDataGetSupportedStorages __asm__("d_09538ca8");
extern const char nameDeviceDataGetSupportedStorages[] __asm__("s_09538cb0");
extern const CHBTraceInfo traceDeviceDataGetAvailableStorages __asm__("d_09cde388");
extern const char msgDeviceDataGetAvailableStorages[] __asm__("s_09538cc8");
extern const CBSSMessageId idDeviceDataGetAvailableStorages __asm__("d_09538cfc");
extern const char nameDeviceDataGetAvailableStorages[] __asm__("s_09538d04");

int CSGTelDevDeviceDataApi::Call_GetSupportedStorages(int a)
{
    CHBTrace trace(&traceDeviceDataGetSupportedStorages);
    trace.info(msgDeviceDataGetSupportedStorages);
    CDeviceDataMessage msg(this, idDeviceDataGetSupportedStorages);
    return send(lookup(nameDeviceDataGetSupportedStorages), a, &msg);
}

int CSGTelDevDeviceDataApi::Call_GetAvailableStorages(int a)
{
    CHBTrace trace(&traceDeviceDataGetAvailableStorages);
    trace.info(msgDeviceDataGetAvailableStorages);
    CDeviceDataMessage msg(this, idDeviceDataGetAvailableStorages);
    return send(lookup(nameDeviceDataGetAvailableStorages), a, &msg);
}
