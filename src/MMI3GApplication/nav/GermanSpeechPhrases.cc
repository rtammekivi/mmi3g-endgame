/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_0946acd0");
extern const char demnaechstKurve[] __asm__("s_0946ad44");
extern const char kurve[] __asm__("s_0946ad58");
extern const char kurve2[] __asm__("s_0946ad60");
extern const char kurve3[] __asm__("s_0946ad68");
extern const char bitteBeiVerlassen[] __asm__("s_0946ad70");
extern const char demnaechstAbbiegen[] __asm__("s_0946ad88");
extern const char bitteAbbiegen[] __asm__("s_0946ad9c");
extern const char abbiegen[] __asm__("s_0946adb0");
extern const char abbiegen2[] __asm__("s_0946adbc");
extern const char bitteBeiVerlassenAbbiegen[] __asm__("s_0946adc8");
extern const char bitteBeiVerlassenGeradeausFahren[] __asm__("s_0946ade8");
extern const char bitteInDieStrasseAbbiegen[] __asm__("s_0946ae10");
extern const char bitteStrasseAbbiegen[] __asm__("s_0946ae30");
extern const char inDieStrasseAbbiegen[] __asm__("s_0946ae4c");
extern const char demnaechstFahren[] __asm__("s_0946ae68");
extern const char demnaechstFahren2[] __asm__("s_0946ae7c");
extern const char bitteFahren[] __asm__("s_0946ae90");
extern const char fahren[] __asm__("s_0946aea0");
extern const char fahren2[] __asm__("s_0946aeac");
extern const char bitteDerFolgen[] __asm__("s_0946aeb4");
extern const char derFolgen[] __asm__("s_0946aec8");
extern const char derFolgen2[] __asm__("s_0946aed8");
extern const char bitteAbfahren[] __asm__("s_0946aee8");
extern const char bitteAnDerAusfahrtAbfahren[] __asm__("s_0946aef8");
extern const char abfahren[] __asm__("s_0946af18");
extern const char anDerAusfahrtAbfahren[] __asm__("s_0946af24");
extern const char abfahren2[] __asm__("s_0946af40");
extern const char derParallelfahrbahnFolgen[] __asm__("s_0946af4c");
extern const char bitteAnDerAusfahrtAbfahren2[] __asm__("s_0946af68");
extern const char anDerAusfahrtAbfahren2[] __asm__("s_0946af88");
extern const char demnaechstWenden[] __asm__("s_0946afa4");
extern const char wennMoeglichBitteWenden[] __asm__("s_0946afb8");
extern const char wenden[] __asm__("s_0946afd4");
extern const char bitteWenden[] __asm__("s_0946afdc");
extern const char wenden2[] __asm__("s_0946afec");
extern const char bitteFahren2[] __asm__("s_0946aff4");
extern const char fahren3[] __asm__("s_0946b004");
extern const char fahren4[] __asm__("s_0946b010");
extern const char demnaechstEinKreisverkehr[] __asm__("s_0946b018");
extern const char bitteDenKreisverkehrAnDerAngezeigtenStrasseVerlassen[] __asm__("s_0946b034");
extern const char bitteDenKreisverkehrAnDerAngezeigtenAusfahrtVerlassen[] __asm__("s_0946b070");
extern const char argumentText[] __asm__("s_0946b0b0");
extern const char folgtEinKreisverkehr[] __asm__("s_0946b0b4");
extern const char bitteDenKreisverkehrAnDerStrasseVerlassen[] __asm__("s_0946b0cc");
extern const char bitteDenKreisverkehrAnDerAusfahrtVerlassen[] __asm__("s_0946b0fc");
extern const char demnaechstEinPlatz[] __asm__("s_0946b130");
extern const char bitteUeberDenPlatzFahren[] __asm__("s_0946b148");
extern const char ueberDenPlatzFahren[] __asm__("s_0946b168");
extern const char folgtEinPlatz[] __asm__("s_0946b184");
extern const char bitteUeberDenKreisverkehrFahren[] __asm__("s_0946b194");
extern const char ueberDenKreisverkehrFahren[] __asm__("s_0946b1bc");
extern const char habenSieIhrErreicht[] __asm__("s_0946b1dc");
extern const char sieHabenIhrErreicht[] __asm__("s_0946b1f4");
extern const char demnaechstDieQuerstrasseIstIhr[] __asm__("s_0946b20c");
extern const char dieQuerstrasseIstIhr[] __asm__("s_0946b230");
extern const char dieQuerstrasseIstIhr2[] __asm__("s_0946b24c");
extern const char derKreisverkehrIstIhr[] __asm__("s_0946b268");
extern const char derKreisverkehrIstIhr2[] __asm__("s_0946b284");
extern const char derPlatzIstIhr[] __asm__("s_0946b2a0");
extern const char derPlatzIstIhr2[] __asm__("s_0946b2b4");
extern const char demnaechstEineFaehre[] __asm__("s_0946b2c8");
extern const char faehre[] __asm__("s_0946b2e0");
extern const char achtungFaehre[] __asm__("s_0946b2e8");
extern const char demnaechstEineMautstrasse[] __asm__("s_0946b2f8");
extern const char mautstrasse[] __asm__("s_0946b314");
extern const char achtungMautstrasse[] __asm__("s_0946b324");
extern const char demnaechstEinAutozug[] __asm__("s_0946b338");
extern const char autozug[] __asm__("s_0946b350");
extern const char achtungAutozug[] __asm__("s_0946b35c");
extern const char zeitabhaengigeVerkehrsfuehrung[] __asm__("s_0946b36c");
extern const char achtungZeitabhaengigeVerkehrsfuehrung[] __asm__("s_0946b390");
extern const char punktErreicht[] __asm__("s_0946b3b8");
extern const char jetzt[] __asm__("s_0946b3c8");
extern const char bitteRichtungUhr[] __asm__("s_0946b3d0");
extern const char bitteDieserRichtungWeiterFolgen[] __asm__("s_0946b3e4");
extern const char inKuerzeErreichenSieEinGebietInDemZielfuehrung[] __asm__("s_0946b408");
extern const char erreichenSieEinGebietInDemZielfuehrungDurchFahrempfehlungen[] __asm__("s_0946b46c");
extern const char jetztErreichenSieEinGebietInDemZielfuehrungDurch[] __asm__("s_0946b4c8");
extern const char sieBefindenSichInEinemGebietInDemZielfuehrung[] __asm__("s_0946b528");
extern const char zfsDDSageactionDNichtBehandelt[] __asm__("s_0946b58c");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_0946b5b8");
extern const char dieZielfuehrungIstNichtAktiv[] __asm__("s_0946b5d8");
extern const char dieRouteWirdBerechnet[] __asm__("s_0946b5fc");
extern const char dieRouteWirdNeuBerechnet[] __asm__("s_0946b618");
extern const char dieRouteWirdAufgrundAktuellerVerkehrsmeldungenNeuBerechnet[] __asm__("s_0946b638");
extern const char dieRouteWirdAufgrundVonVerkehrsmeldungenNeuBerechnet[] __asm__("s_0946b67c");
extern const char esKannLosgehen[] __asm__("s_0946b6b8");
extern const char bitteDerFolgen2[] __asm__("s_0946b6cc");
extern const char bitteDerWeiterFolgen[] __asm__("s_0946b6e0");
extern const char bitteDemRichtungspfeilFolgen[] __asm__("s_0946b6f8");
extern const char dasIstInDerNaehe[] __asm__("s_0946b718");
extern const char bitteSehrLangeDerFolgen[] __asm__("s_0946b730");
extern const char bitteDerFolgen3[] __asm__("s_0946b74c");
extern const char bitteDerParallelfahrbahnFolgen[] __asm__("s_0946b760");
extern const char derFolgen3[] __asm__("s_0946b784");
extern const char derWeiterFolgen[] __asm__("s_0946b794");
extern const char derWeiterFolgen2[] __asm__("s_0946b7a8");
extern const char aufDie[] __asm__("s_0946b7bc");
extern const char aufDie2[] __asm__("s_0946b7c8");
extern const char undSofortWieder[] __asm__("s_0946b7d4");
extern const char undSofort[] __asm__("s_0946b7e8");
extern const char undDanachDemnaechstWieder[] __asm__("s_0946b7f4");
extern const char undDanachWieder[] __asm__("s_0946b814");
extern const char undDanachDemnaechst[] __asm__("s_0946b828");
extern const char undDanach[] __asm__("s_0946b840");
extern const char inDenTunnel[] __asm__("s_0946b84c");
extern const char nichtInDenTunnel[] __asm__("s_0946b85c");
extern const char aufDieBruecke[] __asm__("s_0946b870");
extern const char nichtAufDieBruecke[] __asm__("s_0946b880");
extern const char inDasParkhaus[] __asm__("s_0946b898");
extern const char aufDenParkplatz[] __asm__("s_0946b8a8");
extern const char aufDenRastplatz[] __asm__("s_0946b8bc");
extern const char aufDieTankstelle[] __asm__("s_0946b8d0");
extern const char aufDieNebenspur[] __asm__("s_0946b8e4");
extern const char benutzenSieDieFaehre[] __asm__("s_0946b8f8");
extern const char benutzenSieDenAutozug[] __asm__("s_0946b910");
extern const char dasParkhausIstIhr[] __asm__("s_0946b92c");
extern const char derParkplatzIstIhr[] __asm__("s_0946b944");
extern const char derRastplatzIstIhr[] __asm__("s_0946b95c");
extern const char dannHabenSieIhrErreicht[] __asm__("s_0946b974");
extern const char dannIstIhrInDerNaehe[] __asm__("s_0946b990");
extern const char inDieZielstrasse[] __asm__("s_0946b9ac");
extern const char achtungFussgaengerzone[] __asm__("s_0946b9c0");
extern const char achtungDurchfahrtsbeschraenkung[] __asm__("s_0946b9d8");
extern const char ankunftCa[] __asm__("s_0946b9fc");
extern const char achtungFaehreAufDerRoute[] __asm__("s_0946ba08");
extern const char achtungAutozugAufDerRoute[] __asm__("s_0946ba28");
extern const char achtungMautstrasseAufDerRoute[] __asm__("s_0946ba48");
extern const char achtungAutobahnAufDerRoute[] __asm__("s_0946ba6c");
extern const char achtungDurchfahrtsbeschraenkungAufDerRoute[] __asm__("s_0946ba8c");
extern const char achtungTunnelAufDerRoute[] __asm__("s_0946babc");
extern const char achtungVignetteErforderlichAufDerRoute[] __asm__("s_0946badc");
extern const char achtungJahreszeitlichGesperrteStrasseAufDerRoute[] __asm__("s_0946bb08");
extern const char zuDiesemZielKoennenKeineRoutenBerechnetWerden[] __asm__("s_0946bb40");
extern const char eineRouteMitAllenGewaehltenEinstellungenKannNichtBerechnet[] __asm__("s_0946bb78");
extern const char bitteNavigationsCdEinlegen[] __asm__("s_0946bbc4");
extern const char dasZielIst[] __asm__("s_0946bbe4");
extern const char zfsDDSysactionDNichtBehandelt[] __asm__("s_0946bbf4");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_0946bc20");

