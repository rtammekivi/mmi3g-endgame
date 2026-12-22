#ifndef CGMANEUVERELEMENT_H
#define CGMANEUVERELEMENT_H

#pragma interface

#include "CHBString.h"

enum EManeuverEventType {
    RG_MET_NoSymbol = 0,
    RG_MET_NoInfo = 1,
    RG_MET_DirectionToDestination = 2,
    RG_MET_Arrived = 3,
    RG_MET_NearDestination = 4,
    RG_MET_ArrivedDestinationOffmap = 5,
    RG_MET_OffRoad = 6,
    RG_MET_OffMap = 7,
    RG_MET_NoRoute = 8,
    RG_MET_CalcRoute = 9,
    RG_MET_RecalcRoute = 10,
    RG_MET_FollowStreet = 11,
    RG_MET_ChangeLane = 12,
    RG_MET_Turn = 13,
    RG_MET_TurnOnMainroad = 14,
    RG_MET_ExitRight = 15,
    RG_MET_ExitLeft = 16,
    RG_MET_ServiceRoadRight = 17,
    RG_MET_ServiceRoadLeft = 18,
    RG_MET_Fork_2 = 19,
    RG_MET_Fork_3 = 20,
    RG_MET_RoundaboutTrsRight = 21,
    RG_MET_RoundaboutTrsLeft = 22,
    RG_MET_SquareTrsRight = 23,
    RG_MET_SquareTrsLeft = 24,
    RG_MET_Uturn = 25,
    RG_MET_ExitRoundaboutTrsRight = 26,
    RG_MET_ExitRoundaboutTrsLeft = 27,
    RG_MET_PrepareTurn = 28,
    RG_MET_PrepareRoundabout = 29,
    RG_MET_PrepareSquare = 30,
    RG_MET_PrepareUTurn = 31,
    RG_MET_ExitRightRampUp = 32,
    RG_MET_ExitRightRampDown = 33,
    RG_MET_ReservedForFutureExtensionsBegin = 34,
    RG_MET_ReservedForSidestreetsBegin = 128,
    RG_MET_ReservedForSidestreetsEnd = 255
};

class CGManeuverElement {
public:
    CGManeuverElement(EManeuverEventType type, unsigned char direction, unsigned char angle);
    CGManeuverElement(const CGManeuverElement &element);
    ~CGManeuverElement();
    const char *typeName(EManeuverEventType type) const __asm__("FUN_0833f7b0");
    bool operator==(const CGManeuverElement &element) const
    {
        if (this == &element)
            return true;
        return m_direction == element.m_direction && m_angle == element.m_angle && m_type == element.m_type;
    }
    CHBString toString() const __asm__("FUN_0833fa30");

private:
    EManeuverEventType m_type;
    unsigned char m_direction;
    unsigned char m_angle;
};

#endif
