#include <stdio.h>
#include <string.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/base/THBFormatString.hpp"
#include "framework/core/oswrapper/CHBProcess.hpp"
#include "framework/core/oswrapper/CHBThread.hpp"
#include "framework/core/oswrapper/HBKernelTrace.hpp"
#include "framework/core/oswrapper/HBSyslog.hpp"
#include "framework/core/trace/CHBNullTracePersistence.hpp"
#include "framework/core/trace/CHBTraceCallbackDef.hpp"
#include "framework/core/trace/private/CHBTraceHelper.hpp"

TRACE_CALLBACK_DEF(CHBTraceHelper_loadPersistent, "load trace settings from persistence")
TRACE_CALLBACK_DEF(CHBTraceHelper_storePersistent, "save trace settings to persistence")
TRACE_CALLBACK_DEF(CHBTraceHelper_killPersistent, "kill persistent trace settings")

CHBVersion const CHBTraceHelper::sRequiredServerVersion(1, 0, 0);
CHBTraceHelper* CHBTraceHelper::spThis = 0;

namespace
{
inline UInt32 const getCurrentProcessID()
{
    return CHBProcess::getPid();
}

inline UInt32 const getCurrentThreadID()
{
    return CHBThread::currentContextID();
}

UInt32 const getTimeStamp()
{
    return HBOperatingSystem::getMonotonicTime() / 1000000;
}
}

CHBTraceHelper::CHBTraceHelper(CHBTraceScopeManager& scopeManager, CHBTraceCallbackManager& callbackManager)
    : mpProcessName(0),
      mProcessID(getCurrentProcessID()),
      mpTraceChannel(0),
      mTSVersion(CHBVersion::invalid),
      mScopeManager(scopeManager),
      mCallbackManager(callbackManager),
      mpPersistence(0)
{
    setHandler(HBTraceTypes::MEDIA_TRACE_CLIENT, sendToTraceClient, "Trace Client");
    setHandler(HBTraceTypes::MEDIA_KERNEL_TRACE, sendToKernelTrace, "Kernel Trace");
    setHandler(HBTraceTypes::MEDIA_SLOG, sendToSysLog, "Slog");
    setHandler(HBTraceTypes::MEDIA_CONSOLE, sendToConsole, "Console");
}

CHBTraceHelper* CHBTraceHelper::getInstancePtr()
{
    if (spThis == 0)
    {
        CHBTraceScopeManager& scopeManager = CHBTraceScopeManager::getInstance();
        CHBTraceCallbackManager& callbackManager = CHBTraceCallbackManager::getInstance();
        spThis = new CHBTraceHelper(scopeManager, callbackManager);
    }
    return spThis;
}

CHBTraceHelper& CHBTraceHelper::getInstance()
{
    return *getInstancePtr();
}

CHBTraceHelper* CHBTraceHelper::getHelperPtr()
{
    return spThis;
}

void CHBTraceHelper::loadPersistent()
{
    if (mpProcessName != 0 && mpPersistence != 0 && mpPersistence != &CHBNullTracePersistence::sInstance)
    {
        if (mpPersistence->isKillRequired())
        {
            killPersistent();
        }
        else if (mScopeManager.loadBinaryPersistence(*mpPersistence, mpProcessName))
        {
            sendLogMessage(HBTraceTypes::TRACE_TYPE_MSG, HBTraceTypes::FLASH_LOAD_OK, 0);
        }
        else
        {
            sendLogMessage(HBTraceTypes::TRACE_TYPE_MSG, HBTraceTypes::FLASH_LOAD_NOTHING, 0);
            killPersistent();
        }
    }
}

void CHBTraceHelper::storePersistent()
{
    if (mpProcessName != 0 && mpPersistence != 0 && mpPersistence != &CHBNullTracePersistence::sInstance)
    {
        if (mScopeManager.storeBinaryPeristence(*mpPersistence, mpProcessName))
        {
            sendLogMessage(HBTraceTypes::TRACE_TYPE_MSG, HBTraceTypes::FLASH_SAVE_OK, 0);
        }
    }
}

void CHBTraceHelper::killPersistent()
{
    if (mpProcessName != 0 && mpPersistence != 0 && mpPersistence != &CHBNullTracePersistence::sInstance)
    {
        mpPersistence->kill(mpProcessName);
        sendLogMessage(HBTraceTypes::TRACE_TYPE_MSG, HBTraceTypes::FLASH_ERASED, 0);
    }
}

void CHBTraceHelper::sendTraceMsg(
    HBTraceTypes::SubType subType, char const* pStr, CHBTraceScopeDef const& scopeDef)
{
    tTraceMessageInfo const msgInfo = {subType, pStr, getTimeStamp(), mProcessID, getCurrentThreadID(), &scopeDef};
    UInt8 const media = scopeDef.getMedia();
    UInt32 i = 0;
    for (UInt8 currentMedia = HBTraceTypes::MEDIA_SMALLEST; currentMedia <= HBTraceTypes::MEDIA_LARGEST;
         currentMedia <<= 1, ++i)
    {
        if ((media & currentMedia) != 0)
        {
            mMediaInfos[i].pFunction(msgInfo);
        }
    }
}

void CHBTraceHelper::sendLogMessage(
    HBTraceTypes::SubType subType, HBTraceTypes::LogMessageID msgID, char const* const pMessage)
{
    if (isConnected())
    {
        CHBTraceMessageData msg(HBTraceTypes::TRACE_MSG_LOG, subType, 0);
        msg.getBodyToWrite().writeUInt32(getTimeStamp());
        msg.getBodyToWrite().writeUInt32(mProcessID);
        msg.getBodyToWrite().writeUInt16(msgID);
        msg.getBodyToWrite().writeUInt8(1);
        msg.getBodyToWrite().writeUInt8(0);
        if (pMessage != 0)
        {
            msg.getBodyToWrite().writeString(pMessage, HBTraceTypes::MAX_NAME_SIZE, 0);
        }
        msg.setTraceDataLen(msg.getBody().size());
        sendTraceMessage(msg);
    }
}

