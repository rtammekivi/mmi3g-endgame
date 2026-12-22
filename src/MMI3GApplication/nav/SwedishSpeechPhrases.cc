/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_0946ef30");
extern const char snartEnnKurva[] __asm__("s_0946ef68");
extern const char ennKurva[] __asm__("s_0946ef78");
extern const char nuEnnKurva[] __asm__("s_0946ef84");
extern const char ennKurva2[] __asm__("s_0946ef94");
extern const char taAvNaerDuKoerUt[] __asm__("s_0946efa4");
extern const char taaSnartAv[] __asm__("s_0946efbc");
extern const char varGodTaAv[] __asm__("s_0946efcc");
extern const char nu[] __asm__("s_0946efe0");
extern const char argumentText[] __asm__("s_0946efe8");
extern const char koerNaerDuKoerUt[] __asm__("s_0946eff0");
extern const char varGodTaAvGatan[] __asm__("s_0946f008");
extern const char varGodTaAvGatan2[] __asm__("s_0946f020");
extern const char gatan[] __asm__("s_0946f038");
extern const char koerSnart[] __asm__("s_0946f044");
extern const char varGodKoer[] __asm__("s_0946f050");
extern const char nu2[] __asm__("s_0946f060");
extern const char koer[] __asm__("s_0946f064");
extern const char varGodFoelj[] __asm__("s_0946f070");
extern const char foeljNup[] __asm__("s_0946f084");
extern const char foelj[] __asm__("s_0946f090");
extern const char varGodKoerAv[] __asm__("s_0946f09c");
extern const char varGodKoerAvVidAvFartenp[] __asm__("s_0946f0b0");
extern const char nuKoerAv[] __asm__("s_0946f0d0");
extern const char koerAvVidAvFartenp[] __asm__("s_0946f0dc");
extern const char koerAv[] __asm__("s_0946f0f8");
extern const char foeljFilenParallell[] __asm__("s_0946f104");
extern const char varGodKoerAvVidAvFart[] __asm__("s_0946f11c");
extern const char koerAvVidAvFart[] __asm__("s_0946f13c");
extern const char koerSnart2[] __asm__("s_0946f154");
extern const char varGodKoer2[] __asm__("s_0946f160");
extern const char nuKoer[] __asm__("s_0946f170");
extern const char koer2[] __asm__("s_0946f17c");
extern const char nuKoer2[] __asm__("s_0946f188");
extern const char snartp[] __asm__("s_0946f194");
extern const char omMoejligt[] __asm__("s_0946f19c");
extern const char argumentText2[] __asm__("s_0946f1ac");
extern const char varGod[] __asm__("s_0946f1b4");
extern const char nup[] __asm__("s_0946f1c0");
extern const char varGodKoerUtFranRondellenVidVaegenp[] __asm__("s_0946f1c8");
extern const char varGodKoerUtFranRondellenVidAvFartenp[] __asm__("s_0946f1f4");
extern const char nu3[] __asm__("s_0946f224");
extern const char snartEnnRondell[] __asm__("s_0946f228");
extern const char kommerEnnRondell[] __asm__("s_0946f23c");
extern const char varGodKoerUtFranRondellenEfterEttVarv[] __asm__("s_0946f254");
extern const char koerUtFranRondellenEfterEttVarvNup[] __asm__("s_0946f284");
extern const char snartEnnPlats[] __asm__("s_0946f2b0");
extern const char varGodKoerPaPlatsen[] __asm__("s_0946f2c0");
extern const char varGodKoerOeverPlatsen[] __asm__("s_0946f2dc");
extern const char koerPaPlatsenNup[] __asm__("s_0946f2f8");
extern const char koerOeverPlatsenNup[] __asm__("s_0946f310");
extern const char kommerEnnPlats[] __asm__("s_0946f328");
extern const char har[] __asm__("s_0946f33c");
extern const char nuHar[] __asm__("s_0946f344");
extern const char snartTvaerGatanSnartAer[] __asm__("s_0946f350");
extern const char tvaerGatanAer[] __asm__("s_0946f370");
extern const char tvaerGatanAer2[] __asm__("s_0946f384");
extern const char tvaerGatanEfterDetAer[] __asm__("s_0946f398");
extern const char rondellenAer[] __asm__("s_0946f3b8");
extern const char rondellenAer2[] __asm__("s_0946f3c8");
extern const char rondellenEfterDetAer[] __asm__("s_0946f3d8");
extern const char platsenAer[] __asm__("s_0946f3f4");
extern const char platsenAer2[] __asm__("s_0946f404");
extern const char platsenEfterDetAer[] __asm__("s_0946f414");
extern const char snartEnnFaerja[] __asm__("s_0946f42c");
extern const char faerja[] __asm__("s_0946f440");
extern const char varningFaerja[] __asm__("s_0946f44c");
extern const char snartEnnAvgiftsVaeg[] __asm__("s_0946f45c");
extern const char avgiftsVaeg[] __asm__("s_0946f474");
extern const char varningAvgiftsVaeg[] __asm__("s_0946f484");
extern const char snartEttBilTag[] __asm__("s_0946f49c");
extern const char bilTag[] __asm__("s_0946f4b0");
extern const char varningBilTag[] __asm__("s_0946f4bc");
extern const char tidsregleradTrafik[] __asm__("s_0946f4d0");
extern const char varningTidsregleradTrafik[] __asm__("s_0946f4e8");
extern const char snartKommerDuTillEttOmradeDaerNavigeringshjaelpIi[] __asm__("s_0946f508");
extern const char kommerDuTillEttOmradeDaerNavigeringshjaelpIiForm[] __asm__("s_0946f564");
extern const char nuKommerDuTillEttOmradeDaerNavigeringshjaelpIi[] __asm__("s_0946f5bc");
extern const char duBefinnerDigIiEttOmradeDaerNavigeringshjaelpIi[] __asm__("s_0946f614");
extern const char zfsSDSageactionDNichtBehandelt[] __asm__("s_0946f66c");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_0946f698");
extern const char navigationEnAerInteAktiv[] __asm__("s_0946f6b8");
extern const char routenBeraeKnasp[] __asm__("s_0946f6d8");
extern const char routenBeraeKnasPaNytt[] __asm__("s_0946f6f0");
extern const char routenBeraeKnasPaNyttPaGrundAvAk[] __asm__("s_0946f70c");
extern const char routenBeraeKnasPaNyttPaGrundAvTrafik[] __asm__("s_0946f758");
extern const char faerdenKanB[] __asm__("s_0946f798");
extern const char varGodFoelj2[] __asm__("s_0946f7a8");
extern const char varGodFoeljTillSVidare[] __asm__("s_0946f7b8");
extern const char varGodFoeljPilen[] __asm__("s_0946f7d8");
extern const char aerIiNaerheten[] __asm__("s_0946f7ec");
extern const char varGodFoeljEttBraTag[] __asm__("s_0946f800");
extern const char varGodFoelj3[] __asm__("s_0946f81c");
extern const char varGodFoeljFilenParallell[] __asm__("s_0946f82c");
extern const char ochFoelj[] __asm__("s_0946f84c");
extern const char ochFortsaettAttFoelja[] __asm__("s_0946f85c");
extern const char inPa[] __asm__("s_0946f878");
extern const char inPa2[] __asm__("s_0946f884");
extern const char inIiTunneln[] __asm__("s_0946f890");
extern const char inteInIiTunneln[] __asm__("s_0946f8a4");
extern const char upPaBron[] __asm__("s_0946f8c0");
extern const char inteUpPaBron[] __asm__("s_0946f8d0");
extern const char inIiParkeringsHuset[] __asm__("s_0946f8e8");
extern const char inPaParkeringsPlatsen[] __asm__("s_0946f904");
extern const char inPaRastPlatsen[] __asm__("s_0946f924");
extern const char tillBensinmacken[] __asm__("s_0946f93c");
extern const char inPaFilenParallell[] __asm__("s_0946f950");
extern const char taaFaerjan[] __asm__("s_0946f96c");
extern const char varningAvgiftsVaeg2[] __asm__("s_0946f978");
extern const char taaBilTaget[] __asm__("s_0946f99c");
extern const char parkeringsHusetAer[] __asm__("s_0946f9ac");
extern const char parkeringsPlatsenAer[] __asm__("s_0946f9c4");
extern const char rastPlatsenAer[] __asm__("s_0946f9dc");
extern const char daHar[] __asm__("s_0946f9f0");
extern const char daAerIiNaerheten[] __asm__("s_0946fa00");
extern const char inPaGatanFoerMaletp[] __asm__("s_0946fa1c");
extern const char varningTidsreglerad[] __asm__("s_0946fa38");
extern const char varningGagata[] __asm__("s_0946fa50");
extern const char varningBegraensadGeNomFartp[] __asm__("s_0946fa60");
extern const char ankomsttidCirkaKlockan[] __asm__("s_0946fa84");
extern const char varningFaerjaPaRouten[] __asm__("s_0946faa0");
extern const char varningBilTagPaRouten[] __asm__("s_0946fabc");
extern const char varningAvgiftsVaegPaRouten[] __asm__("s_0946fad8");
extern const char varningBegraensadGeNomFartPaRouten[] __asm__("s_0946fafc");
extern const char varningVignetteKraevsPaRouten[] __asm__("s_0946fb28");
extern const char detGarInteAttBeraeKnaNagraRouterTill[] __asm__("s_0946fb4c");
extern const char detGarInteAttBeraeKnaEnnRouteMed[] __asm__("s_0946fb8c");
extern const char varGodLaeggIiNavigationSNavcd[] __asm__("s_0946fbd8");
extern const char zfsSDSysactionDNichtBehandelt[] __asm__("s_0946fc04");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_0946fc30");

