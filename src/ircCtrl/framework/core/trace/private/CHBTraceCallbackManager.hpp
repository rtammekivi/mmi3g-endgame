#ifndef CHBTRACECALLBACKMANAGER_HPP
#define CHBTRACECALLBACKMANAGER_HPP

#include "framework/core/containers/THBPtrVector.hpp"
#include "framework/core/trace/CHBTraceCallbackContext.hpp"
#include "framework/core/trace/CHBTraceCallbackDef.hpp"

class CHBByteStream;
class CHBTraceHelper;

class CHBTraceCallbackManager
{
    friend class CHBTraceCallbackDef;
    friend class CHBTraceHelper;

private:
    static CHBTraceCallbackManager* spInstance;
    THBPtrVector<CHBTraceCallbackDef> mCallbackDefs;
    CHBTraceCallbackContext mCallbackContext;

public:
    CHBTraceCallbackManager();
    ~CHBTraceCallbackManager();
    void add(CHBTraceCallbackDef& callbackDef);
    void remove(CHBTraceCallbackDef& callbackDef);

private:
    static CHBTraceCallbackManager& getInstance();
    Int32 getCount() const;
    UInt32 call(UInt16 act, UInt16 callbackID, CHBByteStream const& data);
    CHBTraceCallbackManager(CHBTraceCallbackManager const&);
    CHBTraceCallbackManager& operator=(CHBTraceCallbackManager const&);
};

#endif
