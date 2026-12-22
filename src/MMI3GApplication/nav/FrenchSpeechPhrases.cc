/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_09475ab8");
extern const char vouSapprochezDUnVirage[] __asm__("s_09475aec");
extern const char virage[] __asm__("s_09475b08");
extern const char maintenantVirage[] __asm__("s_09475b14");
extern const char unVirage[] __asm__("s_09475b28");
extern const char lorsqueVouSortezVeuillez[] __asm__("s_09475b34");
extern const char preparezVouAa[] __asm__("s_09475b54");
extern const char veuillez[] __asm__("s_09475b68");
extern const char maintenant[] __asm__("s_09475b78");
extern const char argumentText[] __asm__("s_09475b88");
extern const char lorsqueVouSortezVeuillezContinuer[] __asm__("s_09475b90");
extern const char laRue[] __asm__("s_09475bb8");
extern const char laRue2[] __asm__("s_09475bc4");
extern const char laRue3[] __asm__("s_09475bd0");
extern const char preparezVouAaSerrez[] __asm__("s_09475bdc");
extern const char preparezVouAaContinuer[] __asm__("s_09475bf8");
extern const char veuillezSerrez[] __asm__("s_09475c14");
extern const char veuillezContinuer[] __asm__("s_09475c28");
extern const char maintenantSerrez[] __asm__("s_09475c40");
extern const char maintenantContinuer[] __asm__("s_09475c54");
extern const char serrez[] __asm__("s_09475c6c");
extern const char continuer[] __asm__("s_09475c78");
extern const char preparezVouAaSuivreLaRoute[] __asm__("s_09475c84");
extern const char preparezVouAaContinuer2[] __asm__("s_09475ca8");
extern const char veuillezSuivreCetteRoute[] __asm__("s_09475cc4");
extern const char veuillezContinuerSurCetteRoutep[] __asm__("s_09475ce4");
extern const char maintenantSuivezCetteRoute[] __asm__("s_09475d0c");
extern const char maintenantContinuerSurCetteRoutep[] __asm__("s_09475d2c");
extern const char suivezCetteRoute[] __asm__("s_09475d54");
extern const char continuerSurCetteRoutep[] __asm__("s_09475d6c");
extern const char laSortie[] __asm__("s_09475d88");
extern const char laSortie2[] __asm__("s_09475d98");
extern const char maintenantLaSortie[] __asm__("s_09475da4");
extern const char laSortie3[] __asm__("s_09475dbc");
extern const char laSortie4[] __asm__("s_09475dcc");
extern const char suivezLaVoieParallelle[] __asm__("s_09475ddc");
extern const char laSortie5[] __asm__("s_09475df8");
extern const char laSortie6[] __asm__("s_09475e08");
extern const char preparezVouAaFaireDemiTour[] __asm__("s_09475e18");
extern const char siPossibleFaitesDemiTour[] __asm__("s_09475e3c");
extern const char faitesDemiTour[] __asm__("s_09475e5c");
extern const char veuillezFaireDemiTour[] __asm__("s_09475e70");
extern const char maintenantFaitesDemiTour[] __asm__("s_09475e8c");
extern const char quittezLeRondPointParLaRue[] __asm__("s_09475ea8");
extern const char quittezLeRondPointParLaSortie[] __asm__("s_09475ecc");
extern const char maintenant2[] __asm__("s_09475ef0");
extern const char vouSapprochezDUnRondPoint[] __asm__("s_09475f00");
extern const char vouSArrivezAaUnRondPoint[] __asm__("s_09475f20");
extern const char quittezLeRondPointApresTour[] __asm__("s_09475f44");
extern const char maintenantQuittezLeRondPointApresTour[] __asm__("s_09475f68");
extern const char vouSapprochezDUnePlacep[] __asm__("s_09475f98");
extern const char surLaPlace[] __asm__("s_09475fb4");
extern const char surLaPlaceContinuer[] __asm__("s_09475fc4");
extern const char maintenantSurLaPlace[] __asm__("s_09475fdc");
extern const char maintenantSurLaPlaceContinuer[] __asm__("s_09475ff8");
extern const char vouSArrivezAaUnePlacep[] __asm__("s_0947601c");
extern const char vouSavezAtteint[] __asm__("s_0947603c");
extern const char vouSavezAtteint2[] __asm__("s_09476050");
extern const char vouSapprochezDeLaRueTransversaleQuiEst[] __asm__("s_09476064");
extern const char laRueTransversaleEst[] __asm__("s_09476098");
extern const char laRueTransversaleEst2[] __asm__("s_094760b4");
extern const char laRueTransversaleEst3[] __asm__("s_094760d0");
extern const char vouSapprochezDuRondPointQuiEst[] __asm__("s_094760ec");
extern const char leRondPointEst[] __asm__("s_09476118");
extern const char leRondPointEst2[] __asm__("s_0947612c");
extern const char leRondPointEst3[] __asm__("s_09476140");
extern const char vouSapprochezDeLaPlaceQuiEst[] __asm__("s_09476154");
extern const char laPlaceEst[] __asm__("s_0947617c");
extern const char laPlaceEst2[] __asm__("s_0947618c");
extern const char laPlaceEst3[] __asm__("s_0947619c");
extern const char vouSapprochezDUneRouteAaPeage[] __asm__("s_094761ac");
extern const char routeAaPeage[] __asm__("s_094761d4");
extern const char attentionRouteAaPeage[] __asm__("s_094761e8");
extern const char vouSapprochezDUnFerry[] __asm__("s_09476204");
extern const char ferry[] __asm__("s_09476220");
extern const char attentionFerry[] __asm__("s_09476228");
extern const char vouSapprochezDUnTrain[] __asm__("s_0947623c");
extern const char train[] __asm__("s_09476258");
extern const char attentionTrain[] __asm__("s_09476260");
extern const char trafficChangeant[] __asm__("s_09476274");
extern const char attentionTrafficChangeant[] __asm__("s_09476288");
extern const char arriveeAuPoint[] __asm__("s_094762a8");
extern const char maintenant3[] __asm__("s_094762bc");
extern const char veuillezPrendreDirecTionHeuresp[] __asm__("s_094762cc");
extern const char veuillezSuivreCetteDirecTionp[] __asm__("s_094762f4");
extern const char vouSapprochezDUnSecteurSansGuidageParL[] __asm__("s_09476318");
extern const char vouSArrivezDansSUnSecteurSansGuidage[] __asm__("s_09476378");
extern const char maintenantVouSArrivezDansSUnSecteurSans[] __asm__("s_094763dc");
extern const char vouSEtesDansSUnSecteurSansGuidage[] __asm__("s_09476448");
extern const char zfsFDSageactionDNichtBehandelt[] __asm__("s_094764a8");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_094764d4");
extern const char laNavigaTionNEstPasActive[] __asm__("s_094764f4");
extern const char lItineraireVaEtreMisAuPointp[] __asm__("s_09476518");
extern const char lItineraireVaEtreReMisAuPointp[] __asm__("s_0947653c");
extern const char suiteALInformationRoutiereLItineraireVaEtre[] __asm__("s_09476564");
extern const char demarrer[] __asm__("s_094765b0");
extern const char veuillezSuivre[] __asm__("s_094765bc");
extern const char veuillezContinuerAaSuivre[] __asm__("s_094765d0");
extern const char veuillezSuivreLaFlecheDeDirecTionp[] __asm__("s_094765f0");
extern const char estDansLesSEnvironEnviron[] __asm__("s_0947661c");
extern const char veuillezSuivreUnCertainTemps[] __asm__("s_09476640");
extern const char veuillezSuivre2[] __asm__("s_09476664");
extern const char veuillezSuivreLaVoieParallelle[] __asm__("s_09476678");
extern const char etSuivez[] __asm__("s_0947669c");
extern const char etContinuerAaSuivre[] __asm__("s_094766ac");
extern const char etContinuerAaSuivre2[] __asm__("s_094766c8");
extern const char sur[] __asm__("s_094766e4");
extern const char sur2[] __asm__("s_094766ec");
extern const char et[] __asm__("s_094766f4");
extern const char etApres[] __asm__("s_094766f8");
extern const char etApresEncore[] __asm__("s_09476704");
extern const char sousLeTunnel[] __asm__("s_09476714");
extern const char nePrenezPasLeTunnel[] __asm__("s_09476724");
extern const char surLePont[] __asm__("s_09476740");
extern const char nePrenezPasLePont[] __asm__("s_0947674c");
extern const char dansLeParkingCouvert[] __asm__("s_09476768");
extern const char surLeParkingOuvert[] __asm__("s_09476780");
extern const char surLAireDeRepos[] __asm__("s_09476798");
extern const char surLaStationServ[] __asm__("s_094767ac");
extern const char surLaVoieLaterale[] __asm__("s_094767c0");
extern const char utilisezLeFerry[] __asm__("s_094767d8");
extern const char attentionRouteAaPeage2[] __asm__("s_094767ec");
extern const char utilisezLeTrain[] __asm__("s_0947680c");
extern const char leParkingCouvertEst[] __asm__("s_09476820");
extern const char leParkingOuvertEst[] __asm__("s_09476838");
extern const char lAireDeReposEst[] __asm__("s_09476850");
extern const char vers[] __asm__("s_09476868");
extern const char vouSapprochezDe[] __asm__("s_09476870");
extern const char dansLaRueDeLaDestinaTionp[] __asm__("s_09476884");
extern const char attentionZonePietonne[] __asm__("s_094768a8");
extern const char attentionPassageRest[] __asm__("s_094768c4");
extern const char heureDArriveeEnviron[] __asm__("s_094768dc");
extern const char attentionFerrySurLaRoutep[] __asm__("s_094768f8");
extern const char attentionTrainSurLaRoutep[] __asm__("s_09476918");
extern const char attentionRouteAaPeageSurLaRoutep[] __asm__("s_09476938");
extern const char attentionPassageRestSurLaRoutep[] __asm__("s_09476964");
extern const char attentionVignetteRequiseSurLaRoutep[] __asm__("s_0947698c");
extern const char attentionRouteAaFermetureSaisonniereSurLaRoutep[] __asm__("s_094769b8");
extern const char misAuPointDItineraireImpossibleVersCetteDestina[] __asm__("s_094769f4");
extern const char misAuPointDItineraireImpossibleAvecTousLes[] __asm__("s_09476a34");
extern const char veuillezIntroduirLeCdDeNavcd[] __asm__("s_09476a7c");
extern const char laDestinaTionEst[] __asm__("s_09476aa4");
extern const char zfsFDSysactionDNichtBehandelt[] __asm__("s_09476abc");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_09476ae8");

