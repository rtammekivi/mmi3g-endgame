/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_09477218");
extern const char dentropoCurva[] __asm__("s_09477248");
extern const char curva[] __asm__("s_09477258");
extern const char ahoraCurva[] __asm__("s_09477260");
extern const char curva2[] __asm__("s_09477270");
extern const char porFavorAlSalirGire[] __asm__("s_09477278");
extern const char dentropoGire[] __asm__("s_09477298");
extern const char porFavorGire[] __asm__("s_094772a8");
extern const char ahora[] __asm__("s_094772c0");
extern const char argumentText[] __asm__("s_094772c8");
extern const char porFavorAlSalirSiga[] __asm__("s_094772d0");
extern const char porFavorTomeLaCalle[] __asm__("s_094772f0");
extern const char porFavorTomeLaCalle2[] __asm__("s_0947730c");
extern const char laCalle[] __asm__("s_0947732c");
extern const char dentropoConduzca[] __asm__("s_0947733c");
extern const char dentropoSiga[] __asm__("s_09477350");
extern const char porFavorConduzca[] __asm__("s_09477360");
extern const char porFavorSiga[] __asm__("s_09477378");
extern const char ahoraConduzca[] __asm__("s_0947738c");
extern const char ahoraSiga[] __asm__("s_0947739c");
extern const char argumentText2[] __asm__("s_094773a8");
extern const char argumentText3[] __asm__("s_094773ac");
extern const char porFavorSiga2[] __asm__("s_094773b0");
extern const char ahoraSiga2[] __asm__("s_094773c8");
extern const char argumentText4[] __asm__("s_094773d8");
extern const char ahoraConduzca2[] __asm__("s_094773e0");
extern const char porFavorTomeLaSaliDa[] __asm__("s_094773f0");
extern const char porFavorTomeLaSaliDa2[] __asm__("s_09477414");
extern const char ahoraTomeLaSaliDa[] __asm__("s_09477438");
extern const char laSaliDa[] __asm__("s_09477454");
extern const char laSaliDa2[] __asm__("s_09477464");
extern const char sigaElCarilParalelo[] __asm__("s_09477474");
extern const char porFavorEnLaSaliDaSalga[] __asm__("s_0947748c");
extern const char enLaSaliDaSalga[] __asm__("s_094774b4");
extern const char dentropoDeeLaVuelta[] __asm__("s_094774cc");
extern const char quandoPuedaDeeLaVuelta[] __asm__("s_094774e4");
extern const char deeLaVuelta[] __asm__("s_09477500");
extern const char porFavorDeeLaVuelta[] __asm__("s_09477510");
extern const char ahoraDeeLaVuelta[] __asm__("s_0947752c");
extern const char porFavorAbandoneLaRotondaEnLaCalle[] __asm__("s_09477540");
extern const char porFavorAbandoneLaRotondaEnLaSaliDap[] __asm__("s_09477570");
extern const char ahora2[] __asm__("s_094775a4");
extern const char dentropoUnaRotondap[] __asm__("s_094775ac");
extern const char apareceraUnaRotondap[] __asm__("s_094775c4");
extern const char porFavorAbandoneLaRotondaTrasVuelta[] __asm__("s_094775dc");
extern const char ahoraAbandoneLaRotondaTrasVuelta[] __asm__("s_0947760c");
extern const char dentropoUnaPlaza[] __asm__("s_09477634");
extern const char porFavorEnLaPlazaGire[] __asm__("s_09477648");
extern const char porFavorEnLaPlazaSiga[] __asm__("s_0947766c");
extern const char ahoraEnLaPlazaGire[] __asm__("s_0947768c");
extern const char ahoraEnLaPlazaSiga[] __asm__("s_094776a8");
extern const char apareceraUnaPlaza[] __asm__("s_094776c0");
extern const char habraLlegado[] __asm__("s_094776d4");
extern const char haLlegado[] __asm__("s_094776e4");
extern const char dentropoLaCalleTransVersalSera[] __asm__("s_094776f0");
extern const char laCalleTransVersalSera[] __asm__("s_09477718");
extern const char laCalleTransVersalEs[] __asm__("s_09477738");
extern const char laCalleTransVersalSera2[] __asm__("s_09477754");
extern const char laRotondaSera[] __asm__("s_09477774");
extern const char laRotondaEs[] __asm__("s_0947778c");
extern const char laRotondaSera2[] __asm__("s_094777a0");
extern const char laPlazaSera[] __asm__("s_094777b8");
extern const char laPlazaEs[] __asm__("s_094777c8");
extern const char laPlazaSera2[] __asm__("s_094777d8");
extern const char dentropoTransBordador[] __asm__("s_094777e8");
extern const char transBordador[] __asm__("s_09477804");
extern const char atencionTransBordador[] __asm__("s_09477818");
extern const char dentropoCareteraDePeaje[] __asm__("s_09477834");
extern const char careteraDePeaje[] __asm__("s_09477850");
extern const char atencionCareteraDePeaje[] __asm__("s_09477864");
extern const char dentropoAutoExpreso[] __asm__("s_09477880");
extern const char autoExpreso[] __asm__("s_09477898");
extern const char atencionAutoExpreso[] __asm__("s_094778a8");
extern const char cambioH[] __asm__("s_094778c0");
extern const char atencionCambioH[] __asm__("s_094778cc");
extern const char haLlegadoAlPunto[] __asm__("s_094778e0");
extern const char ahora3[] __asm__("s_094778f8");
extern const char direccion[] __asm__("s_09477900");
extern const char sigaEstaDireccion[] __asm__("s_0947790c");
extern const char dentropoLlegaraAaUnaZonaEnLaQueLa[] __asm__("s_09477920");
extern const char metrosLlegaraAaUnaZonaEnLaQueLa[] __asm__("s_0947799c");
extern const char ahoraLlegaAaUnaZonaEnLaQueLa[] __asm__("s_09477a18");
extern const char seEncuentraEnUnaZonaEnLaQueLa[] __asm__("s_09477a90");
extern const char zfsEDSageactionDNichtBehandelt[] __asm__("s_09477b08");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_09477b34");
extern const char laNavegaCionNoEstaActiva[] __asm__("s_09477b54");
extern const char laRutaSeEstaCalculandop[] __asm__("s_09477b78");
extern const char laRutaSeEstaCalculandoDeNuevop[] __asm__("s_09477b98");
extern const char laRutaSeEstaCalculandoDeNuevoSegunLos[] __asm__("s_09477bc0");
extern const char podemosa[] __asm__("s_09477c18");
extern const char porFavorSiga3[] __asm__("s_09477c24");
extern const char porFavorSigaPor[] __asm__("s_09477c38");
extern const char sigaLaFlecha[] __asm__("s_09477c50");
extern const char estaMuyCerca[] __asm__("s_09477c60");
extern const char porFavorSigaDuranteAlgunT[] __asm__("s_09477c74");
extern const char porFavorSiga4[] __asm__("s_09477c98");
extern const char porFavorSigaElCarilParalelo[] __asm__("s_09477cb0");
extern const char yySigaLa[] __asm__("s_09477cd8");
extern const char yySigaPorLa[] __asm__("s_09477ce8");
extern const char yySigaPorLa2[] __asm__("s_09477cfc");
extern const char enLa[] __asm__("s_09477d10");
extern const char enLa2[] __asm__("s_09477d18");
extern const char yyDeInmediato[] __asm__("s_09477d20");
extern const char yyDesPues[] __asm__("s_09477d34");
extern const char haciaElTunel[] __asm__("s_09477d44");
extern const char noHaciaElTunel[] __asm__("s_09477d58");
extern const char porElPuente[] __asm__("s_09477d70");
extern const char noPorElPuente[] __asm__("s_09477d80");
extern const char enElParking[] __asm__("s_09477d98");
extern const char enElEstacionamiento[] __asm__("s_09477da8");
extern const char enElAreaDDes[] __asm__("s_09477dc0");
extern const char enLaGasol[] __asm__("s_09477dd4");
extern const char enElCarilLateral[] __asm__("s_09477de0");
extern const char utiliceElTransBordador[] __asm__("s_09477df4");
extern const char atencionCareteraDePeaje2[] __asm__("s_09477e10");
extern const char utiliceElAutoExpreso[] __asm__("s_09477e30");
extern const char elParkingEs[] __asm__("s_09477e48");
extern const char elEstacionamientoEs[] __asm__("s_09477e58");
extern const char elAreaDDesEs[] __asm__("s_09477e70");
extern const char yyHabraLlegado[] __asm__("s_09477e84");
extern const char estaMuyCerca2[] __asm__("s_09477e98");
extern const char enLaCalleDeDesTinop[] __asm__("s_09477eac");
extern const char atencionZonaPeatonal[] __asm__("s_09477ec8");
extern const char atencionCircLtd[] __asm__("s_09477ee0");
extern const char hoRaDeLlegadaEstimada[] __asm__("s_09477ef4");
extern const char atencionTransBordadorEnLaRutap[] __asm__("s_09477f14");
extern const char atencionAutoExpresoEnLaRutap[] __asm__("s_09477f40");
extern const char atencionCareteraDePeajeEnLaRutap[] __asm__("s_09477f64");
extern const char atencionCircLtdEnLaRutap[] __asm__("s_09477f8c");
extern const char atencionVinetaRequeridaEnLaRutap[] __asm__("s_09477fac");
extern const char atencionCalzadaDeHorarioEstacionalEnLaRutap[] __asm__("s_09477fd4");
extern const char paraEsteDesTinoNoSePuedeCalcularNinguna[] __asm__("s_09478008");
extern const char porFavorIntroduzcaElCdDeNavcd[] __asm__("s_09478044");
extern const char elEsta[] __asm__("s_0947806c");
extern const char zfsEDSysactionDNichtBehandelt[] __asm__("s_09478078");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_094780a4");

