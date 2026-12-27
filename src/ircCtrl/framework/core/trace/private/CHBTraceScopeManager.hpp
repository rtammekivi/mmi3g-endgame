#ifndef CHBTRACESCOPEMANAGER_HPP
#define CHBTRACESCOPEMANAGER_HPP

#include "framework/core/base/CHBVersion.hpp"
#include "framework/core/containers/THBPtrVector.hpp"
#include "framework/core/trace/CHBTraceScopeDef.hpp"

class CHBTraceHelper;
class IHBTracePersistence;

class CHBTraceScopeManager
{
    friend class CHBTraceHelper;
    friend class CHBTraceScopeDef;

public:
    static CHBTraceScopeDef& sDummyScopeDef;

private:
    static CHBTraceScopeManager* spInstance;
    static CHBVersion const sTextFormatVersion;
    THBPtrVector<CHBTraceScopeDef> mScopeDefs;
    bool mSettingsArePersistent;
    bool mIsProcessSilent;

public:
    CHBTraceScopeManager();
    ~CHBTraceScopeManager();
    UInt16 add(CHBTraceScopeDef& scopeDef);
    void remove(CHBTraceScopeDef& scopeDef);
    bool configureScope(UInt32 scopeID, UInt8 filter, UInt8 media, UInt8 eventCode);
    bool loadBinaryPersistence(IHBTracePersistence& persistence, char const* const pKey);
    bool storeBinaryPeristence(IHBTracePersistence& persistence, char const* const pKey);
    bool const isProcessSilent() const;
    void setProcessSilent(bool isSilent);
    void setFilter(UInt32 scopeID, UInt8 filter);
    void setFilterRange(UInt32 firstID, UInt32 lastID, UInt8 filter);
    void setMediaRange(UInt32 firstID, UInt32 lastID, UInt8 media);

private:
    static CHBTraceScopeManager& getInstance();
    CHBTraceScopeDef& getScopeDef(UInt32 scopeID);
    CHBTraceScopeManager(CHBTraceScopeManager const&);
    CHBTraceScopeManager& operator=(CHBTraceScopeManager const&);
};

inline bool const CHBTraceScopeManager::isProcessSilent() const
{
    return mIsProcessSilent;
}

inline void CHBTraceScopeManager::setProcessSilent(bool isSilent)
{
    mIsProcessSilent = isSilent;
}

#endif
