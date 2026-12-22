/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN18CFDTurnOffApproachC1Ev=0x082ff5ec _ZN21CFDRoundaboutApproachC1Ev=0x082fe7a0 _ZN21CFDTurnOffPreparationC1Ev=0x082ff540 _ZN22CFDWaypointGuidanceNowC1Ev=0x082fbf18 _ZN25CFDWaypointGuidanceMvrNowC1Ev=0x082fd990 _ZN27CFDIntoStreetnameAdditionalC1Ev=0x082fd368 _ZN8CSecTextC1Ev=0x08e7cad4 */
#include "CSecDriver.h"
#include "CSpeechPhrase.h"

extern const char noWaypoint[] __asm__("s_0947f538");
extern const char waypointNow[] __asm__("s_0947f560");
extern const char waypointManeuver[] __asm__("s_0947f58c");
extern const char unknownAction[] __asm__("s_0947f5b8");
extern const char noPreparation[] __asm__("s_0947f5f4");
extern const char noPreparationAddition[] __asm__("s_0947f61c");
extern const char noApproach[] __asm__("s_0947f620");
extern const char approachBlocked[] __asm__("s_0947f644");
extern const char noApproachAddition[] __asm__("s_0947f688");
extern const char noRoundabout[] __asm__("s_0947f68c");
extern const char noRoundaboutAddition[] __asm__("s_0947f6b4");
extern const char noCombination[] __asm__("s_0947f944");
extern const char noCombinationAddition[] __asm__("s_0947f970");

void CSecDriver::buildWaypointGuidance(const CSpeechAnnouncement *announcement)
{
    CSpeechPhrase *phrase;
    if (!announcement) {
        secWarning.print(noWaypoint);
        return;
    }
    switch (announcement->maneuver(0)) {
    case SACT_WAYPOINT_WP_ERREICHT_JETZT:
        phrase = new (phraseMemory) CFDWaypointGuidanceNow;
        phrase->setWaypoint(announcement->exit(0));
        secInfo.print(waypointNow, announcement->exit(0));
        break;
    case SACT_WAYPOINT_AKTION_JETZT:
    case SACT_WAYPOINT_AKTION_JETZT_GERADEAUS:
        phrase = new (phraseMemory) CFDWaypointGuidanceNow;
        phrase->setHour(announcement->hour());
        secInfo.print(waypointNow, announcement->hour());
        break;
    case SACT_WAYPOINT_RICHTUNG_FAHREN:
        phrase = new (phraseMemory) CFDWaypointGuidanceMvrNow;
        phrase->setHour(announcement->hour());
        phrase->setUnit(gongFromDistance(announcement->distanceUnit()));
        phrase->setValue(announcement->distance());
        secInfo.print(waypointManeuver, announcement->hour());
        break;
    case SACT_WAYPOINT_GERADEAUS_FAHREN:
        phrase = new (phraseMemory) CFDWaypointGuidanceMvrNow;
        phrase->setHour(announcement->hour());
        phrase->setUnit(gongFromDistance(announcement->distanceUnit()));
        phrase->setValue(announcement->distance());
        secInfo.print(waypointManeuver, announcement->hour());
        break;
    default:
        phrase = new (phraseMemory) CFDWaypointGuidanceNow;
        secInfo.print(unknownAction);
        break;
    }
    speechOutput->speak(phrase);
    delete phrase;
}

void CSecDriver::buildTurnOffPreparation(const CSpeechAnnouncement *announcement)
{
    CSpeechPhrase *addition = 0;
    if (!announcement) {
        secWarning.print(noPreparation);
        return;
    }
    CSpeechPhrase *phrase = new (phraseMemory) CFDTurnOffPreparation;
    phrase->setPriority(announcement->priority());
    phrase->setDirection(laneFromSide(announcement->direction(0)));
    if (announcement->status(0)) {
        addition = followingAddition(announcement);
        if (addition)
            phrase->attach(addition);
    }
    speechOutput->speak(phrase);
    secInfo.print(m_settings.m_classTextFormat, phrase->name(), addition ? addition->name() : noPreparationAddition);
    delete phrase;
    delete addition;
}

