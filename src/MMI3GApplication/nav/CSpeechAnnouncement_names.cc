/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CSpeechAnnouncement.h"

extern const char badManeuver[] __asm__("s_0947dcf8");
extern const char maneuverNone[] __asm__("s_0947dd04");
extern const char maneuverNurkurveVorher[] __asm__("s_0947dd10");
extern const char maneuverNurkurveHaupt[] __asm__("s_0947dd28");
extern const char maneuverNurkurveJetzt[] __asm__("s_0947dd3c");
extern const char maneuverNurkurveKombi[] __asm__("s_0947dd50");
extern const char maneuverNurkurveBeiVerlassenHaupt[] __asm__("s_0947dd64");
extern const char maneuverAbbiegenVorher[] __asm__("s_0947dd88");
extern const char maneuverAbbiegenHaupt[] __asm__("s_0947dda0");
extern const char maneuverAbbiegenJetzt[] __asm__("s_0947ddb4");
extern const char maneuverAbbiegenKombi[] __asm__("s_0947ddc8");
extern const char maneuverAbbiegenBeiVerlassenHaupt[] __asm__("s_0947dddc");
extern const char maneuverAbbiegenCountHaupt[] __asm__("s_0947de00");
extern const char maneuverAbbiegenCountHauptMix[] __asm__("s_0947de1c");
extern const char maneuverAbbiegenCountKombi[] __asm__("s_0947de3c");
extern const char maneuverFahrenVorher[] __asm__("s_0947de58");
extern const char maneuverFahrenVorherGeradeaus[] __asm__("s_0947de6c");
extern const char maneuverFahrenHaupt[] __asm__("s_0947de8c");
extern const char maneuverFahrenHauptGeradeaus[] __asm__("s_0947dea0");
extern const char maneuverFahrenJetzt[] __asm__("s_0947debc");
extern const char maneuverFahrenJetztGeradeaus[] __asm__("s_0947ded0");
extern const char maneuverFahrenKombi[] __asm__("s_0947deec");
extern const char maneuverDerstrassefolgenVorher[] __asm__("s_0947df00");
extern const char maneuverDerstrassefolgenVorherGeradeaus[] __asm__("s_0947df20");
extern const char maneuverDerstrassefolgenHaupt[] __asm__("s_0947df48");
extern const char maneuverDerstrassefolgenHauptGeradeaus[] __asm__("s_0947df64");
extern const char maneuverDerstrassefolgenJetzt[] __asm__("s_0947df8c");
extern const char maneuverDerstrassefolgenJetztGeradeaus[] __asm__("s_0947dfa8");
extern const char maneuverDerstrassefolgenKombi[] __asm__("s_0947dfd0");
extern const char maneuverDerstrassefolgenKombiGeradeaus[] __asm__("s_0947dfec");
extern const char maneuverBababfahrenVorher[] __asm__("s_0947e014");
extern const char maneuverBababfahrenVorherUnspecific[] __asm__("s_0947e02c");
extern const char maneuverBababfahrenHaupt[] __asm__("s_0947e050");
extern const char maneuverBababfahrenJetzt[] __asm__("s_0947e068");
extern const char maneuverBababfahrenKombi[] __asm__("s_0947e080");
extern const char maneuverBababfahrenKombi1[] __asm__("s_0947e098");
extern const char maneuverBababfahrenKombiPfb[] __asm__("s_0947e0b4");
extern const char maneuverBababfahrenExitnoHaupt[] __asm__("s_0947e0d0");
extern const char maneuverBababfahrenExitnoKombi[] __asm__("s_0947e0f0");
extern const char maneuverWendenwennmoeglichVorher[] __asm__("s_0947e110");
extern const char maneuverWendenwennmoeglichHaupt[] __asm__("s_0947e130");
extern const char maneuverWendenwennmoeglichJetzt[] __asm__("s_0947e150");
extern const char maneuverWendenwennmoeglichKombi[] __asm__("s_0947e170");
extern const char maneuverWendenankreuzungVorher[] __asm__("s_0947e190");
extern const char maneuverWendenankreuzungHaupt[] __asm__("s_0947e1b0");
extern const char maneuverWendenankreuzungJetzt[] __asm__("s_0947e1cc");
extern const char maneuverWendenankreuzungKombi[] __asm__("s_0947e1e8");
extern const char maneuverBabhaltenVorher[] __asm__("s_0947e204");
extern const char maneuverBabhaltenHaupt[] __asm__("s_0947e21c");
extern const char maneuverBabhaltenJetzt[] __asm__("s_0947e234");
extern const char maneuverBabhaltenKombi[] __asm__("s_0947e24c");
extern const char maneuverKreiselnormalVorher[] __asm__("s_0947e264");
extern const char maneuverKreiselnormalHaupt[] __asm__("s_0947e280");
extern const char maneuverKreiselnormalJetzt[] __asm__("s_0947e29c");
extern const char maneuverKreiselnormalKombi[] __asm__("s_0947e2b8");
extern const char maneuverAuskreiselVorher[] __asm__("s_0947e2d4");
extern const char maneuverAuskreiselHaupt[] __asm__("s_0947e2ec");
extern const char maneuverAuskreiselJetzt[] __asm__("s_0947e304");
extern const char maneuverAuskreiselKombi[] __asm__("s_0947e31c");
extern const char maneuverGabelungVorher[] __asm__("s_0947e334");
extern const char maneuverGabelungHaupt[] __asm__("s_0947e34c");
extern const char maneuverGabelungJetzt[] __asm__("s_0947e360");
extern const char maneuverGabelungKombi[] __asm__("s_0947e374");
extern const char maneuver3gabelungVorher[] __asm__("s_0947e388");
extern const char maneuver3gabelungVorherGeradeaus[] __asm__("s_0947e3a0");
extern const char maneuver3gabelungHaupt[] __asm__("s_0947e3c0");
extern const char maneuver3gabelungHauptGeradeaus[] __asm__("s_0947e3d8");
extern const char maneuver3gabelungJetzt[] __asm__("s_0947e3f8");
extern const char maneuver3gabelungJetztGeradeaus[] __asm__("s_0947e410");
extern const char maneuver3gabelungKombi[] __asm__("s_0947e430");
extern const char maneuver3gabelungKombiGeradeaus[] __asm__("s_0947e448");
extern const char maneuverViaplatzVorher[] __asm__("s_0947e468");
extern const char maneuverViaplatzHaupt[] __asm__("s_0947e480");
extern const char maneuverViaplatzHauptGeradeaus[] __asm__("s_0947e494");
extern const char maneuverViaplatzJetzt[] __asm__("s_0947e4b4");
extern const char maneuverViaplatzJetztGeradeaus[] __asm__("s_0947e4c8");
extern const char maneuverViaplatzKombi[] __asm__("s_0947e4e8");
extern const char maneuverViakreiselVorher[] __asm__("s_0947e4fc");
extern const char maneuverViakreiselHaupt[] __asm__("s_0947e514");
extern const char maneuverViakreiselHauptGeradeaus[] __asm__("s_0947e52c");
extern const char maneuverViakreiselJetzt[] __asm__("s_0947e54c");
extern const char maneuverViakreiselJetztGeradeaus[] __asm__("s_0947e564");
extern const char maneuverViakreiselKombi[] __asm__("s_0947e584");
extern const char maneuverBabauffahrenVorher[] __asm__("s_0947e59c");
extern const char maneuverBabauffahrenHaupt[] __asm__("s_0947e5b8");
extern const char maneuverBabauffahrenJetzt[] __asm__("s_0947e5d0");
extern const char maneuverBabauffahrenKombi[] __asm__("s_0947e5e8");
extern const char maneuverZielerreichtVorherNix[] __asm__("s_0947e600");
extern const char maneuverZielerreichtVorherNachEntf[] __asm__("s_0947e620");
extern const char maneuverZielerreichtHauptNachEntf[] __asm__("s_0947e644");
extern const char maneuverZielerreichtKombiNix[] __asm__("s_0947e668");
extern const char maneuverZielerreichtVorherQuerstr[] __asm__("s_0947e684");
extern const char maneuverZielerreichtHauptQuerstr[] __asm__("s_0947e6a8");
extern const char maneuverZielerreichtJetztQuerstr[] __asm__("s_0947e6c8");
extern const char maneuverZielerreichtKombiQuerstr[] __asm__("s_0947e6e8");
extern const char maneuverZielerreichtVorherKreisel[] __asm__("s_0947e708");
extern const char maneuverZielerreichtHauptKreisel[] __asm__("s_0947e72c");
extern const char maneuverZielerreichtJetztKreisel[] __asm__("s_0947e74c");
extern const char maneuverZielerreichtKombiKreisel[] __asm__("s_0947e76c");
extern const char maneuverZielerreichtVorherPlatz[] __asm__("s_0947e78c");
extern const char maneuverZielerreichtHauptPlatz[] __asm__("s_0947e7ac");
extern const char maneuverZielerreichtJetztPlatz[] __asm__("s_0947e7cc");
extern const char maneuverZielerreichtKombiPlatz[] __asm__("s_0947e7ec");
extern const char maneuverZielerreichtVorherKreuzung[] __asm__("s_0947e80c");
extern const char maneuverZielerreichtHauptKreuzung[] __asm__("s_0947e830");
extern const char maneuverZielerreichtJetztKreuzung[] __asm__("s_0947e854");
extern const char maneuverZielerreichtKombiKreuzung[] __asm__("s_0947e878");
extern const char maneuverFaehreVorher[] __asm__("s_0947e89c");
extern const char maneuverFaehreHaupt[] __asm__("s_0947e8b0");
extern const char maneuverFaehreJetzt[] __asm__("s_0947e8c4");
extern const char maneuverFaehreKombi[] __asm__("s_0947e8d8");
extern const char maneuverMautVorher[] __asm__("s_0947e8ec");
extern const char maneuverMautHaupt[] __asm__("s_0947e900");
extern const char maneuverMautJetzt[] __asm__("s_0947e910");
extern const char maneuverMautKombi[] __asm__("s_0947e920");
extern const char maneuverAutozugVorher[] __asm__("s_0947e930");
extern const char maneuverAutozugHaupt[] __asm__("s_0947e944");
extern const char maneuverAutozugJetzt[] __asm__("s_0947e958");
extern const char maneuverAutozugKombi[] __asm__("s_0947e96c");
extern const char maneuverTimedomainVorher[] __asm__("s_0947e980");
extern const char maneuverTimedomainHaupt[] __asm__("s_0947e998");
extern const char maneuverTimedomainJetzt[] __asm__("s_0947e9b0");
extern const char maneuverTimedomainKombi[] __asm__("s_0947e9c8");
extern const char maneuverWaypointWpErreichtJetzt[] __asm__("s_0947e9e0");
extern const char maneuverWaypointAktionJetzt[] __asm__("s_0947ea00");
extern const char maneuverWaypointAktionJetztGeradeaus[] __asm__("s_0947ea1c");
extern const char maneuverWaypointRichtungFahren[] __asm__("s_0947ea44");
extern const char maneuverWaypointGeradeausFahren[] __asm__("s_0947ea64");
extern const char maneuverIpsLinkskurve[] __asm__("s_0947ea84");
extern const char maneuverIpsRechtskurve[] __asm__("s_0947ea98");
extern const char maneuverIpsKreuzung[] __asm__("s_0947eab0");
extern const char maneuverIpsKreisverkehr[] __asm__("s_0947eac4");
extern const char maneuverIpsKurviglinks[] __asm__("s_0947eadc");
extern const char maneuverIpsKurvigrechts[] __asm__("s_0947eaf4");
extern const char maneuverIpdEnteringIpdAreaVorher[] __asm__("s_0947eb0c");
extern const char maneuverIpdEnteringIpdAreaHaupt[] __asm__("s_0947eb30");
extern const char maneuverIpdEnteringIpdAreaJetzt[] __asm__("s_0947eb54");
extern const char maneuverIpdInsideIpdArea[] __asm__("s_0947eb78");
extern const char maneuverIpdLeavingIpdAreaVorher[] __asm__("s_0947eb94");
extern const char maneuverIpdLeavingIpdAreaHaupt[] __asm__("s_0947ebb8");
extern const char maneuverIpdLeavingIpdAreaJetzt[] __asm__("s_0947ebd8");
extern const char unknownManeuver[] __asm__("s_0947ebf8");
extern const char badStatus[] __asm__("s_0947ec0c");
extern const char statusNone[] __asm__("s_0947ec10");
extern const char statusKeineZielfuehrung[] __asm__("s_0947ec1c");
extern const char statusRoutewirdberechnet[] __asm__("s_0947ec34");
extern const char statusZielerreicht[] __asm__("s_0947ec4c");
extern const char statusEsgehtlos[] __asm__("s_0947ec60");
extern const char statusStrassefolgen[] __asm__("s_0947ec70");
extern const char statusRoutewirdneuberechnet[] __asm__("s_0947ec84");
extern const char statusRoutebrechAktVerkehrsmeld[] __asm__("s_0947eca0");
extern const char statusRoutebrechVerkehrsmeld[] __asm__("s_0947ecc4");
extern const char statusStrasseweiterfolgen[] __asm__("s_0947ece4");
extern const char statusStrassennetzverlassen[] __asm__("s_0947ed00");
extern const char statusSehrLangeFolgen[] __asm__("s_0947ed1c");
extern const char statusEntfStrasseFolgen[] __asm__("s_0947ed34");
extern const char statusZielinnaehe[] __asm__("s_0947ed50");
extern const char statusNachEntfZielErreicht[] __asm__("s_0947ed64");
extern const char statusEntfPfbFolgen[] __asm__("s_0947ed84");
extern const char statusNumstrInriFolgen[] __asm__("s_0947ed9c");
extern const char statusNumstrInriWeiterFolgen[] __asm__("s_0947edb4");
extern const char statusNumstrWeiterFolgen[] __asm__("s_0947edd4");
extern const char statusAufdieNumstr[] __asm__("s_0947edf0");
extern const char statusAufdieStrtyp[] __asm__("s_0947ee04");
extern const char statusVerbSofortWieder[] __asm__("s_0947ee18");
extern const char statusVerbSofort[] __asm__("s_0947ee30");
extern const char statusVerbDanachWieder[] __asm__("s_0947ee44");
extern const char statusVerbDanach[] __asm__("s_0947ee5c");
extern const char statusVerbDemnaechstWieder[] __asm__("s_0947ee70");
extern const char statusVerbDemnaechst[] __asm__("s_0947ee8c");
extern const char statusTopicTunnel[] __asm__("s_0947eea4");
extern const char statusTopicNotTunnel[] __asm__("s_0947eeb8");
extern const char statusTopicBruecke[] __asm__("s_0947eed0");
extern const char statusTopicNotBruecke[] __asm__("s_0947eee4");
extern const char statusTopicParkhaus[] __asm__("s_0947eefc");
extern const char statusTopicParkplatz[] __asm__("s_0947ef10");
extern const char statusTopicRastplatz[] __asm__("s_0947ef28");
extern const char statusTopicTankstelle[] __asm__("s_0947ef40");
extern const char statusTopicNebenspur[] __asm__("s_0947ef58");
extern const char statusTopicFaehre[] __asm__("s_0947ef70");
extern const char statusTopicMaut[] __asm__("s_0947ef84");
extern const char statusTopicAutozug[] __asm__("s_0947ef94");
extern const char statusZielanhangParkhaus[] __asm__("s_0947efa8");
extern const char statusZielanhangParkplatz[] __asm__("s_0947efc4");
extern const char statusZielanhangRastplatz[] __asm__("s_0947efe0");
extern const char statusZielanhangDannzielerreicht[] __asm__("s_0947effc");
extern const char statusZielanhangDannzielinnaehe[] __asm__("s_0947f020");
extern const char statusZielanhangIndiezielstrasse[] __asm__("s_0947f040");
extern const char statusRouteMitFaehre[] __asm__("s_0947f064");
extern const char statusRouteMitAutozug[] __asm__("s_0947f07c");
extern const char statusRouteMitBorder[] __asm__("s_0947f094");
extern const char statusRouteMitIpd[] __asm__("s_0947f0ac");
extern const char statusRouteMitMaut[] __asm__("s_0947f0c0");
extern const char statusRouteMitMotorway[] __asm__("s_0947f0d4");
extern const char statusRouteMitTimedomain[] __asm__("s_0947f0ec");
extern const char statusRouteMitLimitedAccess[] __asm__("s_0947f108");
extern const char statusRouteMitTunnel[] __asm__("s_0947f128");
extern const char statusRouteMitUnpaved[] __asm__("s_0947f140");
extern const char statusRouteMitVignette[] __asm__("s_0947f158");
extern const char statusRouteMitSeasonalclosure[] __asm__("s_0947f170");
extern const char statusErrorNoRouteCalcErr[] __asm__("s_0947f190");
extern const char statusErrroNotAllRouteoptionsFulfilled[] __asm__("s_0947f1b0");
extern const char statusDestinationOnSide[] __asm__("s_0947f1dc");
extern const char statusRestrictionZeit[] __asm__("s_0947f1f8");
extern const char statusRestrictionFussgaengerzone[] __asm__("s_0947f210");
extern const char statusRestrictionDurchfahrtbeschraenkt[] __asm__("s_0947f234");
extern const char statusDestinationOnRestrictedRoad[] __asm__("s_0947f25c");
extern const char statusDestinationNotOnDigitizedRoad[] __asm__("s_0947f280");
extern const char statusDestinationInShownDirection[] __asm__("s_0947f2a8");
extern const char unknownStatusName[] __asm__("s_0947f2cc");
extern const char badIndex[] __asm__("s_0947f2e0");
extern const char unknownDirection[] __asm__("s_0947f2f0");
extern const char direction0[] __asm__("s_0947f2f8");
extern const char directionRechts[] __asm__("s_0947f300");
extern const char directionLinks[] __asm__("s_0947f30c");
extern const char directionGeradeaus[] __asm__("s_0947f318");
extern const char directionWaypoint0Uhr[] __asm__("s_0947f328");
extern const char directionWaypoint1Uhr[] __asm__("s_0947f33c");
extern const char directionWaypoint2Uhr[] __asm__("s_0947f350");
extern const char directionWaypoint3Uhr[] __asm__("s_0947f364");
extern const char directionWaypoint4Uhr[] __asm__("s_0947f378");
extern const char directionWaypoint5Uhr[] __asm__("s_0947f38c");
extern const char directionWaypoint6Uhr[] __asm__("s_0947f3a0");
extern const char directionWaypoint7Uhr[] __asm__("s_0947f3b4");
extern const char directionWaypoint8Uhr[] __asm__("s_0947f3c8");
extern const char directionWaypoint9Uhr[] __asm__("s_0947f3dc");
extern const char directionWaypoint10Uhr[] __asm__("s_0947f3f0");
extern const char directionWaypoint11Uhr[] __asm__("s_0947f404");
extern const char directionOneQuarter[] __asm__("s_0947f418");
extern const char directionTwoQuarter[] __asm__("s_0947f428");
extern const char directionThreeQuarter[] __asm__("s_0947f438");
extern const char noDistanceUnit[] __asm__("s_0947f44c");
extern const char distanceMeter[] __asm__("s_0947f458");
extern const char distanceKilometer[] __asm__("s_0947f468");
extern const char distanceFeet[] __asm__("s_0947f47c");
extern const char distanceYards[] __asm__("s_0947f488");
extern const char distanceQuartermiles[] __asm__("s_0947f498");
extern const char distanceMeilen[] __asm__("s_0947f4ac");
extern const char noDestination[] __asm__("s_0947f4bc");
extern const char destinationPZiel[] __asm__("s_0947f4cc");
extern const char destinationPZwziel[] __asm__("s_0947f4d8");
extern const char destinationPZielgeb[] __asm__("s_0947f4e8");
extern const char destinationPZwzielgeb[] __asm__("s_0947f4f8");
extern const char unknownCompass[] __asm__("s_0947f508");
extern const char compassNone[] __asm__("s_0947f50c");
extern const char compass2[] __asm__("s_0947f514");
extern const char compassEast[] __asm__("s_0947f514");
extern const char compass22[] __asm__("s_0947f51c");
extern const char compassNorth[] __asm__("s_0947f51c");
extern const char compass222[] __asm__("s_0947f524");
extern const char compassWest[] __asm__("s_0947f524");
extern const char compass2222[] __asm__("s_0947f52c");
extern const char compassSouth[] __asm__("s_0947f52c");

