#ifndef CGROUTEOPTIONS_H
#define CGROUTEOPTIONS_H

#pragma interface

#include "CHBString.h"

enum ERouteCriterion {
    RC_None,
    RC_Fast,
    RC_Short,
    RC_DynamicFast,
    RC_DynamicShort,
    RC_Scenic,
    RC_DynamicScenic,
    RC_Waypoint,
    RC_Optimal,
    RC_DynamicOptimal
};

class CGRouteOptions {
public:
    CGRouteOptions(unsigned excluded);
    virtual ~CGRouteOptions();
    void setCriterion(ERouteCriterion criterion) __asm__("FUN_0833d0d8");
    void setExcludeMotorway(int isSet) __asm__("FUN_0833d234");
    void setExcludeFerry(int isSet) __asm__("FUN_0833d260");
    void setExcludeToll(int isSet) __asm__("FUN_0833d28c");
    void setExcludeTunnel(int isSet) __asm__("FUN_0833d2b8");
    void setExcludeLongRoadTrain(int isSet) __asm__("FUN_0833d2e4");
    void setExcludeSlope(int isSet) __asm__("FUN_0833d310");
    void setExcludeVignette(int isSet) __asm__("FUN_0833d33c");
    void setExcludeCarTrain(int isSet) __asm__("FUN_0833d368");
    void setAvoidToll(int isSet) __asm__("FUN_0833d5be");
    void setPreferVignette(int isSet) __asm__("FUN_0833dcf4");
    virtual ERouteCriterion criterion() const __asm__("FUN_0833d4c0");
    CHBString toString() const __asm__("FUN_0833e0d8");

private:
    union {
        unsigned m_flags;
        struct {
            unsigned m_isFast : 1;
            unsigned m_isShort : 1;
            unsigned m_isScenic : 1;
            unsigned m_isWaypoint : 1;
            unsigned m_isDynamic : 1;
            unsigned m_avoidMotorway : 1;
            unsigned m_avoidFerry : 1;
            unsigned m_avoidToll : 1;
            unsigned m_avoidTunnel : 1;
            unsigned m_avoidLongRoadTrain : 1;
            unsigned m_avoidSlope : 1;
            unsigned m_avoidVignette : 1;
            unsigned m_avoidCarTrain : 1;
            unsigned m_avoidTimeDependent : 1;
            unsigned m_avoidUnpaved : 1;
            unsigned m_avoidBorder : 1;
            unsigned m_avoidPedestrianZone : 1;
            unsigned m_excludeMotorway : 1;
            unsigned m_excludeFerry : 1;
            unsigned m_excludeToll : 1;
            unsigned m_excludeTunnel : 1;
            unsigned m_excludeLongRoadTrain : 1;
            unsigned m_excludeSlope : 1;
            unsigned m_excludeVignette : 1;
            unsigned m_excludeCarTrain : 1;
            unsigned m_excludeTimeDependent : 1;
            unsigned m_excludeUnpaved : 1;
            unsigned m_excludeBorder : 1;
            unsigned m_excludePedestrianZone : 1;
            unsigned m_useEta : 1;
            unsigned m_unused : 1;
            unsigned m_isExtended : 1;
        };
    };
    union {
        unsigned m_extendedFlags;
        struct {
            unsigned m_useDestinationCar : 1;
            unsigned m_preferMotorway : 1;
            unsigned m_preferFerry : 1;
            unsigned m_preferToll : 1;
            unsigned m_preferTunnel : 1;
            unsigned m_preferLongRoadTrain : 1;
            unsigned m_preferSlope : 1;
            unsigned m_preferVignette : 1;
            unsigned m_preferCarTrain : 1;
            unsigned m_preferTimeDependent : 1;
            unsigned m_preferUnpaved : 1;
            unsigned m_preferBorder : 1;
            unsigned m_preferPedestrianZone : 1;
            unsigned m_isFirstAlternative : 1;
            unsigned m_isSecondAlternative : 1;
            unsigned m_isThirdAlternative : 1;
            unsigned m_isFourthAlternative : 1;
            unsigned m_isTrailNearestPoint : 1;
            unsigned m_isTrailReverse : 1;
            unsigned m_isOptimal : 1;
        };
    };
};

#endif
