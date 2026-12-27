#include "framework/core/oswrapper/HBSyslog.hpp"
#include "framework/core/stream/CHBByteStream.hpp"
#include "framework/core/stream/HBStreamable.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"
#include "framework/core/trace/IHBTracePersistence.hpp"
#include "framework/core/trace/private/CHBTraceScopeManager.hpp"

TRACE_SCOPE_DEF(framework_core_trace_CHBTraceScopeManager_persistence);

static CHBTraceScopeDef sgDummyScopeInstance("CHBTraceScopeManager_sDummy", 0);

CHBTraceScopeDef& CHBTraceScopeManager::sDummyScopeDef = sgDummyScopeInstance;
CHBTraceScopeManager* CHBTraceScopeManager::spInstance = 0;
CHBVersion const CHBTraceScopeManager::sTextFormatVersion(1, 0, 0);

namespace
{
inline bool isDummy(CHBTraceScopeDef const& scopeDef)
{
    return &scopeDef == &sgDummyScopeInstance;
}
}

CHBTraceScopeManager& CHBTraceScopeManager::getInstance()
{
    if (spInstance == 0)
    {
        spInstance = new CHBTraceScopeManager();
    }
    return *spInstance;
}

CHBTraceScopeManager::CHBTraceScopeManager()
    : mScopeDefs(100), mSettingsArePersistent(false), mIsProcessSilent(true)
{
}

UInt16 CHBTraceScopeManager::add(CHBTraceScopeDef& scopeDef)
{
    UInt16 ret = 0;
    if (!isDummy(scopeDef))
    {
        mScopeDefs.push_back(&scopeDef);
        ret = mScopeDefs.size() - 1;
    }
    return ret;
}

void CHBTraceScopeManager::remove(CHBTraceScopeDef& scopeDef)
{
    mScopeDefs.remove(&scopeDef);
}

CHBTraceScopeDef& CHBTraceScopeManager::getScopeDef(UInt32 scopeID)
{
    if (scopeID < static_cast<UInt32>(mScopeDefs.size()))
    {
        return *mScopeDefs[scopeID];
    }
    return sDummyScopeDef;
}

bool CHBTraceScopeManager::configureScope(UInt32 scopeID, UInt8 filter, UInt8 media, UInt8 eventCode)
{
    CHBTraceScopeDef& scopeDef = getScopeDef(scopeID);
    bool const ret = !isDummy(scopeDef);
    if (ret)
    {
        scopeDef.setFilter(filter);
        scopeDef.setMedia(media);
        scopeDef.setEventCode(eventCode);
    }
    return ret;
}

bool CHBTraceScopeManager::loadBinaryPersistence(IHBTracePersistence& persistence, char const* const pKey)
{
    TRACE_SCOPE(framework_core_trace_CHBTraceScopeManager_persistence);
    UInt16 const scopeCount = mScopeDefs.size();
    CHBByteStream data(scopeCount * 3 + 1);
    persistence.load(pKey, data);
    mSettingsArePersistent = false;
    if (data.size() == static_cast<UInt32>(scopeCount * 3 + 1))
    {
        data.resetRead();
        UInt8 silentMode = 0;
        data >> silentMode;
        mIsProcessSilent = silentMode == 1;
        for (UInt32 i = 0; i < scopeCount; ++i)
        {
            UInt8 scopeFilter = 0;
            UInt8 scopeMedia = 0;
            UInt8 scopeEventCode = 0;
            data >> scopeFilter >> scopeMedia >> scopeEventCode;
            configureScope(i, scopeFilter, scopeMedia, scopeEventCode);
        }
        mSettingsArePersistent = true;
    }
    else if (data.size() == 0 && !mSettingsArePersistent)
    {
        HBSyslog::logMsg(0, HBSyslog::Info, "Binary persistence for '%s' is empty.", pKey);
        localTraceServerScope.sendFormattedMessage("Binary persistence for '%s' is empty.", pKey);
    }
    else
    {
        UInt32 const persistentScopeCount = (data.size() - 1) / 3;
        UInt32 const actualScopeCount = scopeCount;
        HBSyslog::logMsg(0, HBSyslog::ExpectedError,
            "Binary persistence for '%s' does not match: expected %d scopes, but found %d.", pKey, actualScopeCount,
            persistentScopeCount);
        localTraceServerScope.sendFormattedError(
            "Binary persistence for '%s' does not match: expected %d scopes, but found %d.", pKey, actualScopeCount,
            persistentScopeCount);
        mSettingsArePersistent = false;
    }
    return mSettingsArePersistent;
}

bool CHBTraceScopeManager::storeBinaryPeristence(IHBTracePersistence& persistence, char const* const pKey)
{
    Int32 const scopeCount = mScopeDefs.size();
    CHBByteStream data(scopeCount * 3 + 1);
    UInt8 silentModeByte = mIsProcessSilent ? 1 : 0;
    data << silentModeByte;
    for (Int16 i = 0; i < scopeCount; ++i)
    {
        CHBTraceScopeDef const* const pScope = mScopeDefs[i];
        if (pScope != 0)
        {
            data << pScope->getFilter() << pScope->getMedia() << pScope->getEventCode();
        }
    }
    persistence.store(pKey, data);
    mSettingsArePersistent = true;
    return true;
}