const char *swedishSayActionText(int form, unsigned int action, unsigned short *flags) __asm__("FUN_082d8340");
const char *swedishSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082d88d8");

const char *swedishSayActionText(int form, unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return snartEnnKurva;
    case 2:
        return ennKurva;
    case 3:
        return nuEnnKurva;
    case 4:
        return ennKurva2;
    case 5:
        return taAvNaerDuKoerUt;
    case 6:
        return taaSnartAv;
    case 7:
        return varGodTaAv;
    case 8:
        return nu;
    case 9:
        return argumentText;
    case 10:
        return taAvNaerDuKoerUt;
    case 11:
        return koerNaerDuKoerUt;
    case 12:
        return varGodTaAvGatan;
    case 13:
        return varGodTaAvGatan2;
    case 14:
        return gatan;
    case 15:
    case 16:
        return koerSnart;
    case 17:
    case 18:
        return varGodKoer;
    case 19:
    case 20:
        return nu2;
    case 21:
    case 22:
        return koer;
    case 23:
    case 24:
        return koerSnart;
    case 25:
    case 26:
        return varGodFoelj;
    case 27:
    case 28:
        return foeljNup;
    case 29:
    case 30:
        return foelj;
    case 31:
        return varGodKoerAv;
    case 33:
        return varGodKoerAvVidAvFartenp;
    case 34:
        return nuKoerAv;
    case 35:
        return koerAvVidAvFartenp;
    case 36:
        return koerAv;
    case 37:
        return foeljFilenParallell;
    case 38:
        return varGodKoerAvVidAvFart;
    case 39:
        return koerAvVidAvFart;
    case 48:
        return koerSnart2;
    case 49:
        return varGodKoer2;
    case 50:
        return nuKoer;
    case 51:
        return koer2;
    case 64:
        return koerSnart2;
    case 65:
        return varGodKoer2;
    case 66:
        return nuKoer;
    case 67:
        return koer2;
    case 68:
    case 69:
        return koerSnart;
    case 70:
    case 71:
        return varGodKoer;
    case 72:
    case 73:
        return nuKoer2;
    case 74:
    case 75:
        return koer;
    case 40:
        return snartp;
    case 41:
    case 42:
        return omMoejligt;
    case 43:
        return argumentText2;
    case 44:
        return snartp;
    case 45:
        return varGod;
    case 46:
        return nup;
    case 47:
        return argumentText2;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return varGodKoerUtFranRondellenVidVaegenp;
        return varGodKoerUtFranRondellenVidAvFartenp;
    case 62:
        return nu3;
    case 63:
        return emptyText;
    case 52:
        return snartEnnRondell;
    case 53:
        if (s_isRightHandTraffic)
            return varGodKoerUtFranRondellenVidVaegenp;
        return varGodKoerUtFranRondellenVidAvFartenp;
    case 54:
        return nu3;
    case 55:
        return kommerEnnRondell;
    case 82:
        return snartEnnRondell;
    case 83:
    case 84:
        return varGodKoerUtFranRondellenEfterEttVarv;
    case 85:
    case 86:
        return koerUtFranRondellenEfterEttVarvNup;
    case 87:
        return kommerEnnRondell;
    case 76:
        return snartEnnPlats;
    case 77:
        return varGodKoerPaPlatsen;
    case 78:
        return varGodKoerOeverPlatsen;
    case 79:
        return koerPaPlatsenNup;
    case 80:
        return koerOeverPlatsenNup;
    case 81:
        return kommerEnnPlats;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return har;
    case 95:
        return nuHar;
    case 96:
        return emptyText;
    case 97:
        return snartTvaerGatanSnartAer;
    case 98:
        return tvaerGatanAer;
    case 99:
        return tvaerGatanAer2;
    case 100:
        return tvaerGatanEfterDetAer;
    case 101:
        return snartEnnRondell;
    case 102:
        return rondellenAer;
    case 103:
        return rondellenAer2;
    case 104:
        return rondellenEfterDetAer;
    case 105:
        return snartEnnPlats;
    case 106:
        return platsenAer;
    case 107:
        return platsenAer2;
    case 108:
        return platsenEfterDetAer;
    case 113:
        return snartEnnFaerja;
    case 114:
        return faerja;
    case 115:
    case 116:
        return varningFaerja;
    case 117:
        return snartEnnAvgiftsVaeg;
    case 118:
        return avgiftsVaeg;
    case 119:
    case 120:
        return varningAvgiftsVaeg;
    case 121:
        return snartEttBilTag;
    case 122:
        return bilTag;
    case 123:
    case 124:
        return varningBilTag;
    case 125:
        return emptyText;
    case 126:
        return tidsregleradTrafik;
    case 127:
    case 128:
        return varningTidsregleradTrafik;
    case 129:
    case 130:
    case 131:
    case 132:
    case 133:
        return emptyText;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return snartKommerDuTillEttOmradeDaerNavigeringshjaelpIi;
            case 141:
                return kommerDuTillEttOmradeDaerNavigeringshjaelpIiForm;
            case 142:
                return nuKommerDuTillEttOmradeDaerNavigeringshjaelpIi;
            case 143:
                return duBefinnerDigIiEttOmradeDaerNavigeringshjaelpIi;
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
    rgTrace(s_errorTrace, zfsSDSageactionDNichtBehandelt, 907, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *swedishSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return navigationEnAerInteAktiv;
    case 2:
        return routenBeraeKnasp;
    case 3:
        return routenBeraeKnasPaNytt;
    case 4:
        return routenBeraeKnasPaNyttPaGrundAvAk;
    case 5:
        return routenBeraeKnasPaNyttPaGrundAvTrafik;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return faerdenKanB;
    case 10:
        return varGodFoelj2;
    case 11:
        return varGodFoeljTillSVidare;
    case 12:
        return varGodFoeljPilen;
    case 15:
        return swedishSayActionText(1, 95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return aerIiNaerheten;
    case 19:
        return emptyText;
    case 20:
        return swedishSayActionText(1, 94, flags);
    case 13:
        return varGodFoeljEttBraTag;
    case 14:
        return varGodFoelj3;
    case 21:
        return varGodFoeljFilenParallell;
    case 22:
        return ochFoelj;
    case 23:
        return ochFortsaettAttFoelja;
    case 24:
        return ochFortsaettAttFoelja;
    case 25:
        return inPa;
    case 26:
        return inPa2;
    case 27:
        *flags |= 13;
        return emptyText;
    case 28:
        *flags |= 12;
        return emptyText;
    case 29:
    case 31:
        *flags |= 11;
        return emptyText;
    case 30:
    case 32:
        *flags |= 10;
        return emptyText;
    case 33:
        return inIiTunneln;
    case 34:
        return inteInIiTunneln;
    case 35:
        return upPaBron;
    case 36:
        return inteUpPaBron;
    case 37:
        return inIiParkeringsHuset;
    case 38:
        return inPaParkeringsPlatsen;
    case 39:
        return inPaRastPlatsen;
    case 40:
        return tillBensinmacken;
    case 41:
        return inPaFilenParallell;
    case 42:
        return taaFaerjan;
    case 43:
        return varningAvgiftsVaeg2;
    case 44:
        return taaBilTaget;
    case 45:
        return parkeringsHusetAer;
    case 46:
        return parkeringsPlatsenAer;
    case 47:
        return rastPlatsenAer;
    case 48:
        return daHar;
    case 49:
        return daAerIiNaerheten;
    case 50:
        return inPaGatanFoerMaletp;
    case 51:
        return varningTidsreglerad;
    case 52:
        return varningGagata;
    case 53:
        return varningBegraensadGeNomFartp;
    case 54:
        return ankomsttidCirkaKlockan;
    case 55:
        return varningFaerjaPaRouten;
    case 56:
        return varningBilTagPaRouten;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return varningAvgiftsVaegPaRouten;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return varningBegraensadGeNomFartPaRouten;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return varningVignetteKraevsPaRouten;
    case 66:
        return emptyText;
    case 67:
        return detGarInteAttBeraeKnaNagraRouterTill;
    case 68:
        return detGarInteAttBeraeKnaEnnRouteMed;
    case 69:
        return varGodLaeggIiNavigationSNavcd;
    case 70:
        return swedishSayActionText(1, 143, flags);
    case 71:
        return emptyText;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsSDSysactionDNichtBehandelt, 1134, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