void CSecDriver::buildTurnOffApproach(const CSpeechAnnouncement *announcement)
{
    CSpeechPhrase *addition = 0;
    CSecText name;
    char kind = 0;
    if (!announcement) {
        secWarning.print(noApproach);
        return;
    }
    if (!announcement->direction(0)) {
        secWarning.print(approachBlocked);
        return;
    }
    int isNamed = 0;
    if (m_settings.m_option336 && !m_settings.m_option352 && announcement->street())
        isNamed = 1;
    CSpeechPhrase *phrase = new (phraseMemory) CFDTurnOffApproach;
    phrase->setPriority(announcement->priority());
    phrase->setDirection(laneFromSide(announcement->direction(0)));
    applyDistance(phrase, announcement);
    if (announcement->turnCount(0))
        phrase->setTurnCount(genderCode(announcement->turnCount(0)));
    if (announcement->isConjunction()) {
        addition = followingCombination(announcement);
    } else if (announcement->status(0)) {
        addition = followingAddition(announcement);
    } else if (isNamed && streetName(announcement->street(), name, &kind)) {
        addition = new (additionMemory) CFDIntoStreetnameAdditional;
        addition->setTargetName(secTextContent(&name));
        if (m_settings.m_328) {
            addition->setSide(sideFromTurn(kind));
            addition->setGender(turnFromManeuver(kind));
        } else {
            addition->setSide(-1);
            addition->setGender(-1);
        }
    }
    if (addition)
        phrase->attach(addition);
    speechOutput->speak(phrase);
    secInfo.print(m_settings.m_classTextFormat, phrase->name(), addition ? addition->name() : noApproachAddition);
    delete phrase;
    delete addition;
}

void CSecDriver::buildRoundaboutApproach(const CSpeechAnnouncement *announcement)
{
    CSpeechPhrase *addition = 0;
    if (!announcement) {
        secWarning.print(noRoundabout);
        return;
    }
    CSpeechPhrase *phrase = new (phraseMemory) CFDRoundaboutApproach;
    phrase->setPriority(announcement->priority());
    switch (announcement->maneuver(0)) {
    case SACT_VIAKREISEL_HAUPT:
        if (announcement->direction(0) == DIR_RECHTS)
            phrase->setExitDirection(-2);
        else if (announcement->direction(0) == DIR_LINKS)
            phrase->setExitDirection(-4);
        else
            phrase->setExitDirection(-3);
        break;
    case SACT_VIAKREISEL_HAUPT_GERADEAUS:
        phrase->setExitDirection(-3);
        break;
    case 57:
        phrase->setExitCount(1);
        phrase->setExit(announcement->exit(0));
        break;
    default:
        phrase->setExit(announcement->exit(0));
        break;
    }
    if (announcement->isConjunction())
        addition = followingCombination(announcement);
    else if (announcement->status(0))
        addition = followingAddition(announcement);
    if (addition)
        phrase->attach(addition);
    speechOutput->speak(phrase);
    secInfo.print(m_settings.m_classTextFormat, phrase->name(), noRoundaboutAddition);
    delete phrase;
    delete addition;
}

void CSecDriver::buildCombination(CSpeechPhrase *phrase, const CSpeechAnnouncement *announcement)
{
    CSpeechPhrase *addition = 0;
    int isInvalid = !announcement | !phrase;
    if (isInvalid) {
        secWarning.print(noCombination);
        return;
    }
    if (announcement->isConjunction())
        addition = followingCombination(announcement);
    else if (announcement->status(0))
        addition = followingAddition(announcement);
    if (addition)
        phrase->attach(addition);
    speechOutput->speak(phrase);
    secInfo.print(m_settings.m_classTextFormat, phrase->name(), addition ? addition->name() : noCombinationAddition);
    delete addition;
}
