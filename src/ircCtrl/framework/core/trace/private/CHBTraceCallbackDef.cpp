#include "framework/core/trace/CHBTraceCallbackDef.hpp"
#include "framework/core/trace/private/CHBTraceCallbackManager.hpp"

CHBTraceCallbackDef::CHBTraceCallbackDef(
    TRACE_CALLBACK* pFunction, char const* const pName, char const* const pDescription)
    : mpFunction(pFunction), mpName(pName), mpDescription(pDescription), mpParameters(0), mpReturnValues(0),
      mCurrentParameterRow(0), mCurrentReturnValueRow(0), mParameterRows(0)
{
    CHBTraceCallbackManager::getInstance().add(*this);
}

CHBTraceCallbackDef::~CHBTraceCallbackDef()
{
    CHBTraceCallbackManager::getInstance().remove(*this);
    mpFunction = 0;
    delete mpParameters;
    mpParameters = 0;
    delete mpReturnValues;
    mpReturnValues = 0;
}
