/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

struct CEvTime;
class CHBSimpleMutex;
class CMostOverIPManagerList;
class CRequestInfo;
class CResultInfo;
typedef void (*RequestHandler)();

const char *implVersion() __asm__("FUN_08186d60");
void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void requestInfoInit(CRequestInfo *info, RequestHandler handler, const char *name, const char *help) __asm__("FUN_0807c028");
void resultInfoInit(CResultInfo *info, CRequestInfo *request, const char *name, int type) __asm__("FUN_0807b6ec");
void constructManagers(CMostOverIPManagerList *managers) __asm__("FUN_08182ac0");
void constructSimpleMutex(CHBSimpleMutex *mutex) __asm__("FUN_08081b74");
void constructInterfaceVersion(CEvTime *version, int major, int minor) __asm__("FUN_08084d62");
void evTimeFini(CEvTime *time) __asm__("FUN_08084da2");
void destroySimpleMutex(CHBSimpleMutex *mutex) __asm__("FUN_08081b8c");
void destroyManagers(CMostOverIPManagerList *managers) __asm__("FUN_0818694c");
void requestInfoFini(CRequestInfo *info) __asm__("FUN_0807c174");
void resultInfoFini(CResultInfo *info) __asm__("FUN_0807b710");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

extern const char *moduleVersion __asm__("d_09a75a48");
extern const CHBTraceInfo traceDumpAll __asm__("d_09a75a3c");
extern const char textDumpAll[] __asm__("s_094033f0");
extern CRequestInfo requestInfoHBDebugSystemserviceMostoveripServerDumpProxyLogDevs __asm__("d_09a75a20");
void handleHBDebugSystemserviceMostoveripServerDumpProxyLogDevs() __asm__("FUN_08183b9c");
extern const char nameHBDebugSystemserviceMostoveripServerDumpProxyLogDevs[] __asm__("s_09403434");
extern const char helpHBDebugSystemserviceMostoveripServerDumpProxyLogDevs[] __asm__("s_09403470");
extern CResultInfo resultInfoHBDebugSystemserviceMostoveripServerDumpProxyLogDevsProxyLogDevCount __asm__("d_09a75a18");
extern const char textProxyLogDevCount[] __asm__("s_094034a4");
extern CRequestInfo requestInfoHBDebugSystemserviceMostoveripServerDumpProxyDevices __asm__("d_09a759fc");
void handleHBDebugSystemserviceMostoveripServerDumpProxyDevices() __asm__("FUN_08183a9c");
extern const char nameHBDebugSystemserviceMostoveripServerDumpProxyDevices[] __asm__("s_094034b8");
extern const char helpHBDebugSystemserviceMostoveripServerDumpProxyDevices[] __asm__("s_094034f4");
extern CResultInfo resultInfoHBDebugSystemserviceMostoveripServerDumpProxyDevicesProxyDeviceCount __asm__("d_09a759f4");
extern const char textProxyDeviceCount[] __asm__("s_09403528");
extern CRequestInfo requestInfoHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry __asm__("d_09a759d8");
void handleHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry() __asm__("FUN_081835b4");
extern const char nameHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry[] __asm__("s_0940353c");
extern const char helpHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry[] __asm__("s_09403580");
extern CResultInfo resultInfoHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistryDeviceCount __asm__("d_09a759d0");
extern const char textDeviceCount[] __asm__("s_094035c4");
extern CRequestInfo requestInfoHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry __asm__("d_09a759b4");
void handleHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry() __asm__("FUN_08183fd8");
extern const char nameHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry[] __asm__("s_094035d0");
extern const char helpHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry[] __asm__("s_09403610");
extern CResultInfo resultInfoHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistryLogDevCount __asm__("d_09a759ac");
extern const char textLogDevCount[] __asm__("s_09403658");
extern CRequestInfo requestInfoHBDebugSystemserviceMostoveripServerDumpAll __asm__("d_09a75990");
void handleHBDebugSystemserviceMostoveripServerDumpAll() __asm__("FUN_08184094");
extern const char nameHBDebugSystemserviceMostoveripServerDumpAll[] __asm__("s_09403664");
extern const char helpHBDebugSystemserviceMostoveripServerDumpAll[] __asm__("s_09403694");
extern CMostOverIPManagerList mostOverIPManagerList __asm__("d_09a7597c");
extern CHBSimpleMutex simpleMutex __asm__("d_09a75974");
extern CHBSimpleMutex simpleMutex2 __asm__("d_09a7596c");
extern CEvTime evTime __asm__("d_09a75964");

