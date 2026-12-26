#ifndef CHBTRACECALLBACKMANAGER_HPP
#define CHBTRACECALLBACKMANAGER_HPP

#include "framework/core/containers/THBPtrVector.hpp"
#include "framework/core/trace/CHBTraceCallbackContext.hpp"
#include "framework/core/trace/CHBTraceCallbackDef.hpp"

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
    CHBTraceCallbackManager(CHBTraceCallbackManager const&);
    CHBTraceCallbackManager& operator=(CHBTraceCallbackManager const&);
};

#endif
