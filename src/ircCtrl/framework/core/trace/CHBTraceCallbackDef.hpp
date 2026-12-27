#ifndef CHBTRACECALLBACKDEF_HPP
#define CHBTRACECALLBACKDEF_HPP

#include "framework/core/containers/THBPtrVector.hpp"

class CHBTraceCallbackParam;
class CHBTraceCallbackRetVal;

extern "C" typedef Int32 TRACE_CALLBACK(Int32);

class CHBTraceCallbackDef
{
private:
    TRACE_CALLBACK* mpFunction;
    char const* const mpName;
    char const* const mpDescription;
    THBPtrVector<CHBTraceCallbackParam>* mpParameters;
    THBPtrVector<CHBTraceCallbackRetVal>* mpReturnValues;
    UInt16 mCurrentParameterRow;
    UInt16 mCurrentReturnValueRow;
    UInt16 mParameterRows;

public:
    CHBTraceCallbackDef(TRACE_CALLBACK* pFunction, char const* const pName, char const* const pDescription);
    ~CHBTraceCallbackDef();

private:
    CHBTraceCallbackDef();
    CHBTraceCallbackDef(CHBTraceCallbackDef const&);
    CHBTraceCallbackDef& operator=(CHBTraceCallbackDef const&);
};

#define TRACE_CALLBACK_DEF(name, description) \
    extern "C" Int32 name(Int32); \
    namespace HBCallbacks \
    { \
    namespace HB##name \
    { \
    static CHBTraceCallbackDef callback(name, #name, description); \
    } \
    }

#endif
