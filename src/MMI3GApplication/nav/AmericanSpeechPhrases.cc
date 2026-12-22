/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_0946c3d4");
extern const char youAreApproachingCurve[] __asm__("s_0946c408");
extern const char followCurve[] __asm__("s_0946c424");
extern const char nowFollowCurve[] __asm__("s_0946c434");
extern const char followCurve2[] __asm__("s_0946c448");
extern const char whenLeavingTurn[] __asm__("s_0946c458");
extern const char prepareToTurn[] __asm__("s_0946c46c");
extern const char turn[] __asm__("s_0946c480");
extern const char nowTurn[] __asm__("s_0946c488");
extern const char turn2[] __asm__("s_0946c494");
extern const char whenLeavingKeepStraightOn[] __asm__("s_0946c49c");
extern const char takeTheTurn[] __asm__("s_0946c4bc");
extern const char takeTheTurn2[] __asm__("s_0946c4cc");
extern const char takeTheTurn3[] __asm__("s_0946c4e0");
extern const char prepareToKeep[] __asm__("s_0946c4f0");
extern const char keep[] __asm__("s_0946c504");
extern const char nowKeep[] __asm__("s_0946c50c");
extern const char keep2[] __asm__("s_0946c518");
extern const char follow[] __asm__("s_0946c520");
extern const char followStraightOn[] __asm__("s_0946c52c");
extern const char nowFollow[] __asm__("s_0946c540");
extern const char nowFollowStraightOn[] __asm__("s_0946c550");
extern const char follow2[] __asm__("s_0946c568");
extern const char followStraightOn2[] __asm__("s_0946c574");
extern const char exit[] __asm__("s_0946c588");
extern const char takeTheExit[] __asm__("s_0946c590");
extern const char nowExit[] __asm__("s_0946c5a0");
extern const char takeTheExit2[] __asm__("s_0946c5ac");
extern const char takeTheeExit[] __asm__("s_0946c5bc");
extern const char followTheParallellLane[] __asm__("s_0946c5d0");
extern const char takeExit[] __asm__("s_0946c5ec");
extern const char takeExit2[] __asm__("s_0946c5f8");
extern const char prepareToKeep2[] __asm__("s_0946c608");
extern const char keep3[] __asm__("s_0946c61c");
extern const char nowKeep2[] __asm__("s_0946c624");
extern const char keep4[] __asm__("s_0946c630");
extern const char prepareToUTurn[] __asm__("s_0946c638");
extern const char uTurnIfPossible[] __asm__("s_0946c64c");
extern const char uTurn[] __asm__("s_0946c660");
extern const char uTurn2[] __asm__("s_0946c668");
extern const char nowUTurn[] __asm__("s_0946c670");
extern const char leaveTheTrafficCircleAtTheTurn[] __asm__("s_0946c67c");
extern const char leaveTheTrafficCircleAtTheExitp[] __asm__("s_0946c6a4");
extern const char nowTurn2[] __asm__("s_0946c6cc");
extern const char youAreApproachingAaTrafficCircle[] __asm__("s_0946c6d8");
extern const char enterTheTrafficCircle[] __asm__("s_0946c700");
extern const char goStraightOnAcrossTheTrafficCircle[] __asm__("s_0946c71c");
extern const char takToExitTheTrafficCircle[] __asm__("s_0946c748");
extern const char nowTakToExitTheTrafficCircle[] __asm__("s_0946c768");
extern const char nowGoStraightOnAcrossTheTrafficCircle[] __asm__("s_0946c78c");
extern const char youAreApproachingAaSquare[] __asm__("s_0946c7bc");
extern const char continueStraightAcrossTheSquare[] __asm__("s_0946c7dc");
extern const char turnToExitTheSquare[] __asm__("s_0946c800");
extern const char nowTurnToExitTheSquare[] __asm__("s_0946c81c");
extern const char nowContinueStraightAcrossTheSquare[] __asm__("s_0946c83c");
extern const char enterTheSquare[] __asm__("s_0946c864");
extern const char youWillReachYour[] __asm__("s_0946c878");
extern const char youHaveReachedYour[] __asm__("s_0946c890");
extern const char yourIsAaCrossRoadAhead[] __asm__("s_0946c8a8");
extern const char theCrossRoadIsYour[] __asm__("s_0946c8c8");
extern const char theCrossRoadIsYour2[] __asm__("s_0946c8e4");
extern const char theTrafficCircleIsYour[] __asm__("s_0946c900");
extern const char theTrafficCircleIsYour2[] __asm__("s_0946c91c");
extern const char theSquareIsYour[] __asm__("s_0946c938");
extern const char theSquareIsYour2[] __asm__("s_0946c94c");
extern const char youAreApproachingAaFerry[] __asm__("s_0946c960");
extern const char cautionFerry[] __asm__("s_0946c980");
extern const char cautionFerry2[] __asm__("s_0946c990");
extern const char youAreApproachingAaTollRoad[] __asm__("s_0946c9a0");
extern const char cautionTollRoad[] __asm__("s_0946c9c4");
extern const char cautionTollRoad2[] __asm__("s_0946c9dc");
extern const char youAreApproachingACarTrain[] __asm__("s_0946c9f0");
extern const char cautionCarTrain[] __asm__("s_0946ca10");
extern const char cautionCarTrain2[] __asm__("s_0946ca24");
extern const char cautionTimeRestrictedTraffic[] __asm__("s_0946ca38");
extern const char cautionTimeRestrictedTraffic2[] __asm__("s_0946ca5c");
extern const char youHaveReachedPoint[] __asm__("s_0946ca80");
extern const char nowContinueStraightOn[] __asm__("s_0946ca98");
extern const char turnTowardSOClock[] __asm__("s_0946cab4");
extern const char continueInThisDirection[] __asm__("s_0946cacc");
extern const char bePreparedToEnterAnAreaWhereTurnBy[] __asm__("s_0946cae8");
extern const char youWillEnterAnAreaWhereTurnByTurn[] __asm__("s_0946cb38");
extern const char youAreAboutToEnterAnAreaWhereTurn[] __asm__("s_0946cb80");
extern const char youAreCurrentLyInAnAreaWhereTurn[] __asm__("s_0946cbd0");
extern const char zfsUsaDSageactionDNichtBehandelt[] __asm__("s_0946cc20");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_0946cc4c");
extern const char navigationIsNotActive[] __asm__("s_0946cc6c");
extern const char yourRouteBeingCalculated[] __asm__("s_0946cc88");
extern const char yourRouteBeingReCalculated[] __asm__("s_0946cca4");
extern const char yourRouteBeingReCalculatedDueToTrafficInformation[] __asm__("s_0946ccc4");
extern const char youCanSetOff[] __asm__("s_0946cd04");
extern const char follow3[] __asm__("s_0946cd14");
extern const char followTheeArrowOnTheDisplay[] __asm__("s_0946cd1c");
extern const char theIsNearby[] __asm__("s_0946cd40");
extern const char continueToFollow[] __asm__("s_0946cd50");
extern const char follow4[] __asm__("s_0946cd64");
extern const char followTheParallellLane2[] __asm__("s_0946cd70");
extern const char follow5[] __asm__("s_0946cd8c");
extern const char andContinueToFollow[] __asm__("s_0946cd98");
extern const char andContinueToFollow2[] __asm__("s_0946cdb4");
extern const char onto[] __asm__("s_0946cdd0");
extern const char onto2[] __asm__("s_0946cdd8");
extern const char andThenImmediately[] __asm__("s_0946cde0");
extern const char andThen[] __asm__("s_0946cdf8");
extern const char intoTheTunnel[] __asm__("s_0946ce04");
extern const char notIntoTheTunnel[] __asm__("s_0946ce14");
extern const char ontoTheBridge[] __asm__("s_0946ce28");
extern const char notOntoTheBridge[] __asm__("s_0946ce38");
extern const char intoTheParkingGarage[] __asm__("s_0946ce4c");
extern const char intoTheParkingLot[] __asm__("s_0946ce64");
extern const char intoTherRestArea[] __asm__("s_0946ce7c");
extern const char intoTheGasStation[] __asm__("s_0946ce90");
extern const char intoTheSideLane[] __asm__("s_0946cea8");
extern const char useTheFerry[] __asm__("s_0946cebc");
extern const char cautionTollRoad3[] __asm__("s_0946cecc");
extern const char useTheCarTrain[] __asm__("s_0946cee4");
extern const char theParkingGarageIsYour[] __asm__("s_0946cef8");
extern const char theParkingLotIsYour[] __asm__("s_0946cf14");
extern const char therRestAreaIsYour[] __asm__("s_0946cf30");
extern const char thenYourIsNearby[] __asm__("s_0946cf48");
extern const char thenYouWillHaveReachedYour[] __asm__("s_0946cf60");
extern const char toyYour[] __asm__("s_0946cf88");
extern const char cautionPedestrianZone[] __asm__("s_0946cf94");
extern const char cautionRestrictAccess[] __asm__("s_0946cfb0");
extern const char eta[] __asm__("s_0946cfcc");
extern const char cautionFerryOnTheRoute[] __asm__("s_0946cfd4");
extern const char cautionCarTrainOnTheRoute[] __asm__("s_0946cff0");
extern const char cautionTollRoadOnTheRoute[] __asm__("s_0946d010");
extern const char cautionHighwayOnTheRoute[] __asm__("s_0946d034");
extern const char cautionRestrictAccessOnTheRoute[] __asm__("s_0946d054");
extern const char cautionTunnelOnTheRoute[] __asm__("s_0946d07c");
extern const char cautionTollStickerRequiredOnTheRoute[] __asm__("s_0946d09c");
extern const char noRoutesCanBeCalculatedToThisDestinationp[] __asm__("s_0946d0c8");
extern const char arRouteWithAllTheSelectedSettingsCanNot[] __asm__("s_0946d0fc");
extern const char insertNavigationCdNavcd[] __asm__("s_0946d13c");
extern const char yourIsOn[] __asm__("s_0946d15c");
extern const char zfsUsaDSysactionDNichtBehandelt[] __asm__("s_0946d168");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_0946d194");