const char *CSpeechAnnouncement::maneuverName(unsigned index) const
{
    if (index > 1)
        return badManeuver;
    int maneuver = index == 0 ? m_maneuver : m_nextManeuver;
    switch (maneuver) {
    case SACT_NONE:
        return maneuverNone;
    case SACT_NURKURVE_VORHER:
        return maneuverNurkurveVorher;
    case SACT_NURKURVE_HAUPT:
        return maneuverNurkurveHaupt;
    case SACT_NURKURVE_JETZT:
        return maneuverNurkurveJetzt;
    case SACT_NURKURVE_KOMBI:
        return maneuverNurkurveKombi;
    case SACT_NURKURVE_BEI_VERLASSEN_HAUPT:
        return maneuverNurkurveBeiVerlassenHaupt;
    case SACT_ABBIEGEN_VORHER:
        return maneuverAbbiegenVorher;
    case SACT_ABBIEGEN_HAUPT:
        return maneuverAbbiegenHaupt;
    case SACT_ABBIEGEN_JETZT:
        return maneuverAbbiegenJetzt;
    case SACT_ABBIEGEN_KOMBI:
        return maneuverAbbiegenKombi;
    case SACT_ABBIEGEN_BEI_VERLASSEN_HAUPT:
        return maneuverAbbiegenBeiVerlassenHaupt;
    case SACT_ABBIEGEN_BEI_VERLASSEN_HAUPT_2:
        return maneuverAbbiegenBeiVerlassenHaupt;
    case SACT_ABBIEGEN_COUNT_HAUPT:
        return maneuverAbbiegenCountHaupt;
    case SACT_ABBIEGEN_COUNT_HAUPT_MIX:
        return maneuverAbbiegenCountHauptMix;
    case SACT_ABBIEGEN_COUNT_KOMBI:
        return maneuverAbbiegenCountKombi;
    case SACT_FAHREN_VORHER:
        return maneuverFahrenVorher;
    case SACT_FAHREN_VORHER_GERADEAUS:
        return maneuverFahrenVorherGeradeaus;
    case SACT_FAHREN_HAUPT:
        return maneuverFahrenHaupt;
    case SACT_FAHREN_HAUPT_GERADEAUS:
        return maneuverFahrenHauptGeradeaus;
    case SACT_FAHREN_JETZT:
        return maneuverFahrenJetzt;
    case SACT_FAHREN_JETZT_GERADEAUS:
        return maneuverFahrenJetztGeradeaus;
    case SACT_FAHREN_KOMBI:
        return maneuverFahrenKombi;
    case SACT_DERSTRASSEFOLGEN_VORHER:
        return maneuverDerstrassefolgenVorher;
    case SACT_DERSTRASSEFOLGEN_VORHER_GERADEAUS:
        return maneuverDerstrassefolgenVorherGeradeaus;
    case SACT_DERSTRASSEFOLGEN_HAUPT:
        return maneuverDerstrassefolgenHaupt;
    case SACT_DERSTRASSEFOLGEN_HAUPT_GERADEAUS:
        return maneuverDerstrassefolgenHauptGeradeaus;
    case SACT_DERSTRASSEFOLGEN_JETZT:
        return maneuverDerstrassefolgenJetzt;
    case SACT_DERSTRASSEFOLGEN_JETZT_GERADEAUS:
        return maneuverDerstrassefolgenJetztGeradeaus;
    case SACT_DERSTRASSEFOLGEN_KOMBI:
        return maneuverDerstrassefolgenKombi;
    case SACT_DERSTRASSEFOLGEN_KOMBI_GERADEAUS:
        return maneuverDerstrassefolgenKombiGeradeaus;
    case SACT_BABABFAHREN_VORHER:
        return maneuverBababfahrenVorher;
    case SACT_BABABFAHREN_VORHER_UNSPECIFIC:
        return maneuverBababfahrenVorherUnspecific;
    case SACT_BABABFAHREN_HAUPT:
        return maneuverBababfahrenHaupt;
    case SACT_BABABFAHREN_JETZT:
        return maneuverBababfahrenJetzt;
    case SACT_BABABFAHREN_KOMBI:
        return maneuverBababfahrenKombi;
    case SACT_BABABFAHREN_KOMBI_1:
        return maneuverBababfahrenKombi1;
    case SACT_BABABFAHREN_KOMBI_PFB:
        return maneuverBababfahrenKombiPfb;
    case SACT_BABABFAHREN_EXITNO_HAUPT:
        return maneuverBababfahrenExitnoHaupt;
    case SACT_BABABFAHREN_EXITNO_KOMBI:
        return maneuverBababfahrenExitnoKombi;
    case SACT_WENDENWENNMOEGLICH_VORHER:
        return maneuverWendenwennmoeglichVorher;
    case SACT_WENDENWENNMOEGLICH_HAUPT:
        return maneuverWendenwennmoeglichHaupt;
    case SACT_WENDENWENNMOEGLICH_JETZT:
        return maneuverWendenwennmoeglichJetzt;
    case SACT_WENDENWENNMOEGLICH_KOMBI:
        return maneuverWendenwennmoeglichKombi;
    case SACT_WENDENANKREUZUNG_VORHER:
        return maneuverWendenankreuzungVorher;
    case SACT_WENDENANKREUZUNG_HAUPT:
        return maneuverWendenankreuzungHaupt;
    case SACT_WENDENANKREUZUNG_JETZT:
        return maneuverWendenankreuzungJetzt;
    case SACT_WENDENANKREUZUNG_KOMBI:
        return maneuverWendenankreuzungKombi;
    case SACT_BABHALTEN_VORHER:
        return maneuverBabhaltenVorher;
    case SACT_BABHALTEN_HAUPT:
        return maneuverBabhaltenHaupt;
    case SACT_BABHALTEN_JETZT:
        return maneuverBabhaltenJetzt;
    case SACT_BABHALTEN_KOMBI:
        return maneuverBabhaltenKombi;
    case SACT_KREISELNORMAL_VORHER:
        return maneuverKreiselnormalVorher;
    case SACT_KREISELNORMAL_HAUPT:
        return maneuverKreiselnormalHaupt;
    case SACT_KREISELNORMAL_JETZT:
        return maneuverKreiselnormalJetzt;
    case SACT_KREISELNORMAL_KOMBI:
        return maneuverKreiselnormalKombi;
    case SACT_AUSKREISEL_VORHER:
        return maneuverAuskreiselVorher;
    case SACT_AUSKREISEL_HAUPT:
        return maneuverAuskreiselHaupt;
    case SACT_AUSKREISEL_JETZT:
        return maneuverAuskreiselJetzt;
    case SACT_AUSKREISEL_KOMBI:
        return maneuverAuskreiselKombi;
    case SACT_GABELUNG_VORHER:
        return maneuverGabelungVorher;
    case SACT_GABELUNG_HAUPT:
        return maneuverGabelungHaupt;
    case SACT_GABELUNG_JETZT:
        return maneuverGabelungJetzt;
    case SACT_GABELUNG_KOMBI:
        return maneuverGabelungKombi;
    case SACT_3GABELUNG_VORHER:
        return maneuver3gabelungVorher;
    case SACT_3GABELUNG_VORHER_GERADEAUS:
        return maneuver3gabelungVorherGeradeaus;
    case SACT_3GABELUNG_HAUPT:
        return maneuver3gabelungHaupt;
    case SACT_3GABELUNG_HAUPT_GERADEAUS:
        return maneuver3gabelungHauptGeradeaus;
    case SACT_3GABELUNG_JETZT:
        return maneuver3gabelungJetzt;
    case SACT_3GABELUNG_JETZT_GERADEAUS:
        return maneuver3gabelungJetztGeradeaus;
    case SACT_3GABELUNG_KOMBI:
        return maneuver3gabelungKombi;
    case SACT_3GABELUNG_KOMBI_GERADEAUS:
        return maneuver3gabelungKombiGeradeaus;
    case SACT_VIAPLATZ_VORHER:
        return maneuverViaplatzVorher;
    case SACT_VIAPLATZ_HAUPT:
        return maneuverViaplatzHaupt;
    case SACT_VIAPLATZ_HAUPT_GERADEAUS:
        return maneuverViaplatzHauptGeradeaus;
    case SACT_VIAPLATZ_JETZT:
        return maneuverViaplatzJetzt;
    case SACT_VIAPLATZ_JETZT_GERADEAUS:
        return maneuverViaplatzJetztGeradeaus;
    case SACT_VIAPLATZ_KOMBI:
        return maneuverViaplatzKombi;
    case SACT_VIAKREISEL_VORHER:
        return maneuverViakreiselVorher;
    case SACT_VIAKREISEL_HAUPT:
        return maneuverViakreiselHaupt;
    case SACT_VIAKREISEL_HAUPT_GERADEAUS:
        return maneuverViakreiselHauptGeradeaus;
    case SACT_VIAKREISEL_JETZT:
        return maneuverViakreiselJetzt;
    case SACT_VIAKREISEL_JETZT_GERADEAUS:
        return maneuverViakreiselJetztGeradeaus;
    case SACT_VIAKREISEL_KOMBI:
        return maneuverViakreiselKombi;
    case SACT_BABAUFFAHREN_VORHER:
        return maneuverBabauffahrenVorher;
    case SACT_BABAUFFAHREN_HAUPT:
        return maneuverBabauffahrenHaupt;
    case SACT_BABAUFFAHREN_JETZT:
        return maneuverBabauffahrenJetzt;
    case SACT_BABAUFFAHREN_KOMBI:
        return maneuverBabauffahrenKombi;
    case SACT_ZIELERREICHT_VORHER_NIX:
        return maneuverZielerreichtVorherNix;
    case SACT_ZIELERREICHT_VORHER_NACH_ENTF:
        return maneuverZielerreichtVorherNachEntf;
    case SACT_ZIELERREICHT_HAUPT_NACH_ENTF:
        return maneuverZielerreichtHauptNachEntf;
    case SACT_ZIELERREICHT_KOMBI_NIX:
        return maneuverZielerreichtKombiNix;
    case SACT_ZIELERREICHT_VORHER_QUERSTR:
        return maneuverZielerreichtVorherQuerstr;
    case SACT_ZIELERREICHT_HAUPT_QUERSTR:
        return maneuverZielerreichtHauptQuerstr;
    case SACT_ZIELERREICHT_JETZT_QUERSTR:
        return maneuverZielerreichtJetztQuerstr;
    case SACT_ZIELERREICHT_KOMBI_QUERSTR:
        return maneuverZielerreichtKombiQuerstr;
    case SACT_ZIELERREICHT_VORHER_KREISEL:
        return maneuverZielerreichtVorherKreisel;
    case SACT_ZIELERREICHT_HAUPT_KREISEL:
        return maneuverZielerreichtHauptKreisel;
    case SACT_ZIELERREICHT_JETZT_KREISEL:
        return maneuverZielerreichtJetztKreisel;
    case SACT_ZIELERREICHT_KOMBI_KREISEL:
        return maneuverZielerreichtKombiKreisel;
    case SACT_ZIELERREICHT_VORHER_PLATZ:
        return maneuverZielerreichtVorherPlatz;
    case SACT_ZIELERREICHT_HAUPT_PLATZ:
        return maneuverZielerreichtHauptPlatz;
    case SACT_ZIELERREICHT_JETZT_PLATZ:
        return maneuverZielerreichtJetztPlatz;
    case SACT_ZIELERREICHT_KOMBI_PLATZ:
        return maneuverZielerreichtKombiPlatz;
    case SACT_ZIELERREICHT_VORHER_KREUZUNG:
        return maneuverZielerreichtVorherKreuzung;
    case SACT_ZIELERREICHT_HAUPT_KREUZUNG:
        return maneuverZielerreichtHauptKreuzung;
    case SACT_ZIELERREICHT_JETZT_KREUZUNG:
        return maneuverZielerreichtJetztKreuzung;
    case SACT_ZIELERREICHT_KOMBI_KREUZUNG:
        return maneuverZielerreichtKombiKreuzung;
    case SACT_FAEHRE_VORHER:
        return maneuverFaehreVorher;
    case SACT_FAEHRE_HAUPT:
        return maneuverFaehreHaupt;
    case SACT_FAEHRE_JETZT:
        return maneuverFaehreJetzt;
    case SACT_FAEHRE_KOMBI:
        return maneuverFaehreKombi;
    case SACT_MAUT_VORHER:
        return maneuverMautVorher;
    case SACT_MAUT_HAUPT:
        return maneuverMautHaupt;
    case SACT_MAUT_JETZT:
        return maneuverMautJetzt;
    case SACT_MAUT_KOMBI:
        return maneuverMautKombi;
    case SACT_AUTOZUG_VORHER:
        return maneuverAutozugVorher;
    case SACT_AUTOZUG_HAUPT:
        return maneuverAutozugHaupt;
    case SACT_AUTOZUG_JETZT:
        return maneuverAutozugJetzt;
    case SACT_AUTOZUG_KOMBI:
        return maneuverAutozugKombi;
    case SACT_TIMEDOMAIN_VORHER:
        return maneuverTimedomainVorher;
    case SACT_TIMEDOMAIN_HAUPT:
        return maneuverTimedomainHaupt;
    case SACT_TIMEDOMAIN_JETZT:
        return maneuverTimedomainJetzt;
    case SACT_TIMEDOMAIN_KOMBI:
        return maneuverTimedomainKombi;
    case SACT_WAYPOINT_WP_ERREICHT_JETZT:
        return maneuverWaypointWpErreichtJetzt;
    case SACT_WAYPOINT_AKTION_JETZT:
        return maneuverWaypointAktionJetzt;
    case SACT_WAYPOINT_AKTION_JETZT_GERADEAUS:
        return maneuverWaypointAktionJetztGeradeaus;
    case SACT_WAYPOINT_RICHTUNG_FAHREN:
        return maneuverWaypointRichtungFahren;
    case SACT_WAYPOINT_GERADEAUS_FAHREN:
        return maneuverWaypointGeradeausFahren;
    case SACT_IPS_LINKSKURVE:
        return maneuverIpsLinkskurve;
    case SACT_IPS_RECHTSKURVE:
        return maneuverIpsRechtskurve;
    case SACT_IPS_KREUZUNG:
        return maneuverIpsKreuzung;
    case SACT_IPS_KREISVERKEHR:
        return maneuverIpsKreisverkehr;
    case SACT_IPS_KURVIGLINKS:
        return maneuverIpsKurviglinks;
    case SACT_IPS_KURVIGRECHTS:
        return maneuverIpsKurvigrechts;
    case SACT_IPD_ENTERING_IPD_AREA_VORHER:
        return maneuverIpdEnteringIpdAreaVorher;
    case SACT_IPD_ENTERING_IPD_AREA_HAUPT:
        return maneuverIpdEnteringIpdAreaHaupt;
    case SACT_IPD_ENTERING_IPD_AREA_JETZT:
        return maneuverIpdEnteringIpdAreaJetzt;
    case SACT_IPD_INSIDE_IPD_AREA:
        return maneuverIpdInsideIpdArea;
    case SACT_IPD_LEAVING_IPD_AREA_VORHER:
        return maneuverIpdLeavingIpdAreaVorher;
    case SACT_IPD_LEAVING_IPD_AREA_HAUPT:
        return maneuverIpdLeavingIpdAreaHaupt;
    case SACT_IPD_LEAVING_IPD_AREA_JETZT:
        return maneuverIpdLeavingIpdAreaJetzt;
    default:
        return unknownManeuver;
    }
}

