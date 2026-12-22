#ifndef CSPEECHPHRASE_H
#define CSPEECHPHRASE_H

#pragma interface

#include "CSpeechAnnouncement.h"

void *operator new(unsigned size, void *memory) throw() __asm__("FUN_082f838c");

class CSpeechPhrase {
public:
    virtual ~CSpeechPhrase();
    virtual int canFollow() const;
    virtual const char *name() const;
    virtual void setStreetNumber(int number);
    virtual void setMediaKind(int kind);
    virtual void setCompass(int compass);
    virtual void setNumberSuffix(const char *suffix);
    virtual void setValue(int value);
    virtual void setCount(int count);
    virtual void setNumberPrefix(const char *prefix);
    virtual void vf11();
    virtual void setTurnCount(int count);
    virtual void setConnection(int connection);
    virtual void setStreetName(const char *name);
    virtual void setPlaceName(const char *name);
    virtual void setTargetName(const char *name);
    virtual void setWaypoint(int waypoint);
    virtual void setUnit(int unit);
    virtual void setGender(int gender);
    virtual void setExitSuffix(const char *suffix);
    virtual void setDestinationNumber(int number);
    virtual void setRoadFeature(int feature);
    virtual void setExitNumber(int number);
    virtual void setSide(int side);
    virtual void setDestinationType(int type);
    virtual void setExit(int exit);
    virtual void setExitDirection(int direction);
    virtual void setMinutes(int minutes);
    virtual void vf29();
    virtual void setExitCount(int count);
    virtual void setHours(int hours);
    virtual void setTimeFormat(int format);
    virtual void setDirection(int direction);
    virtual void setRoadType(int type);
    virtual void setHour(int hour);
    void setPriority(int priority) __asm__("FUN_082f368a");
    int attach(CSpeechPhrase *phrase) __asm__("FUN_082f9388");

private:
    int m_4[2];
    int m_priority;
    int m_16;
    int m_isCombined;
};

class CFDWaypointGuidanceNow : public CSpeechPhrase {
public:
    CFDWaypointGuidanceNow();
};

class CFDWaypointGuidanceMvrNow : public CSpeechPhrase {
public:
    CFDWaypointGuidanceMvrNow();
};

class CFDTurnOffPreparation : public CSpeechPhrase {
public:
    CFDTurnOffPreparation();
};

class CFDTurnOffApproach : public CSpeechPhrase {
public:
    CFDTurnOffApproach();
};

class CFDRoundaboutApproach : public CSpeechPhrase {
public:
    CFDRoundaboutApproach();
};

class CFDIntoStreetnameAdditional : public CSpeechPhrase {
public:
    CFDIntoStreetnameAdditional();
};

class CFDDestinationNow : public CSpeechPhrase {
public:
    CFDDestinationNow();
    virtual ~CFDDestinationNow();
    virtual const char *name() const __asm__("FUN_082fcd84");
    virtual void setDestinationNumber(int number) __asm__("FUN_082fcde8");
    virtual void setDestinationType(int type) __asm__("FUN_082fcdac");
};

class CFDFollowingOnwardNumberedStreetAdditional : public CSpeechPhrase {
public:
    CFDFollowingOnwardNumberedStreetAdditional();
};

class CFDFollowingNumberedStreetAdditional : public CSpeechPhrase {
public:
    CFDFollowingNumberedStreetAdditional();
};

class CFDOntoNumberedStreetAdditional : public CSpeechPhrase {
public:
    CFDOntoNumberedStreetAdditional();
};

class CFDFollowStreetCombination : public CSpeechPhrase {
public:
    CFDFollowStreetCombination();
};

class CFDCurveCombination : public CSpeechPhrase {
public:
    CFDCurveCombination();
};

class CFDDriveCombination : public CSpeechPhrase {
public:
    CFDDriveCombination();
};

class CFDTurnOffCombination : public CSpeechPhrase {
public:
    CFDTurnOffCombination();
};

class CFDDestinationTypeAdditional : public CSpeechPhrase {
public:
    CFDDestinationTypeAdditional();
};

class CFDDestinationStreetAdditional : public CSpeechPhrase {
public:
    CFDDestinationStreetAdditional();
};

class CFDRoadAttributesAdditional : public CSpeechPhrase {
public:
    CFDRoadAttributesAdditional();
};

