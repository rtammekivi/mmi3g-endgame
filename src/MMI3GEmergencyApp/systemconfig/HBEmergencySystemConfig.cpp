#include <stdio.h>

#include "framework/core/base/HBError.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"
#include "systemconfig/HBEmergencySystemConfig.hpp"

TRACE_SCOPE_DEF(application_systemconfig_CPWatchdogConfig_triggerWDMaster);
TRACE_SCOPE_DEF(application_systemconfig_CPWatchdogConfig_alert);
TRACE_SCOPE_DEF(application_systemconfig_CPWatchdogConfig_warning);

HBOSTypes::SHBThreadInfo getThreadInfo(HBOSTypes::ThreadContextID thread);

Int32 CPWatchdogConfig::getInterval() const
{
    return 2000;
}

Int32 CPWatchdogConfig::getTriggerInterval() const
{
    return CPWatchdogConfig::getInterval() / 2;
}

void CPWatchdogConfig::trigger()
{
    TRACE_SCOPE(application_systemconfig_CPWatchdogConfig_triggerWDMaster);
    if (mFailures != 0)
    {
        localTraceServerScope.sendFormattedError(
            "Watchdog - do not trigger Watchdog Master anymore cause of %d failures", mFailures);
        mFailures = 0;
    }
}

Int32 CPTraceConfig::getClientPort() const
{
    return 1045;
}

Int32 CPTraceConfig::getServerPort() const
{
    return 1000;
}

Int32 CPTraceConfig::getBufferCount() const
{
    return 200;
}

void CPTracePersistence::load(char const* pKey, CHBByteStream& stream)
{
    char fileName[256];
    char buffer[256];
    stream.resetWrite();
    sprintf(fileName, "%spersistTrace%s.bin", "/HBpersistence/", pKey);
    FILE* pFile = fopen(fileName, "rb");
    if (pFile != 0)
    {
        bool isEnd = false;
        while (!isEnd)
        {
            UInt32 count = fread(buffer, 1, sizeof(buffer), pFile);
            if (count != 0)
            {
                static_cast<IHBOStream&>(stream).write(buffer, count);
            }
            else
            {
                isEnd = true;
            }
        }
        fclose(pFile);
    }
}

void CPTracePersistence::store(char const* pKey, CHBByteStream& stream)
{
    char fileName[256];
    sprintf(fileName, "%spersistTrace%s.bin", "/HBpersistence/", pKey);
    FILE* pFile = fopen(fileName, "wb");
    if (pFile != 0)
    {
        UInt32 written = fwrite(stream.getBuffer(), 1, stream.size(), pFile);
#line 226
        HB_CHEAP_ASSERT(stream.size() == written);
        fclose(pFile);
    }
}

void CPTracePersistence::kill(char const* pKey)
{
    char fileName[256];
    sprintf(fileName, "%spersistTrace%s.bin", "/HBpersistence/", pKey);
    FILE* pFile = fopen(fileName, "wb");
    if (pFile != 0)
    {
        fclose(pFile);
    }
}

Int32 HBSystemConfig::getDefaultStackSize()
{
    return 0x10000;
}

void CPWatchdogConfig::onError(THBVector<UInt16> const& threads)
{
    TRACE_SCOPE(application_systemconfig_CPWatchdogConfig_alert);
    localTraceServerScope.sendFormattedError("Watchdog - Error !");
    for (Int32 i = 0; i < threads.size(); ++i)
    {
        HBOSTypes::SHBThreadInfo info = getThreadInfo(threads[i]);
        localTraceServerScope.sendFormattedError("WD Error - Thread %s TID %u in Process %s", info.name,
            info.threadID, info.processName);
    }
    ++mFailures;
}

void CPWatchdogConfig::onWarning(THBVector<UInt16> const& threads)
{
    TRACE_SCOPE(application_systemconfig_CPWatchdogConfig_warning);
    localTraceServerScope.sendFormattedWarning("Watchdog - Warning !");
    for (Int32 i = 0; i < threads.size(); ++i)
    {
        HBOSTypes::SHBThreadInfo info = getThreadInfo(threads[i]);
        localTraceServerScope.sendFormattedWarning("WD Warning - Thread %s TID %u in Process %s", info.name,
            info.threadID, info.processName);
    }
}
