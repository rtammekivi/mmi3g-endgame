/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_09472d58");
extern const char prossimamenteCurva[] __asm__("s_09472d88");
extern const char pregoCurva[] __asm__("s_09472da0");
extern const char adessoCurva[] __asm__("s_09472db0");
extern const char curva[] __asm__("s_09472dc0");
extern const char pregoAlLUscita[] __asm__("s_09472dc8");
extern const char prossimamente[] __asm__("s_09472ddc");
extern const char prego[] __asm__("s_09472dec");
extern const char adesso[] __asm__("s_09472df8");
extern const char argumentText[] __asm__("s_09472e04");
extern const char pregoAlLUscita2[] __asm__("s_09472e08");
extern const char pregoAlLUscita3[] __asm__("s_09472e20");
extern const char pregoAllaStrada[] __asm__("s_09472e34");
extern const char pregoAllaStrada2[] __asm__("s_09472e4c");
extern const char allaStrada[] __asm__("s_09472e64");
extern const char prossimamente2[] __asm__("s_09472e74");
extern const char prossimamente3[] __asm__("s_09472e84");
extern const char prego2[] __asm__("s_09472e94");
extern const char prego3[] __asm__("s_09472ea0");
extern const char adesso2[] __asm__("s_09472eac");
extern const char argumentText2[] __asm__("s_09472eb4");
extern const char argumentText3[] __asm__("s_09472eb8");
extern const char prossimamente4[] __asm__("s_09472ebc");
extern const char prego4[] __asm__("s_09472ecc");
extern const char adesso3[] __asm__("s_09472ed8");
extern const char seguire[] __asm__("s_09472ee4");
extern const char adesso4[] __asm__("s_09472ef0");
extern const char adesso5[] __asm__("s_09472efc");
extern const char pregoLUscita[] __asm__("s_09472f08");
extern const char pregoLaUscita[] __asm__("s_09472f1c");
extern const char adessoLUscita[] __asm__("s_09472f30");
extern const char laUscita[] __asm__("s_09472f44");
extern const char lUscita[] __asm__("s_09472f50");
extern const char seguireLaCorsiaParallela[] __asm__("s_09472f5c");
extern const char pregoLUscita2[] __asm__("s_09472f78");
extern const char lUscita2[] __asm__("s_09472f8c");
extern const char prossimamenteFInvDiMarcia[] __asm__("s_09472f98");
extern const char pregoSePossibileFInvDiMarcia[] __asm__("s_09472fb8");
extern const char fInvDiMarcia[] __asm__("s_09472fdc");
extern const char pregoFInvDiMarcia[] __asm__("s_09472fec");
extern const char adessoFInvDiMarcia[] __asm__("s_09473004");
extern const char pregoAbbandonareLaAlla[] __asm__("s_0947301c");
extern const char pregoAbbandonareLaAlla2[] __asm__("s_09473038");
extern const char adesso6[] __asm__("s_09473054");
extern const char prossimamenteUna[] __asm__("s_0947305c");
extern const char adesso7[] __asm__("s_09473070");
extern const char segueUna[] __asm__("s_09473078");
extern const char pregoAbbandonareLaDopoGiro[] __asm__("s_09473084");
extern const char adessoAbbandonareLaDopoGiro[] __asm__("s_094730a4");
extern const char prossimamenteUnaPiazzap[] __asm__("s_094730c4");
extern const char pregoAttraversoLaPiazzaPro[] __asm__("s_094730e0");
extern const char adessoAttraversoLaPiazzaPro[] __asm__("s_09473104");
extern const char segueUnaPiazzap[] __asm__("s_09473128");
extern const char aveteRaggiuntoLa[] __asm__("s_0947313c");
extern const char aveteRaggiuntoLa2[] __asm__("s_09473154");
extern const char prossimamenteLaTraversaEeLa[] __asm__("s_09473168");
extern const char laTraversaEeLa[] __asm__("s_0947318c");
extern const char laTraversaEeLa2[] __asm__("s_094731a4");
extern const char laEeLa[] __asm__("s_094731b8");
extern const char laEeLa2[] __asm__("s_094731c4");
extern const char laPiazzaEeLa[] __asm__("s_094731d0");
extern const char laPiazzaEeLa2[] __asm__("s_094731e4");
extern const char prossimamenteUnTraghetto[] __asm__("s_094731f8");
extern const char traghetto[] __asm__("s_09473214");
extern const char attenzioneTraghetto[] __asm__("s_09473220");
extern const char prossimamenteUnaStradaConPedaggio[] __asm__("s_09473238");
extern const char stradaConPedaggio[] __asm__("s_09473260");
extern const char attenzioneStradaConPedaggio[] __asm__("s_09473278");
extern const char prossimamenteUnTrenoConAutoAlSeguito[] __asm__("s_0947329c");
extern const char trenoConAutoAlSeguito[] __asm__("s_094732cc");
extern const char attenzioneTrenoConAutoAlSeguito[] __asm__("s_094732e8");
extern const char direZioneDiMarciaVariabileAdOrariop[] __asm__("s_09473310");
extern const char attenzioneDireZioneDiMarciaVariabileAdOrariop[] __asm__("s_09473340");
extern const char aveteRaggiuntoPunto[] __asm__("s_09473378");
extern const char adesso8[] __asm__("s_09473394");
extern const char inDireZione[] __asm__("s_094733a0");
extern const char seguireQuestaDireZionep[] __asm__("s_094733b4");
extern const char prossimamenteRaggiungereteUnaZonaNellaQualeNonEeDisponibile[] __asm__("s_094733d4");
extern const char raggiungereteUnaZonaNellaQualeNonEeDisponibileLa[] __asm__("s_0947344c");
extern const char adessoRaggiungeteUnaZonaNellaQualeNonEeDisponibile[] __asm__("s_094734b4");
extern const char viTrovateInUnaZonaNellaQualeNonEe[] __asm__("s_09473520");
extern const char zfsIDSageactionDNichtBehandelt[] __asm__("s_09473588");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_094735b4");
extern const char laNavigaZioneNonEeAttiva[] __asm__("s_094735d4");
extern const char laRottaVieneCalcolata[] __asm__("s_094735f4");
extern const char laRottaVieneRiCalcolata[] __asm__("s_09473610");
extern const char laRottaVieneRiCalcolataPerAggiornamentiSulTrafficop[] __asm__("s_09473630");
extern const char siPuoParTire[] __asm__("s_09473670");
extern const char pregoSeguire[] __asm__("s_09473684");
extern const char pregoSeguireAncora[] __asm__("s_09473694");
extern const char pregoSeguireLaFrecciaIndicatoria[] __asm__("s_094736ac");
extern const char laEeNelleVicinanze[] __asm__("s_094736d4");
extern const char pregoSeguireAaLungo[] __asm__("s_094736ec");
extern const char pregoSeguire2[] __asm__("s_09473704");
extern const char pregoSeguireLaCorsiaParallela[] __asm__("s_09473714");
extern const char eSeguireLa[] __asm__("s_09473738");
extern const char eSeguireAncoraLa[] __asm__("s_0947374c");
extern const char eAncoraLa[] __asm__("s_09473764");
extern const char sulla[] __asm__("s_09473774");
extern const char argumentText4[] __asm__("s_09473780");
extern const char eSubitoDiNuovo[] __asm__("s_09473784");
extern const char eSubitoDopo[] __asm__("s_09473798");
extern const char ePoiDiNuovo[] __asm__("s_094737a8");
extern const char ePoi[] __asm__("s_094737b8");
extern const char nelTunnel[] __asm__("s_094737c0");
extern const char maNonNelTunnel[] __asm__("s_094737cc");
extern const char sulPonte[] __asm__("s_094737e4");
extern const char maNonSulPonte[] __asm__("s_094737f0");
extern const char nelLAutoSilo[] __asm__("s_09473808");
extern const char nelParCheggio[] __asm__("s_0947381c");
extern const char nelLAreaDiServizio[] __asm__("s_09473834");
extern const char nelDistributoreDiBenzina[] __asm__("s_09473850");
extern const char sullaCorsiaLaterale[] __asm__("s_09473870");
extern const char usareIlTraghetto[] __asm__("s_09473888");
extern const char attenzioneStradaConPedaggio2[] __asm__("s_0947389c");
extern const char usareIlTrenoConAutoAlSeguito[] __asm__("s_094738c4");
extern const char lAutoSiloEeLa[] __asm__("s_094738e8");
extern const char ilParCheggioEeLa[] __asm__("s_094738fc");
extern const char lAreaDiServizioEeLa[] __asm__("s_09473914");
extern const char ePoiAveteRaggiuntoLa[] __asm__("s_09473930");
extern const char ePoiLaEeNelleVicinanze[] __asm__("s_0947394c");
extern const char nellaStradaDella[] __asm__("s_0947396c");
extern const char attenzioneZonaPedonale[] __asm__("s_09473980");
extern const char attenzioneLimitaZioneDiTransito[] __asm__("s_0947399c");
extern const char orarioDiArrivoCirca[] __asm__("s_094739c4");
extern const char attenzioneTraghettoSullaRottap[] __asm__("s_094739dc");
extern const char attenzioneTrenoSullaRottap[] __asm__("s_09473a00");
extern const char attenzioneStradaConPedaggioSullaRottap[] __asm__("s_09473a20");
extern const char attenzioneLimitaZioneDiTransitoSullaRottap[] __asm__("s_09473a50");
extern const char attenzioneNecessariaVignetteSullaRottap[] __asm__("s_09473a84");
extern const char attenzioneStradaBloccataStagionalMenteSullaRottap[] __asm__("s_09473ab4");
extern const char imPossibileCalcolareUnaRottaVersoQuestaMetap[] __asm__("s_09473af0");
extern const char imPossibileCalcolareUnaRottaConTutteLeImpostazioni[] __asm__("s_09473b28");
extern const char pregoIntrodurreIlCdDiNavcd[] __asm__("s_09473b6c");
extern const char laEe[] __asm__("s_09473b90");
extern const char zfsIDSysactionDNichtBehandelt[] __asm__("s_09473b98");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_09473bc4");