class CFDPrepSpecialPointAdditional : public CSpeechPhrase {
public:
    CFDPrepSpecialPointAdditional();
};

class CFDUseRoadfeatureAdditional : public CSpeechPhrase {
public:
    CFDUseRoadfeatureAdditional();
};

class CFDUturnCombination : public CSpeechPhrase {
public:
    CFDUturnCombination();
};

class CFDRoundaboutCombination : public CSpeechPhrase {
public:
    CFDRoundaboutCombination();
};

class CFDSquareCombination : public CSpeechPhrase {
public:
    CFDSquareCombination();
};

class CFDLeaveMotorwayCombination : public CSpeechPhrase {
public:
    CFDLeaveMotorwayCombination();
};

class CFDKeepMotorwayCombination : public CSpeechPhrase {
public:
    CFDKeepMotorwayCombination();
};

class CFDDestinationCombination : public CSpeechPhrase {
public:
    CFDDestinationCombination();
};

class CFDRoadfeatureCombination : public CSpeechPhrase {
public:
    CFDRoadfeatureCombination();
    virtual ~CFDRoadfeatureCombination();
    virtual void setRoadFeature(int feature) __asm__("FUN_082fd8e0");
};

class CFDRgRouteIsBeingCalcPlaceStatus : public CSpeechPhrase {
public:
    CFDRgRouteIsBeingCalcPlaceStatus();
    virtual ~CFDRgRouteIsBeingCalcPlaceStatus();
};

class CFDRgRouteIsBeingCalcStatus : public CSpeechPhrase {
public:
    CFDRgRouteIsBeingCalcStatus();
    virtual ~CFDRgRouteIsBeingCalcStatus();
    virtual const char *name() const __asm__("FUN_082fec90");
};

class CFDRgNotActiveStatus : public CSpeechPhrase {
public:
    CFDRgNotActiveStatus();
    virtual ~CFDRgNotActiveStatus();
    virtual const char *name() const __asm__("FUN_082ffac8");
};

class CFDRgNoRouteCalcPossibleStatus : public CSpeechPhrase {
public:
    CFDRgNoRouteCalcPossibleStatus();
    virtual ~CFDRgNoRouteCalcPossibleStatus();
    virtual const char *name() const __asm__("FUN_082fd214");
};

class CFDRgRecordingTraceStatus : public CSpeechPhrase {
public:
    CFDRgRecordingTraceStatus();
    virtual ~CFDRgRecordingTraceStatus();
    virtual const char *name() const __asm__("FUN_082fc074");
};

class CFDRgNoRouteCalcPossibleSettingsStatus : public CSpeechPhrase {
public:
    CFDRgNoRouteCalcPossibleSettingsStatus();
    virtual ~CFDRgNoRouteCalcPossibleSettingsStatus();
    virtual const char *name() const __asm__("FUN_082ffb84");
};

class CFDRgRouteSelectionStatus : public CSpeechPhrase {
public:
    CFDRgRouteSelectionStatus();
    virtual ~CFDRgRouteSelectionStatus();
    virtual const char *name() const __asm__("FUN_082fd2d0");
};

class CFDLocationOnRouteStatus : public CSpeechPhrase {
public:
    CFDLocationOnRouteStatus();
    virtual ~CFDLocationOnRouteStatus();
    virtual const char *name() const __asm__("FUN_082ffc44");
    virtual void setRoadFeature(int feature) __asm__("FUN_082ffc6c");
};

class CFDDestinationNotOnDigitizedRoadStatus : public CSpeechPhrase {
public:
    CFDDestinationNotOnDigitizedRoadStatus();
    virtual ~CFDDestinationNotOnDigitizedRoadStatus();
    virtual const char *name() const __asm__("FUN_082fc134");
    virtual void setDestinationNumber(int number) __asm__("FUN_082fc15c");
};

class CFDDestinationOnRestrictedRoadStatus : public CSpeechPhrase {
public:
    CFDDestinationOnRestrictedRoadStatus();
    virtual ~CFDDestinationOnRestrictedRoadStatus();
    virtual const char *name() const __asm__("FUN_082fe514");
    virtual void setDestinationNumber(int number) __asm__("FUN_082fe53c");
};

