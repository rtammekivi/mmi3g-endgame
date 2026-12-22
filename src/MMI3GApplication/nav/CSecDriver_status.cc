/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN17CFDDestinationNowC1Ev=0x082fcd3c _ZN17CFDDestinationNowD1Ev=0x082f3d6c _ZN20CFDRgNotActiveStatusC1Ev=0x082ffa80 _ZN20CFDRgNotActiveStatusD1Ev=0x082f39ec _ZN22CFDDestinationApproachC1Ev=0x082fcbb0 _ZN22CFDDestinationApproachD1Ev=0x082f3d4c _ZN22CFDTimeOfArrivalStatusC1Ev=0x082fcf9c _ZN22CFDTimeOfArrivalStatusD1Ev=0x082f3f4c _ZN24CFDLocationOnRouteStatusC1Ev=0x082ffbfc _ZN24CFDLocationOnRouteStatusD1Ev=0x082f3cac _ZN24CFDRoadNetworkLeftStatusC1Ev=0x082fdc10 _ZN24CFDRoadNetworkLeftStatusD1Ev=0x082f3f0c _ZN24CFDRoadRestrictionStatusC1Ev=0x082fb9f8 _ZN24CFDRoadRestrictionStatusD1Ev=0x082f3bcc _ZN25CFDRgRecordingTraceStatusC1Ev=0x082fc02c _ZN25CFDRgRecordingTraceStatusD1Ev=0x082f3c4c _ZN25CFDRgRouteSelectionStatusC1Ev=0x082fd288 _ZN25CFDRgRouteSelectionStatusD1Ev=0x082f3eac _ZN26CFDRoadNetworkFollowStatusC1Ev=0x082faaa0 _ZN26CFDRoadNetworkFollowStatusD1Ev=0x082f3c8c _ZN27CFDNonDigitalizedAreaStatusC1Ev=0x082fbd20 _ZN27CFDNonDigitalizedAreaStatusD1Ev=0x082f37cc _ZN27CFDRgRouteIsBeingCalcStatusC1Ev=0x082fec48 _ZN27CFDRgRouteIsBeingCalcStatusD1Ev=0x082f3ecc _ZN28CFDRouteWithCongestionStatusC1Ev=0x082fe5c4 _ZN28CFDRouteWithCongestionStatusD1Ev=0x082f3c6c _ZN29CFDDestinationDirectionStatusC1Ev=0x082fed0c _ZN29CFDDestinationDirectionStatusD1Ev=0x082f39cc _ZN30CFDInsertNavigationMediaStatusC1Ev=0x082f9d5c _ZN30CFDInsertNavigationMediaStatusD1Ev=0x082f3f6c _ZN30CFDRgNoRouteCalcPossibleStatusC1Ev=0x082fd1cc _ZN30CFDRgNoRouteCalcPossibleStatusD1Ev=0x082f392c _ZN32CFDFollowStreetForDistanceStatusC1Ev=0x082fe254 _ZN32CFDFollowStreetForDistanceStatusD1Ev=0x082f3f2c _ZN32CFDRoadNetworkFollowOnwardStatusC1Ev=0x082fc1e8 _ZN32CFDRoadNetworkFollowOnwardStatusD1Ev=0x082f3b2c _ZN34CFDRgRouteIsBeingCalcTrafficStatusC1Ev=0x082f9e80 _ZN34CFDRgRouteIsBeingCalcTrafficStatusD1Ev=0x082f388c _ZN34CFDRoadNetworkFollowVeryLongStatusC1Ev=0x082ff218 _ZN34CFDRoadNetworkFollowVeryLongStatusD1Ev=0x082f3dac _ZN36CFDDestinationOnRestrictedRoadStatusC1Ev=0x082fe4cc _ZN36CFDDestinationOnRestrictedRoadStatusD1Ev=0x082f3eec _ZN37CFDAlternateRouteNotRecommendedStatusC1Ev=0x082fac70 _ZN37CFDAlternateRouteNotRecommendedStatusD1Ev=0x082f394c _ZN38CFDDestinationNotOnDigitizedRoadStatusC1Ev=0x082fc0ec _ZN38CFDDestinationNotOnDigitizedRoadStatusD1Ev=0x082f3bac _ZN38CFDRgNoRouteCalcPossibleSettingsStatusC1Ev=0x082ffb3c _ZN38CFDRgNoRouteCalcPossibleSettingsStatusD1Ev=0x082f3d8c */
#include "CSecDriver.h"
#include "CSpeechPhrase.h"