const char *CSpeechAnnouncement::statusName(unsigned index) const
{
    if (index > 2)
        return badStatus;
    switch (m_status[index]) {
    case SSYS_NONE:
        return statusNone;
    case SSYS_KEINE_ZIELFUEHRUNG:
        return statusKeineZielfuehrung;
    case SSYS_ROUTEWIRDBERECHNET:
        return statusRoutewirdberechnet;
    case SSYS_ZIELERREICHT:
        return statusZielerreicht;
    case SSYS_ESGEHTLOS:
        return statusEsgehtlos;
    case SSYS_STRASSEFOLGEN:
        return statusStrassefolgen;
    case SSYS_ROUTEWIRDNEUBERECHNET:
        return statusRoutewirdneuberechnet;
    case SSYS_ROUTEBRECH_AKT_VERKEHRSMELD:
        return statusRoutebrechAktVerkehrsmeld;
    case SSYS_ROUTEBRECH_VERKEHRSMELD:
        return statusRoutebrechVerkehrsmeld;
    case SSYS_STRASSEWEITERFOLGEN:
        return statusStrasseweiterfolgen;
    case SSYS_STRASSENNETZVERLASSEN:
        return statusStrassennetzverlassen;
    case SSYS_SEHR_LANGE_FOLGEN:
        return statusSehrLangeFolgen;
    case SSYS_ENTF_STRASSE_FOLGEN:
        return statusEntfStrasseFolgen;
    case SSYS_ZIELINNAEHE:
        return statusZielinnaehe;
    case SSYS_NACH_ENTF_ZIEL_ERREICHT:
        return statusNachEntfZielErreicht;
    case SSYS_ENTF_PFB_FOLGEN:
        return statusEntfPfbFolgen;
    case SSYS_NUMSTR_INRI_FOLGEN:
        return statusNumstrInriFolgen;
    case SSYS_NUMSTR_INRI_WEITER_FOLGEN:
        return statusNumstrInriWeiterFolgen;
    case SSYS_NUMSTR_WEITER_FOLGEN:
        return statusNumstrWeiterFolgen;
    case SSYS_AUFDIE_NUMSTR:
        return statusAufdieNumstr;
    case SSYS_AUFDIE_STRTYP:
        return statusAufdieStrtyp;
    case SSYS_VERB_SOFORT_WIEDER:
        return statusVerbSofortWieder;
    case SSYS_VERB_SOFORT:
        return statusVerbSofort;
    case SSYS_VERB_DANACH_WIEDER:
        return statusVerbDanachWieder;
    case SSYS_VERB_DANACH:
        return statusVerbDanach;
    case SSYS_VERB_DEMNAECHST_WIEDER:
        return statusVerbDemnaechstWieder;
    case SSYS_VERB_DEMNAECHST:
        return statusVerbDemnaechst;
    case SSYS_TOPIC_TUNNEL:
        return statusTopicTunnel;
    case SSYS_TOPIC_NOT_TUNNEL:
        return statusTopicNotTunnel;
    case SSYS_TOPIC_BRUECKE:
        return statusTopicBruecke;
    case SSYS_TOPIC_NOT_BRUECKE:
        return statusTopicNotBruecke;
    case SSYS_TOPIC_PARKHAUS:
        return statusTopicParkhaus;
    case SSYS_TOPIC_PARKPLATZ:
        return statusTopicParkplatz;
    case SSYS_TOPIC_RASTPLATZ:
        return statusTopicRastplatz;
    case SSYS_TOPIC_TANKSTELLE:
        return statusTopicTankstelle;
    case SSYS_TOPIC_NEBENSPUR:
        return statusTopicNebenspur;
    case SSYS_TOPIC_FAEHRE:
        return statusTopicFaehre;
    case SSYS_TOPIC_MAUT:
        return statusTopicMaut;
    case SSYS_TOPIC_AUTOZUG:
        return statusTopicAutozug;
    case SSYS_ZIELANHANG_PARKHAUS:
        return statusZielanhangParkhaus;
    case SSYS_ZIELANHANG_PARKPLATZ:
        return statusZielanhangParkplatz;
    case SSYS_ZIELANHANG_RASTPLATZ:
        return statusZielanhangRastplatz;
    case SSYS_ZIELANHANG_DANNZIELERREICHT:
        return statusZielanhangDannzielerreicht;
    case SSYS_ZIELANHANG_DANNZIELINNAEHE:
        return statusZielanhangDannzielinnaehe;
    case SSYS_ZIELANHANG_INDIEZIELSTRASSE:
        return statusZielanhangIndiezielstrasse;
    case SSYS_ROUTE_MIT_FAEHRE:
        return statusRouteMitFaehre;
    case SSYS_ROUTE_MIT_AUTOZUG:
        return statusRouteMitAutozug;
    case SSYS_ROUTE_MIT_BORDER:
        return statusRouteMitBorder;
    case SSYS_ROUTE_MIT_IPD:
        return statusRouteMitIpd;
    case SSYS_ROUTE_MIT_MAUT:
        return statusRouteMitMaut;
    case SSYS_ROUTE_MIT_MOTORWAY:
        return statusRouteMitMotorway;
    case SSYS_ROUTE_MIT_TIMEDOMAIN:
        return statusRouteMitTimedomain;
    case SSYS_ROUTE_MIT_LIMITED_ACCESS:
        return statusRouteMitLimitedAccess;
    case SSYS_ROUTE_MIT_TUNNEL:
        return statusRouteMitTunnel;
    case SSYS_ROUTE_MIT_UNPAVED:
        return statusRouteMitUnpaved;
    case SSYS_ROUTE_MIT_VIGNETTE:
        return statusRouteMitVignette;
    case SSYS_ROUTE_MIT_SEASONALCLOSURE:
        return statusRouteMitSeasonalclosure;
    case SSYS_ERROR_NO_ROUTE_CALC_ERR:
        return statusErrorNoRouteCalcErr;
    case SSYS_ERRRO_NOT_ALL_ROUTEOPTIONS_FULFILLED:
        return statusErrroNotAllRouteoptionsFulfilled;
    case SSYS_DESTINATION_ON_SIDE:
        return statusDestinationOnSide;
    case SSYS_RESTRICTION_ZEIT:
        return statusRestrictionZeit;
    case SSYS_RESTRICTION_FUSSGAENGERZONE:
        return statusRestrictionFussgaengerzone;
    case SSYS_RESTRICTION_DURCHFAHRTBESCHRAENKT:
        return statusRestrictionDurchfahrtbeschraenkt;
    case SSYS_DESTINATION_ON_RESTRICTED_ROAD:
        return statusDestinationOnRestrictedRoad;
    case SSYS_DESTINATION_NOT_ON_DIGITIZED_ROAD:
        return statusDestinationNotOnDigitizedRoad;
    case SSYS_DESTINATION_IN_SHOWN_DIRECTION:
        return statusDestinationInShownDirection;
    default:
        return unknownStatusName;
    }
}

