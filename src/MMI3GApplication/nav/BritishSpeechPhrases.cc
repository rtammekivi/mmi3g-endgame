/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_094743e8");
extern const char approachingBend[] __asm__("s_09474418");
extern const char pleaseFollowBend[] __asm__("s_0947442c");
extern const char nowBend[] __asm__("s_09474444");
extern const char bend[] __asm__("s_09474450");
extern const char whenLeavingPleaseTurn[] __asm__("s_09474458");
extern const char prepareToTurn[] __asm__("s_09474474");
extern const char pleaseTurn[] __asm__("s_09474488");
extern const char nowTurn[] __asm__("s_09474498");
extern const char turn[] __asm__("s_094744a4");
extern const char whenLeavingPleaseGoStraightOn[] __asm__("s_094744ac");
extern const char pleaseTakeTheTurning[] __asm__("s_094744d0");
extern const char pleaseTakeTheTurning2[] __asm__("s_094744ec");
extern const char takeTheTurning[] __asm__("s_09474508");
extern const char prepareTo[] __asm__("s_0947451c");
extern const char please[] __asm__("s_09474528");
extern const char now[] __asm__("s_09474534");
extern const char argumentText[] __asm__("s_0947453c");
extern const char prepareToFollow[] __asm__("s_09474540");
extern const char pleaseFollow[] __asm__("s_09474554");
extern const char nowFollow[] __asm__("s_09474568");
extern const char nowGoStraightOnToFollow[] __asm__("s_09474578");
extern const char follow[] __asm__("s_09474598");
extern const char pleaseMoveOffTo[] __asm__("s_094745a4");
extern const char pleaseTakeTheExitOn[] __asm__("s_094745bc");
extern const char nowTakeTheeExitOn[] __asm__("s_094745d8");
extern const char takeTheExitOn[] __asm__("s_094745f0");
extern const char takeTheeExitOn[] __asm__("s_09474604");
extern const char followTheParallellLane[] __asm__("s_09474618");
extern const char pleaseTakeExitOn[] __asm__("s_09474634");
extern const char takeExitOn[] __asm__("s_0947464c");
extern const char prepareTo2[] __asm__("s_0947465c");
extern const char please2[] __asm__("s_09474668");
extern const char now2[] __asm__("s_09474674");
extern const char argumentText2[] __asm__("s_0947467c");
extern const char prepareToUTurn[] __asm__("s_09474680");
extern const char pleaseUTurnIfPossible[] __asm__("s_09474694");
extern const char uTurn[] __asm__("s_094746b0");
extern const char pleaseUTurn[] __asm__("s_094746b8");
extern const char nowUTurn[] __asm__("s_094746c8");
extern const char pleaseLeaveTherRoundaboutAtTheTurning[] __asm__("s_094746d4");
extern const char pleaseLeaveTherRoundaboutAtTheExit[] __asm__("s_09474700");
extern const char nowTurn2[] __asm__("s_0947472c");
extern const char approachingRoundabout[] __asm__("s_09474738");
extern const char roundabout[] __asm__("s_09474750");
extern const char pleaseGoStraightOnAcrossTherRoundabout[] __asm__("s_0947475c");
extern const char pleaseTurnOffTherRoundabout[] __asm__("s_0947478c");
extern const char nowTurnOffTherRoundabout[] __asm__("s_094747b0");
extern const char nowGoStraightOnAcrossTherRoundabout[] __asm__("s_094747d0");
extern const char approachingSquare[] __asm__("s_094747fc");
extern const char pleaseGoStraightOnAcrossTheSquare[] __asm__("s_09474810");
extern const char pleaseTurnOffTheSquare[] __asm__("s_09474838");
extern const char nowTurnOffTheSquare[] __asm__("s_09474854");
extern const char nowGoStraightOnAcrossTheSquare[] __asm__("s_09474870");
extern const char square[] __asm__("s_09474898");
extern const char youWillHaveReachedYour[] __asm__("s_094748a0");
extern const char youHaveReachedYour[] __asm__("s_094748c0");
extern const char yourWillBeAaCrossroadAhead[] __asm__("s_094748d8");
extern const char theCrossroadIsYour[] __asm__("s_094748fc");
extern const char theCrossroadIsYour2[] __asm__("s_09474914");
extern const char therRoundaboutIsYour[] __asm__("s_0947492c");
extern const char therRoundaboutIsYour2[] __asm__("s_09474948");
extern const char therRoundaboutIsYour3[] __asm__("s_09474964");
extern const char theSquareIsYour[] __asm__("s_09474980");
extern const char theSquareIsYour2[] __asm__("s_09474994");
extern const char approachingFerry[] __asm__("s_094749a8");
extern const char cautionFerry[] __asm__("s_094749bc");
extern const char cautionFerry2[] __asm__("s_094749cc");
extern const char approachingTollRoad[] __asm__("s_094749dc");
extern const char cautionTollRoad[] __asm__("s_094749f4");
extern const char cautionTollRoad2[] __asm__("s_09474a08");
extern const char approachingMotorailTrain[] __asm__("s_09474a1c");
extern const char cautionMotorailTrain[] __asm__("s_09474a38");
extern const char cautionMotorailTrain2[] __asm__("s_09474a54");
extern const char cautionTimeVariable[] __asm__("s_09474a6c");
extern const char cautionTimeVariable2[] __asm__("s_09474a84");
extern const char youHaveReachedPoint[] __asm__("s_09474a9c");
extern const char now3[] __asm__("s_09474ab4");
extern const char pleaseTurnTowardOClock[] __asm__("s_09474abc");
extern const char pleaseContinueInThisDirection[] __asm__("s_09474ad8");
extern const char bePreparedToEnterAnAreaWhereTurnBy[] __asm__("s_09474afc");
extern const char inDistYouWillEnterAnAreaWhereTurn[] __asm__("s_09474b4c");
extern const char youAreAboutToEnterAnAreaWhereTurn[] __asm__("s_09474b9c");
extern const char youAreCurrentLyInAnAreaWhereTurn[] __asm__("s_09474bec");
extern const char zfsGbDSageactionDNichtBehandelt[] __asm__("s_09474c3c");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_09474c68");
extern const char navigationIsNotActive[] __asm__("s_09474c88");
extern const char yourRouteBeingCalculated[] __asm__("s_09474ca4");
extern const char yourRouteBeingReCalculated[] __asm__("s_09474cc0");
extern const char yourRouteBeingReCalculatedDueToCurrentTraffic[] __asm__("s_09474ce0");
extern const char yourRouteBeingReCalculatedDueToTrafficMessa[] __asm__("s_09474d28");
extern const char youCanCommence[] __asm__("s_09474d68");
extern const char pleaseFollow2[] __asm__("s_09474d7c");
extern const char pleaseFollowTheeArrowOnTheDisplay[] __asm__("s_09474d8c");
extern const char theIsNearby[] __asm__("s_09474db4");
extern const char pleaseFollowForSomeTime[] __asm__("s_09474dc4");
extern const char pleaseFollow3[] __asm__("s_09474de0");
extern const char pleaseFollowTheParallellLane[] __asm__("s_09474df0");
extern const char follow2[] __asm__("s_09474e14");
extern const char andContinueToFollow[] __asm__("s_09474e20");
extern const char andContinueToFollow2[] __asm__("s_09474e3c");
extern const char onto[] __asm__("s_09474e58");
extern const char onto2[] __asm__("s_09474e60");
extern const char andThenImmediately[] __asm__("s_09474e68");
extern const char andThen[] __asm__("s_09474e80");
extern const char intoTheTunnel[] __asm__("s_09474e8c");
extern const char notIntoTheTunnel[] __asm__("s_09474e9c");
extern const char ontoTheBridge[] __asm__("s_09474eb0");
extern const char notOntoTheBridge[] __asm__("s_09474ec0");
extern const char intoTheMultiStoreyCarPark[] __asm__("s_09474ed4");
extern const char intoTheCarPark[] __asm__("s_09474ef4");
extern const char intoTherRestArea[] __asm__("s_09474f08");
extern const char intoThePetrolStation[] __asm__("s_09474f1c");
extern const char intoTheSideLane[] __asm__("s_09474f34");
extern const char useTheFerry[] __asm__("s_09474f48");
extern const char cautionTollRoad3[] __asm__("s_09474f58");
extern const char useTheMotorailTrain[] __asm__("s_09474f70");
extern const char theMultiStoreyCarParkIsYour[] __asm__("s_09474f88");
extern const char theCarParkIsYour[] __asm__("s_09474fac");
extern const char therRestAreaIsYour[] __asm__("s_09474fc4");
extern const char thenYouWillHaveReachedYour[] __asm__("s_09474fdc");
extern const char thenYourIsNearby[] __asm__("s_09475000");
extern const char toyYour[] __asm__("s_09475014");
extern const char cautionPedestrianZone[] __asm__("s_09475020");
extern const char cautionRestrictAccess[] __asm__("s_0947503c");
extern const char eta[] __asm__("s_09475058");
extern const char cautionFerryOnTheRoute[] __asm__("s_09475060");
extern const char cautionMotorailTrainOnTheRoute[] __asm__("s_0947507c");
extern const char cautionTollRoadOnTheRoute[] __asm__("s_094750a4");
extern const char cautionMotorwayOnTheRoute[] __asm__("s_094750c4");
extern const char cautionRestrictAccessOnTheRoute[] __asm__("s_094750e4");
extern const char cautionTunnelOnTheRoute[] __asm__("s_0947510c");
extern const char cautionTollStickerRequiredOnTheRoute[] __asm__("s_0947512c");
extern const char cautionSeasonallyRestrictedRoadOnTheRoute[] __asm__("s_09475158");
extern const char noRoutesCanBeCalculatedToThisDestinationp[] __asm__("s_0947518c");
extern const char arRouteWithAllTheSelectedSettingsCanNot[] __asm__("s_094751c0");
extern const char pleaseInsertNavigationCdNavcd[] __asm__("s_09475200");
extern const char yourIsOn[] __asm__("s_09475228");
extern const char zfsGbDSysactionDNichtBehandelt[] __asm__("s_09475234");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_09475260");