class CFDRoadRestrictionStatus : public CSpeechPhrase {
public:
    CFDRoadRestrictionStatus();
    virtual ~CFDRoadRestrictionStatus();
    virtual const char *name() const __asm__("FUN_082fba40");
    virtual void setRoadFeature(int feature) __asm__("FUN_082fba68");
};

class CFDRoadNetworkLeftStatus : public CSpeechPhrase {
public:
    CFDRoadNetworkLeftStatus();
    virtual ~CFDRoadNetworkLeftStatus();
    virtual const char *name() const __asm__("FUN_082fdc58");
};

class CFDRoadNetworkFollowStatus : public CSpeechPhrase {
public:
    CFDRoadNetworkFollowStatus();
    virtual ~CFDRoadNetworkFollowStatus();
    virtual const char *name() const __asm__("FUN_082faae8");
    virtual void setStreetNumber(int number) __asm__("FUN_082fabc0");
    virtual void setCompass(int compass) __asm__("FUN_082fab48");
    virtual void setNumberSuffix(const char *suffix) __asm__("FUN_082fab10");
    virtual void setNumberPrefix(const char *prefix) __asm__("FUN_082fabec");
    virtual void setRoadType(int type) __asm__("FUN_082fab84");
};

class CFDRoadNetworkFollowOnwardStatus : public CSpeechPhrase {
public:
    CFDRoadNetworkFollowOnwardStatus();
    virtual ~CFDRoadNetworkFollowOnwardStatus();
    virtual const char *name() const __asm__("FUN_082fc230");
    virtual void setStreetNumber(int number) __asm__("FUN_082fc308");
    virtual void setCompass(int compass) __asm__("FUN_082fc290");
    virtual void setNumberSuffix(const char *suffix) __asm__("FUN_082fc258");
    virtual void setNumberPrefix(const char *prefix) __asm__("FUN_082fc334");
    virtual void setRoadType(int type) __asm__("FUN_082fc2cc");
};

class CFDRoadNetworkFollowVeryLongStatus : public CSpeechPhrase {
public:
    CFDRoadNetworkFollowVeryLongStatus();
    virtual ~CFDRoadNetworkFollowVeryLongStatus();
    virtual const char *name() const __asm__("FUN_082ff260");
    virtual void setStreetNumber(int number) __asm__("FUN_082ff338");
    virtual void setCompass(int compass) __asm__("FUN_082ff2c0");
    virtual void setNumberSuffix(const char *suffix) __asm__("FUN_082ff288");
    virtual void setNumberPrefix(const char *prefix) __asm__("FUN_082ff364");
    virtual void setRoadType(int type) __asm__("FUN_082ff2fc");
};

class CFDFollowStreetForDistanceStatus : public CSpeechPhrase {
public:
    CFDFollowStreetForDistanceStatus();
    virtual ~CFDFollowStreetForDistanceStatus();
    virtual const char *name() const __asm__("FUN_082fe29c");
    virtual void setStreetNumber(int number) __asm__("FUN_082fe3b0");
    virtual void setCompass(int compass) __asm__("FUN_082fe2fc");
    virtual void setNumberSuffix(const char *suffix) __asm__("FUN_082fe2c4");
    virtual void setNumberPrefix(const char *prefix) __asm__("FUN_082fe444");
    virtual void setRoadType(int type) __asm__("FUN_082fe338");
};

class CFDDestinationDirectionStatus : public CSpeechPhrase {
public:
    CFDDestinationDirectionStatus();
    virtual ~CFDDestinationDirectionStatus();
    virtual const char *name() const __asm__("FUN_082fed54");
    virtual void setDestinationNumber(int number) __asm__("FUN_082fedb8");
    virtual void setExitCount(int count) __asm__("FUN_082fed7c");
    virtual void setDirection(int direction) __asm__("FUN_082fedf4");
};

class CFDDestinationApproach : public CSpeechPhrase {
public:
    CFDDestinationApproach();
    virtual ~CFDDestinationApproach();
    virtual const char *name() const __asm__("FUN_082fcbf8");
    virtual void setDestinationNumber(int number) __asm__("FUN_082fcc5c");
    virtual void setDestinationType(int type) __asm__("FUN_082fcc20");
};