void CHBTraceHelper::sendToTraceClient(tTraceMessageInfo const& msgInfo)
{
    if (getInstance().isConnected())
    {
        CHBTraceMessageData msg(HBTraceTypes::TRACE_MSG_TRACE, msgInfo.mType, 0);
        msg.getBodyToWrite().writeUInt32(msgInfo.mTimeStamp);
        msg.getBodyToWrite().writeUInt32(msgInfo.mPid);
        msg.getBodyToWrite().writeUInt32(msgInfo.mTid);
        msg.getBodyToWrite().writeUInt16(0);
        msg.getBodyToWrite().writeUInt16(msgInfo.mpScopeDef->getID());
        msg.getBodyToWrite().writeString(msgInfo.mpMessage, HBTraceTypes::MAX_TRACE_SIZE, 0);
        msg.setTraceDataLen(msg.getBody().size());
        getInstance().sendTraceMessage(msg);
    }
}

char const* CHBTraceHelper::getPrefix(HBTraceTypes::SubType const subType)
{
    char const* pRet;
    switch (subType)
    {
    case HBTraceTypes::TRACE_TYPE_SCOPE_ENTRY:
        pRet = "-->";
        break;
    case HBTraceTypes::TRACE_TYPE_MSG:
        pRet = "MSG";
        break;
    case HBTraceTypes::TRACE_TYPE_WARN:
        pRet = "WRN";
        break;
    case HBTraceTypes::TRACE_TYPE_ERR:
        pRet = "ERR";
        break;
    case HBTraceTypes::TRACE_TYPE_SCOPE_EXIT:
        pRet = "<--";
        break;
    default:
        pRet = "???";
        break;
    }
    return pRet;
}

void CHBTraceHelper::sendToConsole(tTraceMessageInfo const& msgInfo)
{
    FILE* fd = stdout;
    if (msgInfo.mType == HBTraceTypes::TRACE_TYPE_WARN || msgInfo.mType == HBTraceTypes::TRACE_TYPE_ERR)
    {
        fd = stderr;
    }
    fprintf(fd, "[%s]@%d (%d.%d): %s\n", getPrefix(msgInfo.mType), msgInfo.mTimeStamp, msgInfo.mPid, msgInfo.mTid,
        msgInfo.mpMessage);
}

void CHBTraceHelper::sendToSysLog(tTraceMessageInfo const& msgInfo)
{
    HBSyslog::Severity severity = HBSyslog::Info;
    switch (msgInfo.mType)
    {
    case HBTraceTypes::TRACE_TYPE_SCOPE_ENTRY:
    case HBTraceTypes::TRACE_TYPE_SCOPE_EXIT:
    case HBTraceTypes::TRACE_TYPE_MSG:
        severity = HBSyslog::Info;
        break;
    case HBTraceTypes::TRACE_TYPE_WARN:
        severity = HBSyslog::Warning;
        break;
    case HBTraceTypes::TRACE_TYPE_ERR:
        severity = HBSyslog::ExpectedError;
        break;
    }
    HBSyslog::logMsg(0, severity, "[%s]@%d (%d.%d): %s", getPrefix(msgInfo.mType), msgInfo.mTimeStamp, msgInfo.mPid,
        msgInfo.mTid, msgInfo.mpMessage);
}

void CHBTraceHelper::sendToKernelTrace(tTraceMessageInfo const& msgInfo)
{
    UInt16 const KERNEL_EVENT_CODE_OFFSET = 768;
    HBKernelTrace::addStringUserEvent(KERNEL_EVENT_CODE_OFFSET + msgInfo.mpScopeDef->getEventCode(),
        THBFormatString<256>("[%s] %s", getPrefix(msgInfo.mType), msgInfo.mpMessage));
}

void CHBTraceHelper::setHandler(UInt8 mediaType, tMessageFunction pFunction, char const* pName)
{
    if (pFunction != 0)
    {
#line 802
        HB_CHEAP_ASSERT(mediaType > 0 && mediaType <= HBTraceTypes::MEDIA_LARGEST);
        bool typeFound = false;
        for (UInt32 i = 0; i < 4 && !typeFound; ++i)
        {
            if (mediaType == (1 << i))
            {
                mMediaInfos[i].pFunction = pFunction;
                mMediaInfos[i].pName = pName;
                typeFound = true;
            }
        }
    }
}

bool CHBTraceHelper::isInSilentMode() const
{
    return mScopeManager.isProcessSilent();
}

extern "C" Int32 CHBTraceHelper_loadPersistent(Int32)
{
    CHBTraceHelper* const pTraceHelper = CHBTraceHelper::getHelperPtr();
    if (pTraceHelper != 0)
    {
        pTraceHelper->loadPersistent();
    }
    return 0;
}

extern "C" Int32 CHBTraceHelper_storePersistent(Int32)
{
    CHBTraceHelper* const pTraceHelper = CHBTraceHelper::getHelperPtr();
    if (pTraceHelper != 0)
    {
        pTraceHelper->storePersistent();
    }
    return 0;
}

extern "C" Int32 CHBTraceHelper_killPersistent(Int32)
{
    CHBTraceHelper* const pTraceHelper = CHBTraceHelper::getHelperPtr();
    if (pTraceHelper != 0)
    {
        pTraceHelper->killPersistent();
    }
    return 0;
}
