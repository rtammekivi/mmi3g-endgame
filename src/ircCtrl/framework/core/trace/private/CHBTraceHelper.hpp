#ifndef CHBTRACEHELPER_HPP
#define CHBTRACEHELPER_HPP

#include "framework/core/base/CHBVersion.hpp"
#include "framework/core/containers/CHBStringVector.hpp"
#include "framework/core/trace/CHBTraceMessageData.hpp"
#include "framework/core/trace/CHBTraceScopeDef.hpp"
#include "framework/core/trace/HBTraceTypes.hpp"
#include "framework/core/trace/private/CHBTraceCallbackManager.hpp"
#include "framework/core/trace/private/CHBTraceScopeManager.hpp"
#include "framework/core/trace/private/IHBTraceChannel.hpp"

class CHBTraceCommand;
class IHBTracePersistence;

class CHBTraceHelper
{
    friend class CHBTraceScope;

private:
    struct tTraceMessageInfo
    {
        HBTraceTypes::SubType mType;
        char const* mpMessage;
        UInt32 mTimeStamp;
        UInt32 mPid;
        UInt32 mTid;
        CHBTraceScopeDef const* mpScopeDef;
    };
    typedef void (*tMessageFunction)(tTraceMessageInfo const& msgInfo);
    struct tMediaInfo
    {
        tMessageFunction pFunction;
        char const* pName;
    };

    static CHBVersion const sRequiredServerVersion;
    static CHBTraceHelper* spThis;
    char* mpProcessName;
    UInt32 mProcessID;
    IHBTraceChannel* mpTraceChannel;
    CHBVersion mTSVersion;
    tMediaInfo mMediaInfos[4];
    CHBTraceScopeManager& mScopeManager;
    CHBTraceCallbackManager& mCallbackManager;
    IHBTracePersistence* mpPersistence;
    CHBStringVector mPersistenceLoadOrder;

public:
    static CHBTraceHelper* getInstancePtr();
    static CHBTraceHelper& getInstance();
    static CHBTraceHelper* getHelperPtr();
    void loadPersistent();
    void storePersistent();
    void killPersistent();
    void sendEntryMsg(char const* pStr, CHBTraceScopeDef const& scopeDef);
    void sendExitMsg(char const* pStr, CHBTraceScopeDef const& scopeDef);
    void sendFormattedMsg(char const* pStr, CHBTraceScopeDef const& scopeDef);
    void sendFormattedError(char const* pStr, CHBTraceScopeDef const& scopeDef);
    __attribute__((noinline)) void sendTraceMessage(CHBTraceMessageData const& message)
    {
        if (mpTraceChannel != 0)
        {
            mpTraceChannel->sendTraceMessage(message);
        }
    }
    bool isInSilentMode() const;

private:
    CHBTraceHelper(CHBTraceScopeManager& scopeManager, CHBTraceCallbackManager& callbackManager);
    void sendTraceMsg(HBTraceTypes::SubType subType, char const* pStr, CHBTraceScopeDef const& scopeDef);
    void sendLogMessage(HBTraceTypes::SubType subType, HBTraceTypes::LogMessageID msgID, char const* const pMessage);
    static void sendToTraceClient(tTraceMessageInfo const& msgInfo);
    static void sendToConsole(tTraceMessageInfo const& msgInfo);
    static void sendToSysLog(tTraceMessageInfo const& msgInfo);
    static void sendToKernelTrace(tTraceMessageInfo const& msgInfo);
    static void sendToNowhere(tTraceMessageInfo const& msgInfo);
    void handleCommand(UInt32 command, UInt32 value);
    void callCallback(CHBTraceCommand const& command);
    void sendProcessInfo();
    void sendScopeList();
    void sendCallbackCount();
    void sendCallbackList();
    void reloadPersistence();
    void setHandler(UInt8 mediaType, tMessageFunction pFunction, char const* pName);
    static char const* getPrefix(HBTraceTypes::SubType const subType);
    bool const isConnected() const;
    CHBTraceHelper(CHBTraceHelper const&);
    CHBTraceHelper& operator=(CHBTraceHelper const&);
};

inline void CHBTraceHelper::sendEntryMsg(char const* pStr, CHBTraceScopeDef const& scopeDef)
{
    sendTraceMsg(HBTraceTypes::TRACE_TYPE_SCOPE_ENTRY, pStr, scopeDef);
}

inline void CHBTraceHelper::sendExitMsg(char const* pStr, CHBTraceScopeDef const& scopeDef)
{
    sendTraceMsg(HBTraceTypes::TRACE_TYPE_SCOPE_EXIT, pStr, scopeDef);
}

inline void CHBTraceHelper::sendFormattedMsg(char const* pStr, CHBTraceScopeDef const& scopeDef)
{
    sendTraceMsg(HBTraceTypes::TRACE_TYPE_MSG, pStr, scopeDef);
}

inline void CHBTraceHelper::sendFormattedError(char const* pStr, CHBTraceScopeDef const& scopeDef)
{
    sendTraceMsg(HBTraceTypes::TRACE_TYPE_ERR, pStr, scopeDef);
}

inline bool const CHBTraceHelper::isConnected() const
{
    return mpTraceChannel != 0 && mpTraceChannel->isConnected();
}

#endif