const char *spanishSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082e19a4");
const char *spanishSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082e2074");

const char *spanishSayActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return dentropoCurva;
    case 2:
        return curva;
    case 3:
        return ahoraCurva;
    case 4:
        return curva2;
    case 5:
        *flags |= 1;
        return porFavorAlSalirGire;
    case 6:
        *flags |= 1;
        return dentropoGire;
    case 7:
        *flags |= 1;
        return porFavorGire;
    case 8:
        return ahora;
    case 9:
        return argumentText;
    case 10:
        *flags |= 1;
        return porFavorAlSalirGire;
    case 11:
        *flags |= 4;
        return porFavorAlSalirSiga;
    case 12:
        *flags |= 8;
        return porFavorTomeLaCalle;
    case 13:
        *flags |= 8;
        return porFavorTomeLaCalle2;
    case 14:
        return laCalle;
    case 15:
        *flags |= 2;
        return dentropoConduzca;
    case 16:
        *flags |= 4;
        return dentropoSiga;
    case 17:
        *flags |= 2;
        return porFavorConduzca;
    case 18:
        *flags |= 4;
        return porFavorSiga;
    case 19:
        *flags |= 2;
        return ahoraConduzca;
    case 20:
        *flags |= 4;
        return ahoraSiga;
    case 21:
        return argumentText2;
    case 22:
        return argumentText3;
    case 23:
        *flags |= 2;
        return dentropoConduzca;
    case 24:
        *flags |= 4;
        return dentropoSiga;
    case 25:
    case 26:
        *flags |= 4;
        return porFavorSiga2;
    case 27:
    case 28:
        return ahoraSiga2;
    case 29:
    case 30:
        return argumentText4;
    case 64:
        *flags |= 2;
        return dentropoConduzca;
    case 65:
        *flags |= 2;
        return porFavorConduzca;
    case 66:
        *flags |= 2;
        return ahoraConduzca2;
    case 67:
        return argumentText2;
    case 68:
        *flags |= 2;
        return dentropoConduzca;
    case 69:
        *flags |= 4;
        return dentropoSiga;
    case 70:
        *flags |= 2;
        return porFavorConduzca;
    case 71:
        *flags |= 4;
        return porFavorSiga;
    case 72:
        *flags |= 2;
        return ahoraConduzca2;
    case 73:
        *flags |= 4;
        return ahoraSiga;
    case 74:
        return argumentText2;
    case 75:
        return argumentText3;
    case 48:
        *flags |= 2;
        return dentropoConduzca;
    case 49:
        *flags |= 2;
        return porFavorConduzca;
    case 50:
        *flags |= 2;
        return ahoraConduzca;
    case 51:
        return argumentText2;
    case 31:
        *flags |= 8;
        return porFavorTomeLaSaliDa;
    case 33:
        *flags |= 8;
        return porFavorTomeLaSaliDa2;
    case 34:
        *flags |= 8;
        return ahoraTomeLaSaliDa;
    case 35:
        return laSaliDa;
    case 36:
        return laSaliDa2;
    case 37:
        *flags |= 4;
        return sigaElCarilParalelo;
    case 38:
        return porFavorEnLaSaliDaSalga;
    case 39:
        return enLaSaliDaSalga;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 40:
        return dentropoDeeLaVuelta;
    case 41:
    case 42:
        return quandoPuedaDeeLaVuelta;
    case 43:
        return deeLaVuelta;
    case 44:
        return dentropoDeeLaVuelta;
    case 45:
        return porFavorDeeLaVuelta;
    case 46:
        return ahoraDeeLaVuelta;
    case 47:
        return deeLaVuelta;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return porFavorAbandoneLaRotondaEnLaCalle;
        return porFavorAbandoneLaRotondaEnLaSaliDap;
    case 62:
        return ahora2;
    case 63:
        return emptyText;
    case 52:
        return dentropoUnaRotondap;
    case 53:
        if (s_isRightHandTraffic)
            return porFavorAbandoneLaRotondaEnLaCalle;
        return porFavorAbandoneLaRotondaEnLaSaliDap;
    case 54:
        return ahora2;
    case 55:
        return apareceraUnaRotondap;
    case 82:
        return dentropoUnaRotondap;
    case 83:
    case 84:
        return porFavorAbandoneLaRotondaTrasVuelta;
    case 85:
    case 86:
        return ahoraAbandoneLaRotondaTrasVuelta;
    case 87:
        return apareceraUnaRotondap;
    case 76:
        return dentropoUnaPlaza;
    case 77:
        *flags |= 1;
        return porFavorEnLaPlazaGire;
    case 78:
        *flags |= 4;
        return porFavorEnLaPlazaSiga;
    case 79:
        *flags |= 1;
        return ahoraEnLaPlazaGire;
    case 80:
        *flags |= 4;
        return ahoraEnLaPlazaSiga;
    case 81:
        return apareceraUnaPlaza;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return habraLlegado;
    case 95:
        return haLlegado;
    case 96:
        return emptyText;
    case 97:
        return dentropoLaCalleTransVersalSera;
    case 98:
        return laCalleTransVersalSera;
    case 99:
        return laCalleTransVersalEs;
    case 100:
        return laCalleTransVersalSera2;
    case 101:
        return dentropoUnaRotondap;
    case 102:
        return laRotondaSera;
    case 103:
        return laRotondaEs;
    case 104:
        return laRotondaSera2;
    case 105:
        return dentropoUnaPlaza;
    case 106:
        return laPlazaSera;
    case 107:
        return laPlazaEs;
    case 108:
        return laPlazaSera2;
    case 113:
        return dentropoTransBordador;
    case 114:
        return transBordador;
    case 115:
    case 116:
        return atencionTransBordador;
    case 117:
        return dentropoCareteraDePeaje;
    case 118:
        return careteraDePeaje;
    case 119:
    case 120:
        return atencionCareteraDePeaje;
    case 121:
        return dentropoAutoExpreso;
    case 122:
        return autoExpreso;
    case 123:
    case 124:
        return atencionAutoExpreso;
    case 125:
        return emptyText;
    case 126:
        return cambioH;
    case 127:
    case 128:
        return atencionCambioH;
    case 129:
        return haLlegadoAlPunto;
    case 130:
    case 131:
        return ahora3;
    case 132:
        return direccion;
    case 133:
        *flags |= 4;
        return sigaEstaDireccion;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return dentropoLlegaraAaUnaZonaEnLaQueLa;
            case 141:
                return metrosLlegaraAaUnaZonaEnLaQueLa;
            case 142:
                return ahoraLlegaAaUnaZonaEnLaQueLa;
            case 143:
                return seEncuentraEnUnaZonaEnLaQueLa;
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
    rgTrace(s_errorTrace, zfsEDSageactionDNichtBehandelt, 959, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *spanishSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return laNavegaCionNoEstaActiva;
    case 2:
        return laRutaSeEstaCalculandop;
    case 3:
        return laRutaSeEstaCalculandoDeNuevop;
    case 4:
    case 5:
        return laRutaSeEstaCalculandoDeNuevoSegunLos;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return podemosa;
    case 10:
        return porFavorSiga3;
    case 11:
        return porFavorSigaPor;
    case 12:
        return sigaLaFlecha;
    case 15:
        return spanishSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return estaMuyCerca;
    case 19:
        return emptyText;
    case 20:
        return spanishSayActionText(94, flags);
    case 13:
        return porFavorSigaDuranteAlgunT;
    case 14:
        return porFavorSiga4;
    case 21:
        return porFavorSigaElCarilParalelo;
    case 22:
        return yySigaLa;
    case 23:
        return yySigaPorLa;
    case 24:
        return yySigaPorLa2;
    case 25:
        return enLa;
    case 26:
        return enLa2;
    case 27:
        *flags |= 16;
        return yyDeInmediato;
    case 28:
        return yyDeInmediato;
    case 29:
    case 31:
        *flags |= 16;
        return yyDesPues;
    case 30:
    case 32:
        return yyDesPues;
    case 33:
        return haciaElTunel;
    case 34:
        return noHaciaElTunel;
    case 35:
        return porElPuente;
    case 36:
        return noPorElPuente;
    case 37:
        return enElParking;
    case 38:
        return enElEstacionamiento;
    case 39:
        return enElAreaDDes;
    case 40:
        return enLaGasol;
    case 41:
        return enElCarilLateral;
    case 42:
        return utiliceElTransBordador;
    case 43:
        return atencionCareteraDePeaje2;
    case 44:
        return utiliceElAutoExpreso;
    case 45:
        return elParkingEs;
    case 46:
        return elEstacionamientoEs;
    case 47:
        return elAreaDDesEs;
    case 48:
        return yyHabraLlegado;
    case 49:
        return estaMuyCerca2;
    case 50:
        return enLaCalleDeDesTinop;
    case 51:
        return atencionCambioH;
    case 52:
        return atencionZonaPeatonal;
    case 53:
        return atencionCircLtd;
    case 54:
        return hoRaDeLlegadaEstimada;
    case 55:
        return atencionTransBordadorEnLaRutap;
    case 56:
        return atencionAutoExpresoEnLaRutap;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return atencionCareteraDePeajeEnLaRutap;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return atencionCircLtdEnLaRutap;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return atencionVinetaRequeridaEnLaRutap;
    case 66:
        return atencionCalzadaDeHorarioEstacionalEnLaRutap;
    case 67:
        return paraEsteDesTinoNoSePuedeCalcularNinguna;
    case 68:
    case 69:
        return porFavorIntroduzcaElCdDeNavcd;
    case 70:
        return spanishSayActionText(143, flags);
    case 71:
        return elEsta;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsEDSysactionDNichtBehandelt, 1176, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