class CFDTimeOfArrivalStatus : public CSpeechPhrase {
public:
    CFDTimeOfArrivalStatus();
    virtual ~CFDTimeOfArrivalStatus();
    virtual const char *name() const __asm__("FUN_082fcfe4");
    virtual void setMinutes(int minutes) __asm__("FUN_082fd074");
    virtual void setHours(int hours) __asm__("FUN_082fd00c");
    virtual void setTimeFormat(int format) __asm__("FUN_082fd144");
};

class CFDInsertNavigationMediaStatus : public CSpeechPhrase {
public:
    CFDInsertNavigationMediaStatus();
    virtual ~CFDInsertNavigationMediaStatus();
    virtual const char *name() const __asm__("FUN_082f9da4");
    virtual void setStreetNumber(int number) __asm__("FUN_082f9dcc");
    virtual void setMediaKind(int kind) __asm__("FUN_082f9df8");
};

class CFDRouteWithCongestionStatus : public CSpeechPhrase {
public:
    CFDRouteWithCongestionStatus();
    virtual ~CFDRouteWithCongestionStatus();
    virtual const char *name() const __asm__("FUN_082fe60c");
};

class CFDAlternateRouteNotRecommendedStatus : public CSpeechPhrase {
public:
    CFDAlternateRouteNotRecommendedStatus();
    virtual ~CFDAlternateRouteNotRecommendedStatus();
    virtual const char *name() const __asm__("FUN_082facb8");
};

class CFDRgRouteIsBeingCalcTrafficStatus : public CSpeechPhrase {
public:
    CFDRgRouteIsBeingCalcTrafficStatus();
    virtual ~CFDRgRouteIsBeingCalcTrafficStatus();
    virtual const char *name() const __asm__("FUN_082f9ec8");
};

class CFDNonDigitalizedAreaStatus : public CSpeechPhrase {
public:
    CFDNonDigitalizedAreaStatus();
    virtual ~CFDNonDigitalizedAreaStatus();
    virtual const char *name() const __asm__("FUN_082fbd68");
};

class CFDTurnOffNow : public CSpeechPhrase {
public:
    CFDTurnOffNow();
    virtual ~CFDTurnOffNow();
    virtual void setTurnCount(int count) __asm__("FUN_082ff840");
    virtual void setExitNumber(int number) __asm__("FUN_082ff87c");
    virtual void setDirection(int direction) __asm__("FUN_082ff8a8");
};

class CFDTurnOffByLeavingApproach : public CSpeechPhrase {
public:
    CFDTurnOffByLeavingApproach();
    virtual ~CFDTurnOffByLeavingApproach();
    virtual void setTurnCount(int count) __asm__("FUN_082fa9d8");
    virtual void setDirection(int direction) __asm__("FUN_082faa14");
};

class CFDFollowStreetPreparation : public CSpeechPhrase {
public:
    CFDFollowStreetPreparation();
    virtual ~CFDFollowStreetPreparation();
    virtual void setDirection(int direction) __asm__("FUN_082fc588");
    virtual void setRoadType(int type) __asm__("FUN_082fc54c");
};

class CFDFollowStreetApproach : public CSpeechPhrase {
public:
    CFDFollowStreetApproach();
    virtual ~CFDFollowStreetApproach();
    virtual void setDirection(int direction) __asm__("FUN_082fc6ac");
    virtual void setRoadType(int type) __asm__("FUN_082fc634");
};

class CFDFollowStreetNow : public CSpeechPhrase {
public:
    CFDFollowStreetNow();
    virtual ~CFDFollowStreetNow();
    virtual void setDirection(int direction) __asm__("FUN_082fc7fc");
    virtual void setRoadType(int type) __asm__("FUN_082fc7c0");
};

class CFDCurvePreparation : public CSpeechPhrase {
public:
    CFDCurvePreparation();
    virtual ~CFDCurvePreparation();
    virtual void setDirection(int direction) __asm__("FUN_082fa0c4");
};

class CFDCurveApproach : public CSpeechPhrase {
public:
    CFDCurveApproach();
    virtual ~CFDCurveApproach();
    virtual void setDirection(int direction) __asm__("FUN_082fa1ac");
};

class CFDCurveNow : public CSpeechPhrase {
public:
    CFDCurveNow();
    virtual ~CFDCurveNow();
    virtual void setDirection(int direction) __asm__("FUN_082fa2c0");
};

