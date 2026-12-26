#include "framework/core/trace/CHBTraceScopeDef.hpp"
#include "framework/core/trace/private/CHBTraceScopeManager.hpp"

CHBTraceScopeDef::CHBTraceScopeDef(char const* const pName)
    : mpName(pName), mFilter(0), mMedia(1), mEventCode(0), mID(0)
{
    mID = CHBTraceScopeManager::getInstance().add(*this);
}

CHBTraceScopeDef::CHBTraceScopeDef(char const* const pName, UInt8 filter)
    : mpName(pName), mFilter(filter), mMedia(1), mEventCode(0), mID(0)
{
    mID = CHBTraceScopeManager::getInstance().add(*this);
}

CHBTraceScopeDef::~CHBTraceScopeDef()
{
    mID = 0;
    CHBTraceScopeManager::getInstance().remove(*this);
}