const char *britishSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082de3c0");
const char *britishSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082de990");

const char *britishSayActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return approachingBend;
    case 2:
        return pleaseFollowBend;
    case 3:
        return nowBend;
    case 4:
        return bend;
    case 5:
        return whenLeavingPleaseTurn;
    case 6:
        return prepareToTurn;
    case 7:
        return pleaseTurn;
    case 8:
        return nowTurn;
    case 9:
        return turn;
    case 10:
        return whenLeavingPleaseTurn;
    case 11:
        return whenLeavingPleaseGoStraightOn;
    case 12:
        return pleaseTakeTheTurning;
    case 13:
        return pleaseTakeTheTurning2;
    case 14:
        return takeTheTurning;
    case 15:
    case 16:
        return prepareTo;
    case 17:
    case 18:
        return please;
    case 19:
    case 20:
        return now;
    case 21:
    case 22:
        return argumentText;
    case 23:
    case 24:
        return prepareToFollow;
    case 25:
    case 26:
        return pleaseFollow;
    case 27:
        return nowFollow;
    case 28:
        return nowGoStraightOnToFollow;
    case 29:
    case 30:
        return follow;
    case 31:
        return pleaseMoveOffTo;
    case 33:
        return pleaseTakeTheExitOn;
    case 34:
        return nowTakeTheeExitOn;
    case 35:
        return takeTheExitOn;
    case 36:
        return takeTheeExitOn;
    case 37:
        return followTheParallellLane;
    case 38:
        return pleaseTakeExitOn;
    case 39:
        return takeExitOn;
    case 48:
        return prepareTo2;
    case 49:
        return please2;
    case 50:
        return now2;
    case 51:
        return argumentText2;
    case 64:
        return prepareTo;
    case 65:
        return please;
    case 66:
        return now;
    case 67:
        return argumentText;
    case 68:
    case 69:
        return prepareTo;
    case 70:
    case 71:
        return please;
    case 72:
    case 73:
        return now;
    case 74:
    case 75:
        return argumentText;
    case 40:
        return prepareToUTurn;
    case 41:
    case 42:
        return pleaseUTurnIfPossible;
    case 43:
        return uTurn;
    case 44:
        return prepareToUTurn;
    case 45:
        return pleaseUTurn;
    case 46:
        return nowUTurn;
    case 47:
        return uTurn;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return pleaseLeaveTherRoundaboutAtTheTurning;
        return pleaseLeaveTherRoundaboutAtTheExit;
    case 62:
        return nowTurn2;
    case 63:
        return emptyText;
    case 52:
        return approachingRoundabout;
    case 53:
        if (s_isRightHandTraffic)
            return pleaseLeaveTherRoundaboutAtTheTurning;
        return pleaseLeaveTherRoundaboutAtTheExit;
    case 54:
        return nowTurn2;
    case 55:
        return roundabout;
    case 82:
        return approachingRoundabout;
    case 84:
        return pleaseGoStraightOnAcrossTherRoundabout;
    case 83:
        return pleaseTurnOffTherRoundabout;
    case 85:
        return nowTurnOffTherRoundabout;
    case 86:
        return nowGoStraightOnAcrossTherRoundabout;
    case 87:
        return roundabout;
    case 76:
        return approachingSquare;
    case 78:
        return pleaseGoStraightOnAcrossTheSquare;
    case 77:
        return pleaseTurnOffTheSquare;
    case 79:
        return nowTurnOffTheSquare;
    case 80:
        return nowGoStraightOnAcrossTheSquare;
    case 81:
        return square;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return youWillHaveReachedYour;
    case 95:
        return youHaveReachedYour;
    case 96:
        return emptyText;
    case 97:
        return yourWillBeAaCrossroadAhead;
    case 98:
        return theCrossroadIsYour;
    case 99:
        return theCrossroadIsYour2;
    case 100:
        return theCrossroadIsYour2;
    case 101:
        return approachingRoundabout;
    case 102:
        return therRoundaboutIsYour;
    case 103:
        return therRoundaboutIsYour2;
    case 104:
        return therRoundaboutIsYour3;
    case 105:
        return approachingSquare;
    case 106:
        return theSquareIsYour;
    case 107:
        return theSquareIsYour2;
    case 108:
        return theSquareIsYour2;
    case 113:
        return approachingFerry;
    case 114:
        return cautionFerry;
    case 115:
    case 116:
        return cautionFerry2;
    case 117:
        return approachingTollRoad;
    case 118:
        return cautionTollRoad;
    case 119:
    case 120:
        return cautionTollRoad2;
    case 121:
        return approachingMotorailTrain;
    case 122:
        return cautionMotorailTrain;
    case 123:
    case 124:
        return cautionMotorailTrain2;
    case 125:
        return emptyText;
    case 126:
        return cautionTimeVariable;
    case 127:
    case 128:
        return cautionTimeVariable2;
    case 129:
        return youHaveReachedPoint;
    case 130:
    case 131:
        return now3;
    case 132:
        return pleaseTurnTowardOClock;
    case 133:
        return pleaseContinueInThisDirection;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return bePreparedToEnterAnAreaWhereTurnBy;
            case 141:
                return inDistYouWillEnterAnAreaWhereTurn;
            case 142:
                return youAreAboutToEnterAnAreaWhereTurn;
            case 143:
                return youAreCurrentLyInAnAreaWhereTurn;
            case 144:
                return emptyText;
            case 145:
                return emptyText;
            case 146:
                return emptyText;
            }
        }
        break;
    }
    rgTrace(s_errorTrace, zfsGbDSageactionDNichtBehandelt, 897, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *britishSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return navigationIsNotActive;
    case 2:
        return yourRouteBeingCalculated;
    case 3:
        return yourRouteBeingReCalculated;
    case 4:
        return yourRouteBeingReCalculatedDueToCurrentTraffic;
    case 5:
        return yourRouteBeingReCalculatedDueToTrafficMessa;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return youCanCommence;
    case 10:
    case 11:
        return pleaseFollow2;
    case 12:
        return pleaseFollowTheeArrowOnTheDisplay;
    case 15:
        return britishSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return theIsNearby;
    case 19:
        return emptyText;
    case 20:
        return britishSayActionText(94, flags);
    case 13:
        return pleaseFollowForSomeTime;
    case 14:
        return pleaseFollow3;
    case 21:
        return pleaseFollowTheParallellLane;
    case 22:
        return follow2;
    case 23:
        return andContinueToFollow;
    case 24:
        return andContinueToFollow2;
    case 25:
        return onto;
    case 26:
        return onto2;
    case 27:
        *flags |= 16;
        return andThenImmediately;
    case 28:
        return andThenImmediately;
    case 29:
    case 31:
        *flags |= 16;
        return andThen;
    case 30:
    case 32:
        return andThen;
    case 33:
        return intoTheTunnel;
    case 34:
        return notIntoTheTunnel;
    case 35:
        return ontoTheBridge;
    case 36:
        return notOntoTheBridge;
    case 37:
        return intoTheMultiStoreyCarPark;
    case 38:
        return intoTheCarPark;
    case 39:
        return intoTherRestArea;
    case 40:
        return intoThePetrolStation;
    case 41:
        return intoTheSideLane;
    case 42:
        return useTheFerry;
    case 43:
        return cautionTollRoad3;
    case 44:
        return useTheMotorailTrain;
    case 45:
        return theMultiStoreyCarParkIsYour;
    case 46:
        return theCarParkIsYour;
    case 47:
        return therRestAreaIsYour;
    case 48:
        return thenYouWillHaveReachedYour;
    case 49:
        return thenYourIsNearby;
    case 50:
        return toyYour;
    case 51:
        return cautionTimeVariable2;
    case 52:
        return cautionPedestrianZone;
    case 53:
        return cautionRestrictAccess;
    case 54:
        return eta;
    case 55:
        return cautionFerryOnTheRoute;
    case 56:
        return cautionMotorailTrainOnTheRoute;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return cautionTollRoadOnTheRoute;
    case 60:
        return cautionMotorwayOnTheRoute;
    case 61:
        return emptyText;
    case 62:
        return cautionRestrictAccessOnTheRoute;
    case 63:
        return cautionTunnelOnTheRoute;
    case 64:
        return emptyText;
    case 65:
        return cautionTollStickerRequiredOnTheRoute;
    case 66:
        return cautionSeasonallyRestrictedRoadOnTheRoute;
    case 67:
        return noRoutesCanBeCalculatedToThisDestinationp;
    case 68:
        return arRouteWithAllTheSelectedSettingsCanNot;
    case 69:
        return pleaseInsertNavigationCdNavcd;
    case 70:
        return britishSayActionText(143, flags);
    case 71:
        return yourIsOn;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsGbDSysactionDNichtBehandelt, 1116, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
