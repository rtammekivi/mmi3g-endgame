#include "framework/core/trace/CHBTraceScope.hpp"
#include "framework/debugcomm/component/CHBComponent.hpp"

TRACE_SCOPE_DEF(framework_debugcomm_component_CHBComponent_CHBComponentReferenceSingleton_setComponentReference);

CHBComponent::CHBComponentReferenceSingleton CHBComponent::sComponentReference;

HBComponentReference CHBComponent::CHBComponentReferenceSingleton::getComponentReference() const
{
    HBComponentReference ret = 0x7fff7fff;
    TLSEntry const* pEntry = get();
    if (pEntry != 0)
    {
        ret = pEntry->unsignedInteger;
    }
    return ret;
}

void CHBComponent::CHBComponentReferenceSingleton::initialize(TLSEntry& entry)
{
    entry.unsignedInteger = 0x7fff7fff;
}

void CHBComponent::CHBComponentReferenceSingleton::destroy(TLSEntry& entry)
{
    entry.unsignedInteger = 0x7fff7fff;
}

HBComponentReference CHBComponent::getCurrentComponentReference()
{
    HBComponentReference ret = 0xffff7fff;
    if (CHBThread::isFrameworkThread())
    {
        ret = sComponentReference.getComponentReference();
    }
    return ret;
}
