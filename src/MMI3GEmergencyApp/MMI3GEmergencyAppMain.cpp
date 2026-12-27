#include <new>

#include "framework/core/base/HBError.hpp"
#include "framework/core/containers/THBMap.hpp"
#include "framework/core/oswrapper/CHBThread.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"
#include "onoff/CEmergencyOnOffDevCtrl.hpp"
#include "swdl/CEmergencySwdlDevCtrl.hpp"
#include "systemconfig/HBEmergencySystemConfig.hpp"

struct HBComponentReference
{
    Int32 instance;
    HBOSTypes::ComponentIndex index;

    HBComponentReference(HBOSTypes::ComponentIndex component, Int32 number);
    ~HBComponentReference() {}
};

class CHBComponentInfo
{
private:
    char const* mpName;
    Int32 mData[50];
    static THBMap<UInt32, CHBComponentInfo const*> const* spMap;

public:
    CHBComponentInfo(char const* pName);
    ~CHBComponentInfo();
    char const* getName() const { return mpName; }
    Int32 getThreadParamIndex(char const* pThreadName) const;
    void allowRegistry(UInt32 index);
    void setThreadParamIndex(UInt32 index, char const* pThreadName);
    void setWorkerThreadName(char const* pThreadName, char const* pUniqueName);
    static CHBComponentInfo const& getCurrent();
    static void setMap(THBMap<UInt32, CHBComponentInfo const*> const* pMap) { spMap = pMap; }
};

struct SHBComponentEntry
{
    Int32 type;
    CHBComponentThread* (*pCreate)();
};

struct SHBServiceThread
{
    char const* pName;
    SHBComponentEntry const* pComponents;
    Int32 numComponents;
};

struct SHBProcessConfig
{
    char const* pName;
    Int32 mainWatchdogLimit;
    Int32 mainPriority;
    Int32 reserved0;
    char const* pWatchdogThread;
    char const* pApplication;
    char const* pTraceThread;
    Int32 reserved1;
    Int32 reserved2;
    Int32 numServiceThreads;
    Int32 numComponents;
    SHBServiceThread const* pServiceThreads;
    UInt16 rootComponent;
    UInt16 rootInstance;
    Int32 processName;
    Int32 shutdownTimeout;
};

struct SHBServiceInfo
{
    char const* pName;
    Int32 component[2];
    Int32 numInstances;
    Int32 reserved0;
    Int32 reserved1;
    UInt16 flags;
    UInt16 numClients;

    SHBServiceInfo(char const* pServiceName, HBComponentReference const& reference, Int32 instances, Int32 value0,
        Int32 value1, UInt16 serviceFlags, UInt16 clients);
    ~SHBServiceInfo() {}
};

struct SHBProxyInfo;
struct SHBStubInfo;
extern SHBProxyInfo const gsProxyTable[];
extern SHBStubInfo const gsStubTable[];
Int32 HBMain(SHBProcessConfig const& config, Int32 argc, char* argv[]);

static SHBServiceInfo gsServices[] = {
    SHBServiceInfo("EmergencyOnOffDevCtrl.HBRootService", HBComponentReference(4, 1), 1, 0, 0, 1, 0),
    SHBServiceInfo("EmergencySwdlDevCtrl.SPEmergencySwdlDevCtrl", HBComponentReference(5, 1), 1, 0, 0, 0, 2)};

TRACE_SCOPE_DEF(framework_core_oswrapper_HBSystemConfig_getThreadParam);

Int32 getServiceCount()
{
    return 2;
}

SHBProxyInfo const* getProxyTable(Int32& count)
{
    count = 9;
    return gsProxyTable;
}

SHBStubInfo const* getStubTable(Int32& count)
{
    count = 9;
    return gsStubTable;
}

CHBComponentThread* createOnOffDevCtrl()
{
    CHBString threadName("OnOffIPCThread");
    return new CEmergencyOnOffDevCtrl(threadName);
}

CHBComponentThread* createSwdlDevCtrl()
{
    return new CEmergencySwdlDevCtrl;
}

