#include "framework/core/trace/CHBTraceScope.hpp"
#include "framework/debugcomm/component/CHBComponentInfo.hpp"

TRACE_SCOPE_DEF(framework_debugcomm_component_CHBComponentInfo_checkLogDevDeclaration);

CHBComponentInfo CHBComponentInfo::sNoComponentInfoAvailable("NoComponentInfoAvailable");
InfoMap const* CHBComponentInfo::spMap = 0;

CHBComponentInfo const& CHBComponentInfo::getNull()
{
    return sNoComponentInfoAvailable;
}

CHBComponentInfo::CHBComponentInfo(char const* pName)
    : mpName(pName)
{
}

CHBComponentInfo const& CHBComponentInfo::getComponentInfo(HBComponentReference const& reference)
{
    if (spMap != 0)
    {
        Int32 pos = spMap->find(reference);
        if (pos != -1)
        {
            return *spMap->get(pos).getValue();
        }
    }
    return getNull();
}