const char *germanSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082d37d4");
const char *germanSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082d3da0");

const char *germanSayActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return demnaechstKurve;
    case 2:
        return kurve;
    case 3:
        return kurve2;
    case 4:
        return kurve3;
    case 5:
        return bitteBeiVerlassen;
    case 6:
        return demnaechstAbbiegen;
    case 7:
        return bitteAbbiegen;
    case 8:
        return abbiegen;
    case 9:
        return abbiegen2;
    case 10:
        return bitteBeiVerlassenAbbiegen;
    case 11:
        return bitteBeiVerlassenGeradeausFahren;
    case 13:
        return bitteInDieStrasseAbbiegen;
    case 12:
        return bitteStrasseAbbiegen;
    case 14:
        return inDieStrasseAbbiegen;
    case 15:
        return demnaechstFahren;
    case 16:
        return demnaechstFahren2;
    case 17:
    case 18:
        return bitteFahren;
    case 19:
    case 20:
        return fahren;
    case 21:
    case 22:
        return fahren2;
    case 23:
    case 24:
        return demnaechstFahren2;
    case 25:
    case 26:
        return bitteDerFolgen;
    case 27:
    case 28:
        return derFolgen;
    case 29:
    case 30:
        return derFolgen2;
    case 31:
        return bitteAbfahren;
    case 33:
        return bitteAnDerAusfahrtAbfahren;
    case 34:
        return abfahren;
    case 35:
        return anDerAusfahrtAbfahren;
    case 36:
        return abfahren2;
    case 37:
        return derParallelfahrbahnFolgen;
    case 38:
        return bitteAnDerAusfahrtAbfahren2;
    case 39:
        return anDerAusfahrtAbfahren2;
    case 40:
        return demnaechstWenden;
    case 41:
    case 42:
        return wennMoeglichBitteWenden;
    case 43:
        return wenden;
    case 44:
        return demnaechstWenden;
    case 45:
        return bitteWenden;
    case 46:
        return wenden2;
    case 47:
        return wenden;
    case 48:
        return demnaechstFahren;
    case 49:
        return bitteFahren2;
    case 50:
        return fahren3;
    case 51:
        return fahren4;
    case 56:
        return demnaechstEinKreisverkehr;
    case 57:
        if (s_isRightHandTraffic)
            return bitteDenKreisverkehrAnDerAngezeigtenStrasseVerlassen;
        return bitteDenKreisverkehrAnDerAngezeigtenAusfahrtVerlassen;
    case 58:
        return argumentText;
    case 59:
        return folgtEinKreisverkehr;
    case 52:
        return demnaechstEinKreisverkehr;
    case 53:
        if (s_isRightHandTraffic)
            return bitteDenKreisverkehrAnDerStrasseVerlassen;
        return bitteDenKreisverkehrAnDerAusfahrtVerlassen;
    case 54:
        return argumentText;
    case 55:
        return folgtEinKreisverkehr;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return bitteDenKreisverkehrAnDerStrasseVerlassen;
        return bitteDenKreisverkehrAnDerAusfahrtVerlassen;
    case 62:
        return argumentText;
    case 63:
        return emptyText;
    case 64:
        return demnaechstFahren;
    case 65:
        return bitteFahren2;
    case 66:
        return fahren3;
    case 67:
        return fahren4;
    case 68:
    case 69:
        return demnaechstFahren2;
    case 70:
    case 71:
        return bitteFahren;
    case 72:
    case 73:
        return fahren;
    case 74:
    case 75:
        return fahren2;
    case 76:
        return demnaechstEinPlatz;
    case 77:
    case 78:
        return bitteUeberDenPlatzFahren;
    case 79:
    case 80:
        return ueberDenPlatzFahren;
    case 81:
        return folgtEinPlatz;
    case 82:
        return demnaechstEinKreisverkehr;
    case 83:
    case 84:
        return bitteUeberDenKreisverkehrFahren;
    case 85:
    case 86:
        return ueberDenKreisverkehrFahren;
    case 87:
        return folgtEinKreisverkehr;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return habenSieIhrErreicht;
    case 95:
        return sieHabenIhrErreicht;
    case 96:
        return emptyText;
    case 97:
        return demnaechstDieQuerstrasseIstIhr;
    case 98:
        return dieQuerstrasseIstIhr;
    case 99:
        return dieQuerstrasseIstIhr2;
    case 100:
        return dieQuerstrasseIstIhr2;
    case 101:
        return demnaechstEinKreisverkehr;
    case 102:
        return derKreisverkehrIstIhr;
    case 103:
        return derKreisverkehrIstIhr2;
    case 104:
        return derKreisverkehrIstIhr2;
    case 105:
        return demnaechstEinPlatz;
    case 106:
        return derPlatzIstIhr;
    case 107:
        return derPlatzIstIhr2;
    case 108:
        return derPlatzIstIhr2;
    case 113:
        return demnaechstEineFaehre;
    case 114:
        return faehre;
    case 115:
    case 116:
        return achtungFaehre;
    case 117:
        return demnaechstEineMautstrasse;
    case 118:
        return mautstrasse;
    case 119:
    case 120:
        return achtungMautstrasse;
    case 121:
        return demnaechstEinAutozug;
    case 122:
        return autozug;
    case 123:
    case 124:
        return achtungAutozug;
    case 125:
        return emptyText;
    case 126:
        return zeitabhaengigeVerkehrsfuehrung;
    case 127:
    case 128:
        return achtungZeitabhaengigeVerkehrsfuehrung;
    case 129:
        return punktErreicht;
    case 130:
    case 131:
        return jetzt;
    case 132:
        return bitteRichtungUhr;
    case 133:
        return bitteDieserRichtungWeiterFolgen;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return inKuerzeErreichenSieEinGebietInDemZielfuehrung;
            case 141:
                return erreichenSieEinGebietInDemZielfuehrungDurchFahrempfehlungen;
            case 142:
                return jetztErreichenSieEinGebietInDemZielfuehrungDurch;
            case 143:
                return sieBefindenSichInEinemGebietInDemZielfuehrung;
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
    rgTrace(s_errorTrace, zfsDDSageactionDNichtBehandelt, 974, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *germanSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return dieZielfuehrungIstNichtAktiv;
    case 2:
        return dieRouteWirdBerechnet;
    case 3:
        return dieRouteWirdNeuBerechnet;
    case 4:
        return dieRouteWirdAufgrundAktuellerVerkehrsmeldungenNeuBerechnet;
    case 5:
        return dieRouteWirdAufgrundVonVerkehrsmeldungenNeuBerechnet;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return esKannLosgehen;
    case 10:
        return bitteDerFolgen2;
    case 11:
        return bitteDerWeiterFolgen;
    case 12:
        return bitteDemRichtungspfeilFolgen;
    case 15:
        return germanSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return dasIstInDerNaehe;
    case 19:
        return emptyText;
    case 20:
        return germanSayActionText(94, flags);
    case 13:
        return bitteSehrLangeDerFolgen;
    case 14:
        return bitteDerFolgen3;
    case 21:
        return bitteDerParallelfahrbahnFolgen;
    case 22:
        return derFolgen3;
    case 23:
        return derWeiterFolgen;
    case 24:
        return derWeiterFolgen2;
    case 25:
        return aufDie;
    case 26:
        return aufDie2;
    case 27:
        return undSofortWieder;
    case 28:
        return undSofort;
    case 31:
        return undDanachDemnaechstWieder;
    case 29:
        return undDanachWieder;
    case 32:
        return undDanachDemnaechst;
    case 30:
        return undDanach;
    case 33:
        return inDenTunnel;
    case 34:
        return nichtInDenTunnel;
    case 35:
        return aufDieBruecke;
    case 36:
        return nichtAufDieBruecke;
    case 37:
        return inDasParkhaus;
    case 38:
        return aufDenParkplatz;
    case 39:
        return aufDenRastplatz;
    case 40:
        return aufDieTankstelle;
    case 41:
        return aufDieNebenspur;
    case 42:
        return benutzenSieDieFaehre;
    case 43:
        return achtungMautstrasse;
    case 44:
        return benutzenSieDenAutozug;
    case 45:
        return dasParkhausIstIhr;
    case 46:
        return derParkplatzIstIhr;
    case 47:
        return derRastplatzIstIhr;
    case 48:
        return dannHabenSieIhrErreicht;
    case 49:
        return dannIstIhrInDerNaehe;
    case 50:
        return inDieZielstrasse;
    case 51:
        return achtungZeitabhaengigeVerkehrsfuehrung;
    case 52:
        return achtungFussgaengerzone;
    case 53:
        return achtungDurchfahrtsbeschraenkung;
    case 54:
        return ankunftCa;
    case 55:
        return achtungFaehreAufDerRoute;
    case 56:
        return achtungAutozugAufDerRoute;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return achtungMautstrasseAufDerRoute;
    case 60:
        return achtungAutobahnAufDerRoute;
    case 61:
        return emptyText;
    case 62:
        return achtungDurchfahrtsbeschraenkungAufDerRoute;
    case 63:
        return achtungTunnelAufDerRoute;
    case 64:
        return emptyText;
    case 65:
        return achtungVignetteErforderlichAufDerRoute;
    case 66:
        return achtungJahreszeitlichGesperrteStrasseAufDerRoute;
    case 67:
        return zuDiesemZielKoennenKeineRoutenBerechnetWerden;
    case 68:
        return eineRouteMitAllenGewaehltenEinstellungenKannNichtBerechnet;
    case 69:
        return bitteNavigationsCdEinlegen;
    case 70:
        return germanSayActionText(143, flags);
    case 71:
        return dasZielIst;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsDDSysactionDNichtBehandelt, 1193, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