CHBThreadParam const* getThreadParam(char const* pThreadName)
{
    static CHBThreadParam const params[] = {
        CHBThreadParam(0, 20000, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 4, 1),
        CHBThreadParam(1, 30000, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 5, 1),
        CHBThreadParam(2, 0, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 5, 1),
        CHBThreadParam(3, 120000, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 5, 1),
        CHBThreadParam(4, 20000, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 7,
            65535),
        CHBThreadParam(5, 20000, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 7,
            65535),
        CHBThreadParam(6, 0, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 7, 65535),
        CHBThreadParam(7, 1, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 7, 65535),
        CHBThreadParam(8, 1, HBSystemConfig::getDefaultPriority(), HBSystemConfig::getDefaultStackSize(), 7, 65535)};
    CHBThreadParam const* pParam = 0;
    CHBComponentInfo const& info = CHBComponentInfo::getCurrent();
    Int32 index = info.getThreadParamIndex(pThreadName);
    if (index < 0)
    {
#line 149
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
    else if (static_cast<UInt32>(index) >= sizeof(params) / sizeof(params[0]))
    {
#line 151
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
    }
    else
    {
        pParam = &params[index];
    }
    if (pParam == 0)
    {
        if (pThreadName == 0)
        {
#line 156
            doCheapAssert(__LINE__, HB_SOURCE_FILE);
        }
        else
        {
            TRACE_SCOPE(framework_core_oswrapper_HBSystemConfig_getThreadParam);
            localTraceServerScope.sendFormattedError("Component %s could not create thread %s", info.getName(),
                pThreadName);
        }
    }
    return pParam;
}

THBMap<UInt32, CHBComponentInfo const*>* createComponentMap()
{
    THBMap<UInt32, CHBComponentInfo const*>* pMap = new THBMap<UInt32, CHBComponentInfo const*>;
    CHBComponentInfo* pInfo = new CHBComponentInfo("Bootstrap");
    pInfo->setThreadParamIndex(7, "MainThread");
    pMap->insert(0xffff7fff, pInfo);
    pInfo = new CHBComponentInfo("EmergencyOnOffDevCtrl");
    pInfo->allowRegistry(1);
    pInfo->setThreadParamIndex(0, "OnOffIPCThread");
    pInfo->setWorkerThreadName("OnOffIPCThread", "OnOffIPCThread_EmergencyOnOffDevCtrl");
    pMap->insert(0x10004, pInfo);
    pInfo = new CHBComponentInfo("EmergencySwdlDevCtrl");
    pInfo->setThreadParamIndex(1, "SwdlDevCtrlFlashWorkerThread");
    pInfo->setWorkerThreadName("SwdlDevCtrlFlashWorkerThread", "SwdlDevCtrlFlashWorkerThread_EmergencySwdlDevCtrl");
    pInfo->setThreadParamIndex(2, "SwdlDevCtrlFileAccessThread");
    pInfo->setWorkerThreadName("SwdlDevCtrlFileAccessThread", "SwdlDevCtrlFileAccessThread_EmergencySwdlDevCtrl");
    pInfo->setThreadParamIndex(3, "SwdlDevCtrlMountWorkerThread");
    pInfo->setWorkerThreadName("SwdlDevCtrlMountWorkerThread", "SwdlDevCtrlMountWorkerThread_EmergencySwdlDevCtrl");
    pMap->insert(0x10005, pInfo);
    pInfo = new CHBComponentInfo("MoCCAv2");
    pInfo->setThreadParamIndex(4, "RootThread");
    pInfo->setThreadParamIndex(5, "SWDLThread");
    pInfo->setThreadParamIndex(6, "Trace");
    pInfo->setThreadParamIndex(8, "Watchdog");
    pMap->insert(0xffff0007, pInfo);
    return pMap;
}

static SHBComponentEntry const sRootComponent = {0, createOnOffDevCtrl};
static SHBComponentEntry const sSwdlComponent = {0, createSwdlDevCtrl};

int main(int argc, char* argv[])
{
    THBMap<UInt32, CHBComponentInfo const*>* pMap = createComponentMap();
    CHBComponentInfo::setMap(pMap);
    SHBServiceThread threads[2];
    SHBProcessConfig config;
    SHBComponentEntry rootComponents[] = {sRootComponent};
    threads[0].numComponents = 2;
    threads[0].pComponents = rootComponents;
    threads[0].pName = "RootThread";
    SHBComponentEntry swdlComponents[] = {sSwdlComponent};
    threads[1].numComponents = 2;
    threads[1].pName = "SWDLThread";
    threads[1].pComponents = swdlComponents;
    config.pName = "MainThread";
    config.pApplication = "EmergencyOnOffDevCtrl";
    config.mainPriority = 0;
    config.reserved0 = 0;
    config.pTraceThread = "Trace";
    config.numComponents = 3;
    config.mainWatchdogLimit = 0;
    config.pWatchdogThread = "Watchdog";
    config.reserved1 = 0;
    config.reserved2 = 0;
    config.rootComponent = 4;
    config.rootInstance = 1;
    config.shutdownTimeout = -1;
    config.numServiceThreads = 2;
    config.pServiceThreads = threads;
    config.processName = 0xd5aa056;
    Int32 result = HBMain(config, argc, argv);
    for (Int32 i = pMap->size() - 1; i >= 0; --i)
    {
        CHBComponentInfo const* pInfo = pMap->get(i).second();
        pMap->remove(pMap->get(i).first());
        delete pInfo;
    }
    delete pMap;
    return result;
}