const char *frenchSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082dff48");
const char *frenchSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082e0564");

const char *frenchSayActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return vouSapprochezDUnVirage;
    case 2:
        return virage;
    case 3:
        return maintenantVirage;
    case 4:
        return unVirage;
    case 5:
        return lorsqueVouSortezVeuillez;
    case 6:
        return preparezVouAa;
    case 7:
        return veuillez;
    case 8:
        return maintenant;
    case 9:
        return argumentText;
    case 10:
        return lorsqueVouSortezVeuillez;
    case 11:
        return lorsqueVouSortezVeuillezContinuer;
    case 12:
        return laRue;
    case 13:
        return laRue2;
    case 14:
        return laRue3;
    case 15:
        return preparezVouAaSerrez;
    case 16:
        return preparezVouAaContinuer;
    case 17:
        return veuillezSerrez;
    case 18:
        return veuillezContinuer;
    case 19:
        return maintenantSerrez;
    case 20:
        return maintenantContinuer;
    case 21:
        return serrez;
    case 22:
        return continuer;
    case 23:
        return preparezVouAaSuivreLaRoute;
    case 24:
        return preparezVouAaContinuer2;
    case 25:
        return veuillezSuivreCetteRoute;
    case 26:
        return veuillezContinuerSurCetteRoutep;
    case 27:
        return maintenantSuivezCetteRoute;
    case 28:
        return maintenantContinuerSurCetteRoutep;
    case 29:
        return suivezCetteRoute;
    case 30:
        return continuerSurCetteRoutep;
    case 31:
        return laSortie;
    case 33:
        return laSortie2;
    case 34:
        return maintenantLaSortie;
    case 35:
        return laSortie3;
    case 36:
        return laSortie4;
    case 37:
        return suivezLaVoieParallelle;
    case 38:
        return laSortie5;
    case 39:
        return laSortie6;
    case 40:
        return preparezVouAaFaireDemiTour;
    case 41:
    case 42:
        return siPossibleFaitesDemiTour;
    case 43:
        return faitesDemiTour;
    case 44:
        return preparezVouAaFaireDemiTour;
    case 45:
        return veuillezFaireDemiTour;
    case 46:
        return maintenantFaitesDemiTour;
    case 47:
        return faitesDemiTour;
    case 48:
        return preparezVouAaSerrez;
    case 49:
        return veuillezSerrez;
    case 50:
        return maintenantSerrez;
    case 51:
        return serrez;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return quittezLeRondPointParLaRue;
        return quittezLeRondPointParLaSortie;
    case 62:
        return maintenant2;
    case 63:
        return emptyText;
    case 52:
        return vouSapprochezDUnRondPoint;
    case 53:
        if (s_isRightHandTraffic)
            return quittezLeRondPointParLaRue;
        return quittezLeRondPointParLaSortie;
    case 54:
        return maintenant2;
    case 55:
        return vouSArrivezAaUnRondPoint;
    case 82:
        return vouSapprochezDUnRondPoint;
    case 83:
    case 84:
        return quittezLeRondPointApresTour;
    case 85:
    case 86:
        return maintenantQuittezLeRondPointApresTour;
    case 87:
        return vouSArrivezAaUnRondPoint;
    case 76:
        return vouSapprochezDUnePlacep;
    case 77:
        return surLaPlace;
    case 78:
        return surLaPlaceContinuer;
    case 79:
        return maintenantSurLaPlace;
    case 80:
        return maintenantSurLaPlaceContinuer;
    case 81:
        return vouSArrivezAaUnePlacep;
    case 64:
        return preparezVouAaSerrez;
    case 65:
        return veuillezSerrez;
    case 66:
        return maintenantSerrez;
    case 67:
        return serrez;
    case 68:
        return preparezVouAaSerrez;
    case 69:
        return preparezVouAaContinuer;
    case 70:
        return veuillezSerrez;
    case 71:
        return veuillezContinuer;
    case 72:
        return maintenantSerrez;
    case 73:
        return maintenantContinuer;
    case 74:
        return serrez;
    case 75:
        return continuer;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return vouSavezAtteint;
    case 95:
        return vouSavezAtteint2;
    case 96:
        return emptyText;
    case 97:
        return vouSapprochezDeLaRueTransversaleQuiEst;
    case 98:
        return laRueTransversaleEst;
    case 99:
        return laRueTransversaleEst2;
    case 100:
        return laRueTransversaleEst3;
    case 101:
        return vouSapprochezDuRondPointQuiEst;
    case 102:
        return leRondPointEst;
    case 103:
        return leRondPointEst2;
    case 104:
        return leRondPointEst3;
    case 105:
        return vouSapprochezDeLaPlaceQuiEst;
    case 106:
        return laPlaceEst;
    case 107:
        return laPlaceEst2;
    case 108:
        return laPlaceEst3;
    case 117:
        return vouSapprochezDUneRouteAaPeage;
    case 118:
        return routeAaPeage;
    case 119:
    case 120:
        return attentionRouteAaPeage;
    case 113:
        return vouSapprochezDUnFerry;
    case 114:
        return ferry;
    case 115:
    case 116:
        return attentionFerry;
    case 121:
        return vouSapprochezDUnTrain;
    case 122:
        return train;
    case 123:
    case 124:
        return attentionTrain;
    case 125:
        return emptyText;
    case 126:
        return trafficChangeant;
    case 127:
    case 128:
        return attentionTrafficChangeant;
    case 129:
        return arriveeAuPoint;
    case 130:
    case 131:
        return maintenant3;
    case 132:
        return veuillezPrendreDirecTionHeuresp;
    case 133:
        return veuillezSuivreCetteDirecTionp;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return vouSapprochezDUnSecteurSansGuidageParL;
            case 141:
                return vouSArrivezDansSUnSecteurSansGuidage;
            case 142:
                return maintenantVouSArrivezDansSUnSecteurSans;
            case 143:
                return vouSEtesDansSUnSecteurSansGuidage;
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
    rgTrace(s_errorTrace, zfsFDSageactionDNichtBehandelt, 904, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *frenchSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return laNavigaTionNEstPasActive;
    case 2:
        return lItineraireVaEtreMisAuPointp;
    case 3:
        return lItineraireVaEtreReMisAuPointp;
    case 4:
    case 5:
        return suiteALInformationRoutiereLItineraireVaEtre;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return demarrer;
    case 10:
        return veuillezSuivre;
    case 11:
        return veuillezContinuerAaSuivre;
    case 12:
        return veuillezSuivreLaFlecheDeDirecTionp;
    case 15:
        return frenchSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return estDansLesSEnvironEnviron;
    case 19:
        return emptyText;
    case 20:
        return frenchSayActionText(94, flags);
    case 13:
        return veuillezSuivreUnCertainTemps;
    case 14:
        return veuillezSuivre2;
    case 21:
        return veuillezSuivreLaVoieParallelle;
    case 22:
        return etSuivez;
    case 23:
        return etContinuerAaSuivre;
    case 24:
        return etContinuerAaSuivre2;
    case 25:
        return sur;
    case 26:
        return sur2;
    case 28:
        *flags |= 1;
        return et;
    case 27:
        *flags |= 3;
        return et;
    case 30:
    case 32:
        return etApres;
    case 29:
    case 31:
        return etApresEncore;
    case 33:
        return sousLeTunnel;
    case 34:
        return nePrenezPasLeTunnel;
    case 35:
        return surLePont;
    case 36:
        return nePrenezPasLePont;
    case 37:
        return dansLeParkingCouvert;
    case 38:
        return surLeParkingOuvert;
    case 39:
        return surLAireDeRepos;
    case 40:
        return surLaStationServ;
    case 41:
        return surLaVoieLaterale;
    case 42:
        return utilisezLeFerry;
    case 43:
        return attentionRouteAaPeage2;
    case 44:
        return utilisezLeTrain;
    case 45:
        return leParkingCouvertEst;
    case 46:
        return leParkingOuvertEst;
    case 47:
        return lAireDeReposEst;
    case 48:
        return vers;
    case 49:
        return vouSapprochezDe;
    case 50:
        return dansLaRueDeLaDestinaTionp;
    case 51:
        return attentionTrafficChangeant;
    case 52:
        return attentionZonePietonne;
    case 53:
        return attentionPassageRest;
    case 54:
        return heureDArriveeEnviron;
    case 55:
        return attentionFerrySurLaRoutep;
    case 56:
        return attentionTrainSurLaRoutep;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return attentionRouteAaPeageSurLaRoutep;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return attentionPassageRestSurLaRoutep;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return attentionVignetteRequiseSurLaRoutep;
    case 66:
        return attentionRouteAaFermetureSaisonniereSurLaRoutep;
    case 67:
        return misAuPointDItineraireImpossibleVersCetteDestina;
    case 68:
        return misAuPointDItineraireImpossibleAvecTousLes;
    case 69:
        return veuillezIntroduirLeCdDeNavcd;
    case 70:
        return frenchSayActionText(143, flags);
    case 71:
        return laDestinaTionEst;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsFDSysactionDNichtBehandelt, 1123, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