const char *americanSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082d5304");
const char *americanSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082d58e8");

const char *americanSayActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return youAreApproachingCurve;
    case 2:
        return followCurve;
    case 3:
        return nowFollowCurve;
    case 4:
        return followCurve2;
    case 5:
        return whenLeavingTurn;
    case 6:
        return prepareToTurn;
    case 7:
        return turn;
    case 8:
        return nowTurn;
    case 9:
        return turn2;
    case 10:
        return whenLeavingTurn;
    case 11:
        return whenLeavingKeepStraightOn;
    case 12:
        return takeTheTurn;
    case 13:
        return takeTheTurn2;
    case 14:
        return takeTheTurn3;
    case 15:
    case 16:
        return prepareToKeep;
    case 17:
    case 18:
        return keep;
    case 19:
    case 20:
        return nowKeep;
    case 21:
    case 22:
        return keep2;
    case 23:
    case 24:
        return prepareToKeep;
    case 25:
        return follow;
    case 26:
        return followStraightOn;
    case 27:
        return nowFollow;
    case 28:
        return nowFollowStraightOn;
    case 29:
        return follow2;
    case 30:
        return followStraightOn2;
    case 31:
        return exit;
    case 33:
        return takeTheExit;
    case 34:
        return nowExit;
    case 35:
        return takeTheExit2;
    case 36:
        return takeTheeExit;
    case 37:
        return followTheParallellLane;
    case 38:
        return takeExit;
    case 39:
        return takeExit2;
    case 48:
        return prepareToKeep2;
    case 49:
        return keep3;
    case 50:
        return nowKeep2;
    case 51:
        return keep4;
    case 64:
        return prepareToKeep;
    case 65:
        return keep;
    case 66:
        return nowKeep;
    case 67:
        return keep2;
    case 68:
    case 69:
        return prepareToKeep;
    case 70:
    case 71:
        return keep;
    case 72:
    case 73:
        return nowKeep;
    case 74:
    case 75:
        return keep2;
    case 40:
        return prepareToUTurn;
    case 41:
    case 42:
        return uTurnIfPossible;
    case 43:
        return uTurn;
    case 44:
        return prepareToUTurn;
    case 45:
        return uTurn2;
    case 46:
        return nowUTurn;
    case 47:
        return uTurn;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return leaveTheTrafficCircleAtTheTurn;
        return leaveTheTrafficCircleAtTheExitp;
    case 62:
        return nowTurn2;
    case 63:
        return emptyText;
    case 52:
        return youAreApproachingAaTrafficCircle;
    case 53:
        if (s_isRightHandTraffic)
            return leaveTheTrafficCircleAtTheTurn;
        return leaveTheTrafficCircleAtTheExitp;
    case 54:
        return nowTurn2;
    case 55:
        return enterTheTrafficCircle;
    case 82:
        return youAreApproachingAaTrafficCircle;
    case 84:
        return goStraightOnAcrossTheTrafficCircle;
    case 83:
        return takToExitTheTrafficCircle;
    case 85:
        return nowTakToExitTheTrafficCircle;
    case 86:
        return nowGoStraightOnAcrossTheTrafficCircle;
    case 87:
        return enterTheTrafficCircle;
    case 76:
        return youAreApproachingAaSquare;
    case 78:
        return continueStraightAcrossTheSquare;
    case 77:
        return turnToExitTheSquare;
    case 79:
        return nowTurnToExitTheSquare;
    case 80:
        return nowContinueStraightAcrossTheSquare;
    case 81:
        return enterTheSquare;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return youWillReachYour;
    case 95:
        return youHaveReachedYour;
    case 96:
        return emptyText;
    case 97:
        return yourIsAaCrossRoadAhead;
    case 98:
        return theCrossRoadIsYour;
    case 99:
        return theCrossRoadIsYour2;
    case 100:
        return theCrossRoadIsYour2;
    case 101:
        return youAreApproachingAaTrafficCircle;
    case 102:
        return theTrafficCircleIsYour;
    case 103:
        return theTrafficCircleIsYour2;
    case 104:
        return theTrafficCircleIsYour2;
    case 105:
        return youAreApproachingAaSquare;
    case 106:
        return theSquareIsYour;
    case 107:
        return theSquareIsYour2;
    case 108:
        return theSquareIsYour2;
    case 113:
        return youAreApproachingAaFerry;
    case 114:
        return cautionFerry;
    case 115:
    case 116:
        return cautionFerry2;
    case 117:
        return youAreApproachingAaTollRoad;
    case 118:
        return cautionTollRoad;
    case 119:
    case 120:
        return cautionTollRoad2;
    case 121:
        return youAreApproachingACarTrain;
    case 122:
        return cautionCarTrain;
    case 123:
    case 124:
        return cautionCarTrain2;
    case 125:
        return emptyText;
    case 126:
        return cautionTimeRestrictedTraffic;
    case 127:
    case 128:
        return cautionTimeRestrictedTraffic2;
    case 129:
        return youHaveReachedPoint;
    case 130:
        return nowTurn;
    case 131:
        return nowContinueStraightOn;
    case 132:
        return turnTowardSOClock;
    case 133:
        return continueInThisDirection;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return bePreparedToEnterAnAreaWhereTurnBy;
            case 141:
                return youWillEnterAnAreaWhereTurnByTurn;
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
    rgTrace(s_errorTrace, zfsUsaDSageactionDNichtBehandelt, 705, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *americanSystemActionText(unsigned int action, unsigned short *flags)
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
    case 5:
        return yourRouteBeingReCalculatedDueToTrafficInformation;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return youCanSetOff;
    case 10:
        return follow3;
    case 12:
        return followTheeArrowOnTheDisplay;
    case 15:
        return americanSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return theIsNearby;
    case 19:
        return emptyText;
    case 20:
        return americanSayActionText(94, flags);
    case 11:
    case 13:
        return continueToFollow;
    case 14:
        return follow4;
    case 21:
        return followTheParallellLane2;
    case 22:
        return follow5;
    case 23:
        return andContinueToFollow;
    case 24:
        return andContinueToFollow2;
    case 25:
        return onto;
    case 26:
        return onto2;
    case 27:
        *flags |= 48;
        return andThenImmediately;
    case 28:
        *flags |= 32;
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
        return intoTheParkingGarage;
    case 38:
        return intoTheParkingLot;
    case 39:
        return intoTherRestArea;
    case 40:
        return intoTheGasStation;
    case 41:
        return intoTheSideLane;
    case 42:
        return useTheFerry;
    case 43:
        return cautionTollRoad3;
    case 44:
        return useTheCarTrain;
    case 45:
        return theParkingGarageIsYour;
    case 46:
        return theParkingLotIsYour;
    case 47:
        return therRestAreaIsYour;
    case 49:
        return thenYourIsNearby;
    case 48:
        return thenYouWillHaveReachedYour;
    case 50:
        return toyYour;
    case 51:
        return cautionTimeRestrictedTraffic2;
    case 52:
        return cautionPedestrianZone;
    case 53:
        return cautionRestrictAccess;
    case 54:
        return eta;
    case 55:
        return cautionFerryOnTheRoute;
    case 56:
        return cautionCarTrainOnTheRoute;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return cautionTollRoadOnTheRoute;
    case 60:
        return cautionHighwayOnTheRoute;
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
        return emptyText;
    case 67:
        return noRoutesCanBeCalculatedToThisDestinationp;
    case 68:
        return arRouteWithAllTheSelectedSettingsCanNot;
    case 69:
        return insertNavigationCdNavcd;
    case 70:
        return americanSayActionText(143, flags);
    case 71:
        return yourIsOn;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsUsaDSysactionDNichtBehandelt, 922, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
