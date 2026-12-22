/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CFDCurveCombinationC1Ev=0x082fa2fc _ZN19CFDDriveCombinationC1Ev=0x082fb7a4 _ZN19CFDUturnCombinationC1Ev=0x082fa840 _ZN20CFDSquareCombinationC1Ev=0x083003bc _ZN21CFDTurnOffCombinationC1Ev=0x082ff8e4 _ZN24CFDRoundaboutCombinationC1Ev=0x082fe9c8 _ZN25CFDDestinationCombinationC1Ev=0x082fce24 _ZN25CFDRoadfeatureCombinationC1Ev=0x082fd870 _ZN26CFDFollowStreetCombinationC1Ev=0x082fc838 _ZN26CFDKeepMotorwayCombinationC1Ev=0x082f9c24 _ZN27CFDLeaveMotorwayCombinationC1Ev=0x082fb220 */
#include "CSecDriver.h"
#include "CSpeechPhrase.h"

CSpeechPhrase *CSecDriver::followingCombination(const CSpeechAnnouncement *announcement)
{
    CSpeechPhrase *phrase;
    if (!announcement)
        return new (additionMemory) CFDTurnOffCombination;
    switch (announcement->maneuver(1)) {
    case SACT_ABBIEGEN_KOMBI:
        phrase = new (additionMemory) CFDTurnOffCombination;
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        phrase->setTurnCount(genderCode(announcement->turnCount(1)));
        break;
    case SACT_DERSTRASSEFOLGEN_KOMBI:
    case SACT_DERSTRASSEFOLGEN_KOMBI_GERADEAUS:
        phrase = new (additionMemory) CFDFollowStreetCombination;
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        phrase->setRoadType(phraseFromRoad(announcement->road(1)));
        break;
    case SACT_NURKURVE_KOMBI:
        phrase = new (additionMemory) CFDCurveCombination;
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        break;
    case SACT_FAHREN_KOMBI:
    case SACT_FAHREN_KOMBI_GERADEAUS:
    case SACT_GABELUNG_KOMBI:
    case SACT_3GABELUNG_KOMBI:
    case SACT_3GABELUNG_KOMBI_GERADEAUS:
        phrase = new (additionMemory) CFDDriveCombination;
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        break;
    case SACT_WENDENWENNMOEGLICH_KOMBI:
    case SACT_WENDENANKREUZUNG_KOMBI:
        phrase = new (additionMemory) CFDUturnCombination;
        break;
    case SACT_KREISELNORMAL_KOMBI:
    case SACT_AUSKREISEL_KOMBI:
    case SACT_VIAKREISEL_KOMBI:
        phrase = new (additionMemory) CFDRoundaboutCombination;
        if (announcement->exit(1) > 0)
            phrase->setExit(announcement->exit(1));
        break;
    case SACT_VIAPLATZ_KOMBI:
        phrase = new (additionMemory) CFDSquareCombination;
        phrase->setTurnCount(genderCode(announcement->turnCount(1)));
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        break;
    case SACT_BABABFAHREN_KOMBI:
    case SACT_BABABFAHREN_KOMBI_1:
        phrase = new (additionMemory) CFDLeaveMotorwayCombination;
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        if (announcement->exit(1) > 1)
            phrase->setExit(announcement->exit(1));
        break;
    case SACT_BABABFAHREN_KOMBI_PFB:
        phrase = new (additionMemory) CFDLeaveMotorwayCombination;
        break;
    case SACT_BABABFAHREN_EXITNO_KOMBI:
        phrase = new (additionMemory) CFDLeaveMotorwayCombination;
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        if (announcement->exit(1) > 0)
            phrase->setStreetNumber(announcement->exit(1));
        break;
    case SACT_BABHALTEN_KOMBI:
        phrase = new (additionMemory) CFDKeepMotorwayCombination;
        phrase->setDirection(laneFromSide(announcement->direction(1)));
        break;
    case SACT_ZIELERREICHT_KOMBI_QUERSTR:
    case SACT_ZIELERREICHT_KOMBI_KREISEL:
    case SACT_ZIELERREICHT_KOMBI_PLATZ:
    case SACT_ZIELERREICHT_KOMBI_KREUZUNG:
        phrase = new (additionMemory) CFDDestinationCombination;
        switch (announcement->maneuver(1)) {
        case SACT_ZIELERREICHT_KOMBI_KREISEL:
            phrase->setDestinationType(5);
            break;
        case SACT_ZIELERREICHT_KOMBI_PLATZ:
            phrase->setDestinationType(6);
            break;
        case SACT_ZIELERREICHT_KOMBI_KREUZUNG:
            phrase->setDestinationType(4);
            break;
        case SACT_ZIELERREICHT_VORHER_QUERSTR:
            phrase->setDestinationType(3);
            break;
        }
        phrase->setDestinationNumber(destinationFromAnnouncement(announcement->destination()));
        break;
    case SACT_FAEHRE_KOMBI:
    case SACT_MAUT_KOMBI:
    case SACT_AUTOZUG_KOMBI:
    case SACT_TIMEDOMAIN_KOMBI:
        phrase = new (additionMemory) CFDRoadfeatureCombination;
        switch (announcement->maneuver(1)) {
        case SACT_FAEHRE_KOMBI:
            phrase->setRoadFeature(13);
            break;
        case SACT_MAUT_KOMBI:
            phrase->setRoadFeature(11);
            break;
        case SACT_AUTOZUG_KOMBI:
            phrase->setRoadFeature(14);
            break;
        case SACT_TIMEDOMAIN_KOMBI:
            phrase->setRoadFeature(5);
            break;
        }
        break;
    default:
        return 0;
    }
    switch (announcement->status(0)) {
    case SSYS_VERB_DANACH_WIEDER:
    case SSYS_VERB_DANACH:
    case SSYS_VERB_DEMNAECHST_WIEDER:
    case SSYS_VERB_DEMNAECHST:
        phrase->setConnection(1);
        return phrase;
    case SSYS_VERB_SOFORT_WIEDER:
    case SSYS_VERB_SOFORT:
        phrase->setConnection(0);
        return phrase;
    default:
        phrase->setConnection(-1);
        return phrase;
    }
}