const char *CSpeechAnnouncement::directionName(unsigned index) const
{
    if (index > 1)
        return badIndex;
    switch (m_direction[index]) {
    case DIR_0:
        return direction0;
    case DIR_RECHTS:
        return directionRechts;
    case DIR_LINKS:
        return directionLinks;
    case DIR_GERADEAUS:
        return directionGeradeaus;
    case DIR_WAYPOINT_0_UHR:
        return directionWaypoint0Uhr;
    case DIR_WAYPOINT_1_UHR:
        return directionWaypoint1Uhr;
    case DIR_WAYPOINT_2_UHR:
        return directionWaypoint2Uhr;
    case DIR_WAYPOINT_3_UHR:
        return directionWaypoint3Uhr;
    case DIR_WAYPOINT_4_UHR:
        return directionWaypoint4Uhr;
    case DIR_WAYPOINT_5_UHR:
        return directionWaypoint5Uhr;
    case DIR_WAYPOINT_6_UHR:
        return directionWaypoint6Uhr;
    case DIR_WAYPOINT_7_UHR:
        return directionWaypoint7Uhr;
    case DIR_WAYPOINT_8_UHR:
        return directionWaypoint8Uhr;
    case DIR_WAYPOINT_9_UHR:
        return directionWaypoint9Uhr;
    case DIR_WAYPOINT_10_UHR:
        return directionWaypoint10Uhr;
    case DIR_WAYPOINT_11_UHR:
        return directionWaypoint11Uhr;
    case DIR_ONE_QUARTER:
        return directionOneQuarter;
    case DIR_TWO_QUARTER:
        return directionTwoQuarter;
    case DIR_THREE_QUARTER:
        return directionThreeQuarter;
    default:
        return unknownDirection;
    }
}