class CFDFurcationPreparation : public CSpeechPhrase {
public:
    CFDFurcationPreparation();
    virtual ~CFDFurcationPreparation();
    virtual void setDirection(int direction) __asm__("FUN_082fef90");
};

class CFDFurcationApproach : public CSpeechPhrase {
public:
    CFDFurcationApproach();
    virtual ~CFDFurcationApproach();
    virtual void setDirection(int direction) __asm__("FUN_082ff078");
};

class CFDFurcationNow : public CSpeechPhrase {
public:
    CFDFurcationNow();
    virtual ~CFDFurcationNow();
    virtual void setDirection(int direction) __asm__("FUN_082ff18c");
};

class CFDDrivePreparation : public CSpeechPhrase {
public:
    CFDDrivePreparation();
    virtual ~CFDDrivePreparation();
    virtual void setDirection(int direction) __asm__("FUN_082fb56c");
};

class CFDDriveApproach : public CSpeechPhrase {
public:
    CFDDriveApproach();
    virtual ~CFDDriveApproach();
    virtual void setDirection(int direction) __asm__("FUN_082fb654");
};

class CFDDriveNow : public CSpeechPhrase {
public:
    CFDDriveNow();
    virtual ~CFDDriveNow();
    virtual void setDirection(int direction) __asm__("FUN_082fb768");
};

class CFDUnspecUturnPreparation : public CSpeechPhrase {
public:
    CFDUnspecUturnPreparation();
    virtual ~CFDUnspecUturnPreparation();
};

class CFDUnspecUturnApproach : public CSpeechPhrase {
public:
    CFDUnspecUturnApproach();
    virtual ~CFDUnspecUturnApproach();
};

class CFDUnspecUturnNow : public CSpeechPhrase {
public:
    CFDUnspecUturnNow();
    virtual ~CFDUnspecUturnNow();
};

class CFDUturnPreparation : public CSpeechPhrase {
public:
    CFDUturnPreparation();
    virtual ~CFDUturnPreparation();
};

class CFDUturnApproach : public CSpeechPhrase {
public:
    CFDUturnApproach();
    virtual ~CFDUturnApproach();
};

class CFDUturnNow : public CSpeechPhrase {
public:
    CFDUturnNow();
    virtual ~CFDUturnNow();
};

class CFDRoundaboutNow : public CSpeechPhrase {
public:
    CFDRoundaboutNow();
    virtual ~CFDRoundaboutNow();
    virtual void setExitNumber(int number) __asm__("FUN_082fe924");
    virtual void setExitDirection(int direction) __asm__("FUN_082fe950");
    virtual void setDirection(int direction) __asm__("FUN_082fe98c");
};

class CFDSquarePreparation : public CSpeechPhrase {
public:
    CFDSquarePreparation();
    virtual ~CFDSquarePreparation();
};

class CFDSquareApproach : public CSpeechPhrase {
public:
    CFDSquareApproach();
    virtual ~CFDSquareApproach();
    virtual void setTurnCount(int count) __asm__("FUN_08300230");
    virtual void setDirection(int direction) __asm__("FUN_0830026c");
};

class CFDSquareNow : public CSpeechPhrase {
public:
    CFDSquareNow();
    virtual ~CFDSquareNow();
    virtual void setTurnCount(int count) __asm__("FUN_08300344");
    virtual void setDirection(int direction) __asm__("FUN_08300380");
};

class CFDLeaveMotorwayPreparation : public CSpeechPhrase {
public:
    CFDLeaveMotorwayPreparation();
    virtual ~CFDLeaveMotorwayPreparation();
    virtual void setDirection(int direction) __asm__("FUN_082faef0");
};

class CFDLeaveMotorwayApproach : public CSpeechPhrase {
public:
    CFDLeaveMotorwayApproach();
    virtual ~CFDLeaveMotorwayApproach();
    virtual void setStreetNumber(int number) __asm__("FUN_082fb06c");
    virtual void setExitSuffix(const char *suffix) __asm__("FUN_082fb098");
    virtual void setExit(int exit) __asm__("FUN_082fafc8");
    virtual void setExitDirection(int direction) __asm__("FUN_082faff4");
    virtual void setDirection(int direction) __asm__("FUN_082fb0d0");
};

