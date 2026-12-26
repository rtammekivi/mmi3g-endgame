#include "framework/core/trace/private/CHBTraceCallbackManager.hpp"

CHBTraceCallbackManager* CHBTraceCallbackManager::spInstance = 0;

namespace
{
Int32 dummy(Int32)
{
    return 0;
}

CHBTraceCallbackDef sgDummyCallbackInstance(dummy, "dummy", "dummy");

inline bool isDummy(CHBTraceCallbackDef const& callbackDef)
{
    return &callbackDef == &sgDummyCallbackInstance;
}
}

CHBTraceCallbackManager::CHBTraceCallbackManager()
    : mCallbackDefs(100), mCallbackContext()
{
}

void CHBTraceCallbackManager::add(CHBTraceCallbackDef& callbackDef)
{
    if (!isDummy(callbackDef))
    {
        mCallbackDefs.push_back(&callbackDef);
    }
}

void CHBTraceCallbackManager::remove(CHBTraceCallbackDef& callbackDef)
{
    if (!isDummy(callbackDef))
    {
        mCallbackDefs.remove(&callbackDef);
    }
}

CHBTraceCallbackManager& CHBTraceCallbackManager::getInstance()
{
    if (spInstance == 0)
    {
        spInstance = new CHBTraceCallbackManager();
    }
    return *spInstance;
}