const char *CSpeechAnnouncement::distanceUnitName() const
{
    switch (m_distanceUnit) {
    case ZFDIST_METER:
        return distanceMeter;
    case ZFDIST_KILOMETER:
        return distanceKilometer;
    case ZFDIST_FEET:
        return distanceFeet;
    case ZFDIST_YARDS:
        return distanceYards;
    case ZFDIST_QUARTERMILES:
        return distanceQuartermiles;
    case ZFDIST_MEILEN:
        return distanceMeilen;
    default:
        return noDistanceUnit;
    }
}

const char *CSpeechAnnouncement::destinationName() const
{
    switch (m_destination) {
    case ZFS_P_ZIEL:
        return destinationPZiel;
    case ZFS_P_ZWZIEL:
        return destinationPZwziel;
    case ZFS_P_ZIELGEB:
        return destinationPZielgeb;
    case ZFS_P_ZWZIELGEB:
        return destinationPZwzielgeb;
    default:
        return noDestination;
    }
}

const char *CSpeechAnnouncement::compassName() const
{
    switch (m_compass) {
    case COMPASS_NONE:
        return compassNone;
    case COMPASS_EAST:
        return compass2;
    case COMPASS_NORTH:
        return compass22;
    case COMPASS_WEST:
        return compass222;
    case COMPASS_SOUTH:
        return compass2222;
    default:
        return unknownCompass;
    }
}
