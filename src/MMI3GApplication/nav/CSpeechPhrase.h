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
    virtual void vf5();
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
    virtual void vf20();
    virtual void setDestinationNumber(int number);
    virtual void setRoadFeature(int feature);
    virtual void vf23();
    virtual void setSide(int side);
    virtual void setDestinationType(int type);
    virtual void setExit(int exit);
    virtual void setExitDirection(int direction);
    virtual void vf28();
    virtual void vf29();
    virtual void setExitCount(int count);
    virtual void vf31();
    virtual void vf32();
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
};

class CFDRgRouteIsBeingCalcPlaceStatus : public CSpeechPhrase {
public:
    CFDRgRouteIsBeingCalcPlaceStatus();
    virtual ~CFDRgRouteIsBeingCalcPlaceStatus();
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