class CFDLeaveMotorwayNow : public CSpeechPhrase {
public:
    CFDLeaveMotorwayNow();
    virtual ~CFDLeaveMotorwayNow();
    virtual void setDirection(int direction) __asm__("FUN_082fb1e4");
};

class CFDKeepMotorwayPreparation : public CSpeechPhrase {
public:
    CFDKeepMotorwayPreparation();
    virtual ~CFDKeepMotorwayPreparation();
    virtual void setDirection(int direction) __asm__("FUN_082f99ec");
};

class CFDKeepMotorwayApproach : public CSpeechPhrase {
public:
    CFDKeepMotorwayApproach();
    virtual ~CFDKeepMotorwayApproach();
    virtual void setDirection(int direction) __asm__("FUN_082f9ad4");
};

class CFDKeepMotorwayNow : public CSpeechPhrase {
public:
    CFDKeepMotorwayNow();
    virtual ~CFDKeepMotorwayNow();
    virtual void setDirection(int direction) __asm__("FUN_082f9be8");
};

class CFDDestinationPreparation : public CSpeechPhrase {
public:
    CFDDestinationPreparation();
    virtual ~CFDDestinationPreparation();
    virtual const char *name() const __asm__("FUN_082fcb10");
    virtual void setDestinationNumber(int number) __asm__("FUN_082fcb74");
    virtual void setDestinationType(int type) __asm__("FUN_082fcb38");
};

class CFDRoadfeaturePreparation : public CSpeechPhrase {
public:
    CFDRoadfeaturePreparation();
    virtual ~CFDRoadfeaturePreparation();
    virtual void setRoadFeature(int feature) __asm__("FUN_082fd638");
};

class CFDRoadfeatureApproach : public CSpeechPhrase {
public:
    CFDRoadfeatureApproach();
    virtual ~CFDRoadfeatureApproach();
    virtual void setRoadFeature(int feature) __asm__("FUN_082fd720");
};

class CFDRoadfeatureNow : public CSpeechPhrase {
public:
    CFDRoadfeatureNow();
    virtual ~CFDRoadfeatureNow();
    virtual void setRoadFeature(int feature) __asm__("FUN_082fd834");
};

class CFDIpdGuidancePreparation : public CSpeechPhrase {
public:
    CFDIpdGuidancePreparation();
    virtual ~CFDIpdGuidancePreparation();
    virtual const char *name() const __asm__("FUN_082ffe18");
};

class CFDIpdGuidanceApproach : public CSpeechPhrase {
public:
    CFDIpdGuidanceApproach();
    virtual ~CFDIpdGuidanceApproach();
    virtual const char *name() const __asm__("FUN_082ffe88");
};

class CFDIpdGuidanceNow : public CSpeechPhrase {
public:
    CFDIpdGuidanceNow();
    virtual ~CFDIpdGuidanceNow();
    virtual const char *name() const __asm__("FUN_082fff9c");
};

class CSpeechOutput {
public:
    void speak(CSpeechPhrase *phrase) __asm__("FUN_08e5af5c");
};

extern CSpeechOutput *speechOutput __asm__("d_09a334c8");
extern char phraseMemory[] __asm__("d_09cd8574");
extern char additionMemory[] __asm__("d_09cd855c");
extern const char noText[] __asm__("s_0947f534");

int laneFromSide(int side) __asm__("FUN_082f7f90");
int phraseFromRoad(int road) __asm__("FUN_082f7fc0");
int gongFromDistance(unsigned distance) __asm__("FUN_082f8080");
int destinationFromAnnouncement(unsigned destination) __asm__("FUN_082f80c4");
int phraseFromManeuver(int maneuver) __asm__("FUN_082f80fc");
int genderCode(int gender) __asm__("FUN_082f8154");
int compassCode(int compass) __asm__("FUN_082f8174");
int sideFromTurn(unsigned turn) __asm__("FUN_082f81a8");
int turnFromManeuver(int maneuver) __asm__("FUN_082f81d4");
void applyDistance(CSpeechPhrase *phrase, const CSpeechAnnouncement *announcement) __asm__("FUN_082f820c");
const char *spelled(const char *text) __asm__("FUN_082f82dc");

#endif