const char *italianSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082dcbbc");
const char *italianSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082dd18c");

const char *italianSayActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return prossimamenteCurva;
    case 2:
        return pregoCurva;
    case 3:
        return adessoCurva;
    case 4:
        return curva;
    case 5:
        return pregoAlLUscita;
    case 6:
        return prossimamente;
    case 7:
        return prego;
    case 8:
        return adesso;
    case 9:
        return argumentText;
    case 10:
        return pregoAlLUscita2;
    case 11:
        return pregoAlLUscita3;
    case 12:
        return pregoAllaStrada;
    case 13:
        return pregoAllaStrada2;
    case 14:
        return allaStrada;
    case 15:
        return prossimamente2;
    case 16:
        return prossimamente3;
    case 17:
        return prego2;
    case 18:
        return prego3;
    case 19:
    case 20:
        return adesso2;
    case 21:
        return argumentText2;
    case 22:
        return argumentText3;
    case 23:
    case 24:
        return prossimamente4;
    case 25:
    case 26:
        return prego4;
    case 27:
    case 28:
        return adesso3;
    case 29:
    case 30:
        return seguire;
    case 64:
        return prossimamente2;
    case 65:
        return prego2;
    case 66:
        return adesso4;
    case 67:
        return argumentText2;
    case 68:
        return prossimamente2;
    case 69:
        return prossimamente3;
    case 70:
        return prego2;
    case 71:
        return prego3;
    case 72:
        return adesso4;
    case 73:
        return adesso5;
    case 74:
        return argumentText2;
    case 75:
        return argumentText3;
    case 48:
        return prossimamente2;
    case 49:
        return prego2;
    case 50:
        return adesso4;
    case 51:
        return argumentText2;
    case 31:
        return pregoLUscita;
    case 33:
        return pregoLaUscita;
    case 34:
        return adessoLUscita;
    case 35:
        return laUscita;
    case 36:
        return lUscita;
    case 37:
        return seguireLaCorsiaParallela;
    case 38:
        return pregoLUscita2;
    case 39:
        return lUscita2;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 40:
        return prossimamenteFInvDiMarcia;
    case 41:
    case 42:
        return pregoSePossibileFInvDiMarcia;
    case 43:
        return fInvDiMarcia;
    case 44:
        return prossimamenteFInvDiMarcia;
    case 45:
        return pregoFInvDiMarcia;
    case 46:
        return adessoFInvDiMarcia;
    case 47:
        return fInvDiMarcia;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return pregoAbbandonareLaAlla;
        return pregoAbbandonareLaAlla2;
    case 62:
        return adesso6;
    case 63:
        return emptyText;
    case 52:
        return prossimamenteUna;
    case 53:
        if (s_isRightHandTraffic)
            return pregoAbbandonareLaAlla;
        return pregoAbbandonareLaAlla2;
    case 54:
        return adesso7;
    case 55:
        return segueUna;
    case 82:
        return prossimamenteUna;
    case 83:
    case 84:
        return pregoAbbandonareLaDopoGiro;
    case 85:
    case 86:
        return adessoAbbandonareLaDopoGiro;
    case 87:
        return segueUna;
    case 76:
        return prossimamenteUnaPiazzap;
    case 77:
    case 78:
        return pregoAttraversoLaPiazzaPro;
    case 79:
    case 80:
        return adessoAttraversoLaPiazzaPro;
    case 81:
        return segueUnaPiazzap;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return aveteRaggiuntoLa;
    case 95:
        return aveteRaggiuntoLa2;
    case 96:
        return emptyText;
    case 97:
        return prossimamenteLaTraversaEeLa;
    case 98:
        return laTraversaEeLa;
    case 99:
        return laTraversaEeLa2;
    case 100:
        return laTraversaEeLa2;
    case 101:
        return prossimamenteUna;
    case 102:
        return laEeLa;
    case 103:
        return laEeLa2;
    case 104:
        return laEeLa2;
    case 105:
        return prossimamenteUnaPiazzap;
    case 106:
        return laPiazzaEeLa;
    case 107:
        return laPiazzaEeLa2;
    case 108:
        return laPiazzaEeLa2;
    case 113:
        return prossimamenteUnTraghetto;
    case 114:
        return traghetto;
    case 115:
    case 116:
        return attenzioneTraghetto;
    case 117:
        return prossimamenteUnaStradaConPedaggio;
    case 118:
        return stradaConPedaggio;
    case 119:
    case 120:
        return attenzioneStradaConPedaggio;
    case 121:
        return prossimamenteUnTrenoConAutoAlSeguito;
    case 122:
        return trenoConAutoAlSeguito;
    case 123:
    case 124:
        return attenzioneTrenoConAutoAlSeguito;
    case 125:
        return emptyText;
    case 126:
        return direZioneDiMarciaVariabileAdOrariop;
    case 127:
    case 128:
        return attenzioneDireZioneDiMarciaVariabileAdOrariop;
    case 129:
        return aveteRaggiuntoPunto;
    case 130:
    case 131:
        return adesso8;
    case 132:
        return inDireZione;
    case 133:
        return seguireQuestaDireZionep;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return prossimamenteRaggiungereteUnaZonaNellaQualeNonEeDisponibile;
            case 141:
                return raggiungereteUnaZonaNellaQualeNonEeDisponibileLa;
            case 142:
                return adessoRaggiungeteUnaZonaNellaQualeNonEeDisponibile;
            case 143:
                return viTrovateInUnaZonaNellaQualeNonEe;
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
    rgTrace(s_errorTrace, zfsIDSageactionDNichtBehandelt, 876, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *italianSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return laNavigaZioneNonEeAttiva;
    case 2:
        return laRottaVieneCalcolata;
    case 3:
        return laRottaVieneRiCalcolata;
    case 4:
    case 5:
        return laRottaVieneRiCalcolataPerAggiornamentiSulTrafficop;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return siPuoParTire;
    case 10:
        return pregoSeguire;
    case 11:
        return pregoSeguireAncora;
    case 12:
        return pregoSeguireLaFrecciaIndicatoria;
    case 15:
        return italianSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return laEeNelleVicinanze;
    case 19:
        return emptyText;
    case 20:
        return italianSayActionText(94, flags);
    case 13:
        return pregoSeguireAaLungo;
    case 14:
        return pregoSeguire2;
    case 21:
        return pregoSeguireLaCorsiaParallela;
    case 22:
        return eSeguireLa;
    case 23:
        return eSeguireAncoraLa;
    case 24:
        return eAncoraLa;
    case 25:
        return sulla;
    case 26:
        return argumentText4;
    case 27:
        return eSubitoDiNuovo;
    case 28:
        return eSubitoDopo;
    case 29:
    case 31:
        return ePoiDiNuovo;
    case 30:
    case 32:
        return ePoi;
    case 33:
        return nelTunnel;
    case 34:
        return maNonNelTunnel;
    case 35:
        return sulPonte;
    case 36:
        return maNonSulPonte;
    case 37:
        return nelLAutoSilo;
    case 38:
        return nelParCheggio;
    case 39:
        return nelLAreaDiServizio;
    case 40:
        return nelDistributoreDiBenzina;
    case 41:
        return sullaCorsiaLaterale;
    case 42:
        return usareIlTraghetto;
    case 43:
        return attenzioneStradaConPedaggio2;
    case 44:
        return usareIlTrenoConAutoAlSeguito;
    case 45:
        return lAutoSiloEeLa;
    case 46:
        return ilParCheggioEeLa;
    case 47:
        return lAreaDiServizioEeLa;
    case 48:
        return ePoiAveteRaggiuntoLa;
    case 49:
        return ePoiLaEeNelleVicinanze;
    case 50:
        return nellaStradaDella;
    case 51:
        return attenzioneDireZioneDiMarciaVariabileAdOrariop;
    case 52:
        return attenzioneZonaPedonale;
    case 53:
        return attenzioneLimitaZioneDiTransito;
    case 54:
        return orarioDiArrivoCirca;
    case 55:
        return attenzioneTraghettoSullaRottap;
    case 56:
        return attenzioneTrenoSullaRottap;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return attenzioneStradaConPedaggioSullaRottap;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return attenzioneLimitaZioneDiTransitoSullaRottap;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return attenzioneNecessariaVignetteSullaRottap;
    case 66:
        return attenzioneStradaBloccataStagionalMenteSullaRottap;
    case 67:
        return imPossibileCalcolareUnaRottaVersoQuestaMetap;
    case 68:
        return imPossibileCalcolareUnaRottaConTutteLeImpostazioni;
    case 69:
        return pregoIntrodurreIlCdDiNavcd;
    case 70:
        return italianSayActionText(143, flags);
    case 71:
        return laEe;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsIDSysactionDNichtBehandelt, 1091, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