void staticInitHBMOSTOverIPManager(int initialize, int priority) __asm__("FUN_08186974");

void staticInitHBMOSTOverIPManager(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        moduleVersion = implVersion();
    if (int now = priority == 0xffff && initialize == 1)
        traceInfoInit(&traceDumpAll, textDumpAll);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoHBDebugSystemserviceMostoveripServerDumpProxyLogDevs, handleHBDebugSystemserviceMostoveripServerDumpProxyLogDevs, nameHBDebugSystemserviceMostoveripServerDumpProxyLogDevs, helpHBDebugSystemserviceMostoveripServerDumpProxyLogDevs);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoHBDebugSystemserviceMostoveripServerDumpProxyLogDevsProxyLogDevCount, &requestInfoHBDebugSystemserviceMostoveripServerDumpProxyLogDevs, textProxyLogDevCount, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoHBDebugSystemserviceMostoveripServerDumpProxyDevices, handleHBDebugSystemserviceMostoveripServerDumpProxyDevices, nameHBDebugSystemserviceMostoveripServerDumpProxyDevices, helpHBDebugSystemserviceMostoveripServerDumpProxyDevices);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoHBDebugSystemserviceMostoveripServerDumpProxyDevicesProxyDeviceCount, &requestInfoHBDebugSystemserviceMostoveripServerDumpProxyDevices, textProxyDeviceCount, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry, handleHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry, nameHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry, helpHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistryDeviceCount, &requestInfoHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry, textDeviceCount, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry, handleHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry, nameHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry, helpHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry);
    if (int now = priority == 0xffff && initialize == 1)
        resultInfoInit(&resultInfoHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistryLogDevCount, &requestInfoHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry, textLogDevCount, 1);
    if (int now = priority == 0xffff && initialize == 1)
        requestInfoInit(&requestInfoHBDebugSystemserviceMostoveripServerDumpAll, handleHBDebugSystemserviceMostoveripServerDumpAll, nameHBDebugSystemserviceMostoveripServerDumpAll, helpHBDebugSystemserviceMostoveripServerDumpAll);
    if (int now = priority == 0xffff && initialize == 1)
        constructManagers(&mostOverIPManagerList);
    if (int now = priority == 0xffff && initialize == 1)
        constructSimpleMutex(&simpleMutex);
    if (int now = priority == 0xffff && initialize == 1)
        constructSimpleMutex(&simpleMutex2);
    if (int now = priority == 0xffff && initialize == 1)
        constructInterfaceVersion(&evTime, 1, 1);
    if (int now = priority == 0xffff && initialize == 0)
        evTimeFini(&evTime);
    if (int now = priority == 0xffff && initialize == 0)
        destroySimpleMutex(&simpleMutex2);
    if (int now = priority == 0xffff && initialize == 0)
        destroySimpleMutex(&simpleMutex);
    if (int now = priority == 0xffff && initialize == 0)
        destroyManagers(&mostOverIPManagerList);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoHBDebugSystemserviceMostoveripServerDumpAll);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistryLogDevCount);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoHBDebugSystemserviceMostoveripServerDumpLocalLogDevRegistry);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistryDeviceCount);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoHBDebugSystemserviceMostoveripServerDumpInternalDeviceRegistry);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoHBDebugSystemserviceMostoveripServerDumpProxyDevicesProxyDeviceCount);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoHBDebugSystemserviceMostoveripServerDumpProxyDevices);
    if (int now = priority == 0xffff && initialize == 0)
        resultInfoFini(&resultInfoHBDebugSystemserviceMostoveripServerDumpProxyLogDevsProxyLogDevCount);
    if (int now = priority == 0xffff && initialize == 0)
        requestInfoFini(&requestInfoHBDebugSystemserviceMostoveripServerDumpProxyLogDevs);
    if (int now = priority == 0xffff && initialize == 0)
        traceInfoFini(&traceDumpAll);
}
