/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CRouteEstimateC1Ev=0x081d2b90 _ZN15CRouteEstimatesC1Ev=0x081d2bc8 _ZTV16CTripDestination=0x09868c04 _ZN16CTripDestinationC1ERKS_=0x081d3838 _ZN18CSelectionCriteriaC1ERKS_=0x08e3abd4 _ZN11CTripChangeaSERKS_=0x081d2e7c memcpy=0x08049910 */
#include "CNavDeviceRouteCtrl.h"
#include "requestValue.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);

bool CRouteCapacity::operator==(const CRouteCapacity &other) const
{
    bool equal = true;
    if (this != &other) {
        equal = m_routes == other.m_routes;
        if (equal)
            equal = m_routeSize == other.m_routeSize;
        if (equal)
            equal = m_trips == other.m_trips;
        if (equal)
            equal = m_tripSize == other.m_tripSize;
    }
    return equal;
}

CRouteEstimates::CRouteEstimates()
    : m_routeHandle(requestValue<unsigned short>(0)), m_state(requestValue<unsigned char>(0)), m_progress(requestValue<unsigned short>(0))
{
}

CRouteEstimates &CRouteEstimates::operator=(const CRouteEstimates &other)
{
    if (&other != this) {
        m_routeHandle = other.m_routeHandle;
        m_state = other.m_state;
        m_progress = other.m_progress;
        m_route = other.m_route;
        m_avoided = other.m_avoided;
    }
    return *this;
}

CTripChange &CTripChange::operator=(const CTripChange &other)
{
    CTripChangeData::operator=(other);
    return *this;
}

CTripDestination::CTripDestination(const CTripDestination &other)
    : m_criteria(other.m_criteria), m_type(other.m_type), m_header(other.m_header)
{
    memcpy(m_data, other.m_data, sizeof(m_data));
}