extern char isMediaAnnounced __asm__("d_0987497e");
extern const char nullAnnouncement[] __asm__("s_0947d178");
extern const char placeSuppressed[] __asm__("s_0947d1a8");
extern const char mediaSuppressed[] __asm__("s_0947d1e4");
extern const char systemUnhandled[] __asm__("s_0947d21c");

void CSecDriver::announceStatus(const CSpeechAnnouncement *announcement)
{
    int isPreferred = 0;
    if (!announcement) {
        secError.print(nullAnnouncement);
        return;
    }
    switch (announcement->status(0)) {
    case SSYS_ESGEHTLOS:
        if (m_settings.m_option356)
            buildRouteCalculation(announcement);
        else
            secInfo.print(placeSuppressed);
        break;
    case SSYS_ROUTEWIRDBERECHNET:
    {
        CFDRgRouteIsBeingCalcStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_KEINE_ZIELFUEHRUNG:
    {
        CFDRgNotActiveStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ERROR_NO_ROUTE_CALC_ERR:
    {
        CFDRgNoRouteCalcPossibleStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_SPURAUFZEICHNUNG:
    {
        CFDRgRecordingTraceStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ERRRO_NOT_ALL_ROUTEOPTIONS_FULFILLED:
    {
        CFDRgNoRouteCalcPossibleSettingsStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ROUTENAUSWAHL:
    {
        CFDRgRouteSelectionStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ROUTE_MIT_FAEHRE:
    case SSYS_ROUTE_MIT_AUTOZUG:
    case SSYS_ROUTE_MIT_MAUT:
    case SSYS_ROUTE_MIT_MOTORWAY:
    case SSYS_ROUTE_MIT_LIMITED_ACCESS:
    case SSYS_ROUTE_MIT_TUNNEL:
    case SSYS_ROUTE_MIT_VIGNETTE:
    case SSYS_ROUTE_MIT_SEASONALCLOSURE:
    {
        CFDLocationOnRouteStatus phrase;
        phrase.setPriority(announcement->priority());
        phrase.setRoadFeature(phraseFromManeuver(announcement->status(0)));
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_DESTINATION_NOT_ON_DIGITIZED_ROAD:
    {
        CFDDestinationNotOnDigitizedRoadStatus phrase;
        phrase.setPriority(announcement->priority());
        switch (announcement->destination()) {
        case ZFS_P_ZIEL:
        case ZFS_P_ZIELGEB:
            phrase.setDestinationNumber(0);
            break;
        case ZFS_P_ZWZIEL:
        case ZFS_P_ZWZIELGEB:
            phrase.setDestinationNumber(1);
            break;
        default:
            phrase.setDestinationNumber(-1);
            break;
        }
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_DESTINATION_ON_RESTRICTED_ROAD:
    {
        CFDDestinationOnRestrictedRoadStatus phrase;
        phrase.setPriority(announcement->priority());
        switch (announcement->destination()) {
        case ZFS_P_ZIEL:
        case ZFS_P_ZIELGEB:
            phrase.setDestinationNumber(0);
            break;
        case ZFS_P_ZWZIEL:
        case ZFS_P_ZWZIELGEB:
            phrase.setDestinationNumber(1);
            break;
        default:
            phrase.setDestinationNumber(-1);
            break;
        }
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_RESTRICTION_ZEIT:
    case SSYS_RESTRICTION_FUSSGAENGERZONE:
    case SSYS_RESTRICTION_DURCHFAHRTBESCHRAENKT:
    {
        CFDRoadRestrictionStatus phrase;
        phrase.setPriority(announcement->priority());
        switch (announcement->status(0)) {
        case SSYS_RESTRICTION_ZEIT:
            phrase.setRoadFeature(5);
            break;
        case SSYS_RESTRICTION_FUSSGAENGERZONE:
            phrase.setRoadFeature(6);
            break;
        case SSYS_RESTRICTION_DURCHFAHRTBESCHRAENKT:
            phrase.setRoadFeature(9);
            break;
        default:
            phrase.setRoadFeature(-1);
            break;
        }
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_STRASSENNETZVERLASSEN:
    {
        CFDRoadNetworkLeftStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_STRASSEFOLGEN:
    {
        CFDRoadNetworkFollowStatus phrase;
        phrase.setPriority(announcement->priority());
        phrase.setRoadType(phraseFromRoad(announcement->road(0)));
        if (announcement->streetNumber() > 0) {
            phrase.setStreetNumber(announcement->streetNumber());
            phrase.setNumberPrefix(spelled(announcement->numberPrefix()));
            phrase.setNumberSuffix(spelled(announcement->numberSuffix()));
        }
        phrase.setCompass(compassCode(announcement->compass()));
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_STRASSEWEITERFOLGEN:
    {
        CFDRoadNetworkFollowOnwardStatus phrase;
        phrase.setPriority(announcement->priority());
        phrase.setRoadType(phraseFromRoad(announcement->road(0)));
        if (announcement->streetNumber() > 0) {
            phrase.setStreetNumber(announcement->streetNumber());
            phrase.setNumberPrefix(spelled(announcement->numberPrefix()));
            phrase.setNumberSuffix(spelled(announcement->numberSuffix()));
        }
        phrase.setCompass(compassCode(announcement->compass()));
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_SEHR_LANGE_FOLGEN:
    {
        CFDRoadNetworkFollowVeryLongStatus phrase;
        phrase.setPriority(announcement->priority());
        phrase.setRoadType(phraseFromRoad(announcement->road(0)));
        if (announcement->streetNumber() > 0) {
            phrase.setStreetNumber(announcement->streetNumber());
            phrase.setNumberPrefix(spelled(announcement->numberPrefix()));
            phrase.setNumberSuffix(spelled(announcement->numberSuffix()));
        }
        phrase.setCompass(compassCode(announcement->compass()));
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ENTF_PFB_FOLGEN:
        isPreferred = 1;
    case SSYS_ENTF_STRASSE_FOLGEN:
    {
        CFDFollowStreetForDistanceStatus phrase;
        phrase.setPriority(announcement->priority());
        if (announcement->streetNumber() > 0) {
            phrase.setStreetNumber(announcement->streetNumber());
            phrase.setNumberPrefix(spelled(announcement->numberPrefix()));
            phrase.setNumberSuffix(spelled(announcement->numberSuffix()));
        }
        phrase.setCompass(compassCode(announcement->compass()));
        if (isPreferred)
            phrase.setRoadType(11);
        else
            phrase.setRoadType(phraseFromRoad(announcement->road(0)));
        applyDistance(&phrase, announcement);
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ZIELERREICHT:
    {
        CFDDestinationNow phrase;
        phrase.setPriority(announcement->priority());
        phrase.setDestinationNumber(destinationFromAnnouncement(announcement->destination()));
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ZIELINNAEHE:
    case SSYS_DESTINATION_IN_SHOWN_DIRECTION:
    case SSYS_DESTINATION_ON_SIDE:
    {
        CFDDestinationDirectionStatus phrase;
        phrase.setDestinationNumber(destinationFromAnnouncement(announcement->destination()));
        if (announcement->status(0) == SSYS_ZIELINNAEHE) {
            phrase.setDirection(4);
        } else if (announcement->status(0) == SSYS_DESTINATION_IN_SHOWN_DIRECTION) {
            phrase.setExitCount(1);
            phrase.setDirection(0);
        } else {
            phrase.setDirection(laneFromSide(announcement->direction(0)));
        }
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_NACH_ENTF_ZIEL_ERREICHT:
    {
        CFDDestinationApproach phrase;
        phrase.setPriority(announcement->priority());
        phrase.setDestinationNumber(destinationFromAnnouncement(announcement->destination()));
        applyDistance(&phrase, announcement);
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ANKUNFTSZEIT:
    {
        CFDTimeOfArrivalStatus phrase;
        phrase.setPriority(announcement->priority());
        phrase.setTimeFormat(0);
        phrase.setHours(announcement->hours());
        phrase.setMinutes(announcement->minutes());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_NAVIGATIONSMEDIUM_EINLEGEN:
        if (isMediaAnnounced) {
            CFDInsertNavigationMediaStatus phrase;
            phrase.setPriority(announcement->priority());
            if (announcement->exit(0) > 0)
                phrase.setStreetNumber(announcement->exit(0));
            phrase.setMediaKind(2);
            speechOutput->speak(&phrase);
            secInfo.print(m_settings.m_classFormat, phrase.name());
        } else {
            secInfo.print(mediaSuppressed);
        }
        break;
    case SSYS_ALTERNATIVROUTE_NICHT_EMPFOHLEN:
    {
        CFDRouteWithCongestionStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ROUTE_MIT_STAU:
    {
        CFDAlternateRouteNotRecommendedStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_ROUTEBRECH_AKT_VERKEHRSMELD:
    {
        CFDRgRouteIsBeingCalcTrafficStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    case SSYS_NICHT_DIGITALISIERTES_GEBIET:
    {
        CFDNonDigitalizedAreaStatus phrase;
        phrase.setPriority(announcement->priority());
        speechOutput->speak(&phrase);
        secInfo.print(m_settings.m_classFormat, phrase.name());
        break;
    }
    default:
        secInfo.print(systemUnhandled, announcement->statusName(0));
        break;
    }
}
