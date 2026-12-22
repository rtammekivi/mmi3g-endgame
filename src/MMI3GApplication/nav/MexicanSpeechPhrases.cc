/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_09479e7c");
extern const char dentropoCurva[] __asm__("s_09479ea8");
extern const char curva[] __asm__("s_09479eb8");
extern const char ahoraCurva[] __asm__("s_09479ec0");
extern const char curva2[] __asm__("s_09479ed0");
extern const char alSalirGire[] __asm__("s_09479ed8");
extern const char dentropoGire[] __asm__("s_09479ee8");
extern const char gire[] __asm__("s_09479ef8");
extern const char ahora[] __asm__("s_09479f00");
extern const char gire2[] __asm__("s_09479f08");
extern const char gireEnLaCalle[] __asm__("s_09479f10");
extern const char gireEnLaCalle2[] __asm__("s_09479f24");
extern const char gireEnLaCalle3[] __asm__("s_09479f38");
extern const char dentropoConduzca[] __asm__("s_09479f4c");
extern const char dentropoSiga[] __asm__("s_09479f60");
extern const char conduzca[] __asm__("s_09479f70");
extern const char siga[] __asm__("s_09479f7c");
extern const char ahoraConduzca[] __asm__("s_09479f84");
extern const char ahoraSiga[] __asm__("s_09479f98");
extern const char conduzca2[] __asm__("s_09479fa4");
extern const char siga2[] __asm__("s_09479fb0");
extern const char dentropo[] __asm__("s_09479fb8");
extern const char dentropoSiga2[] __asm__("s_09479fc4");
extern const char siga3[] __asm__("s_09479fd4");
extern const char ahoraSiga2[] __asm__("s_09479fe0");
extern const char siga4[] __asm__("s_09479ff0");
extern const char conduzca3[] __asm__("s_09479ffc");
extern const char ahoraConduzca2[] __asm__("s_0947a008");
extern const char conduzca4[] __asm__("s_0947a018");
extern const char ahoraSiga3[] __asm__("s_0947a024");
extern const char ahoraConduzca3[] __asm__("s_0947a030");
extern const char salga[] __asm__("s_0947a040");
extern const char enLaSalidaSalga[] __asm__("s_0947a048");
extern const char ahoraSalga[] __asm__("s_0947a05c");
extern const char salgaEnLaSalida[] __asm__("s_0947a06c");
extern const char salga2[] __asm__("s_0947a080");
extern const char sigaElCarilParalelo[] __asm__("s_0947a088");
extern const char dentropoDeeLaVuelta[] __asm__("s_0947a0a0");
extern const char quandoPuedaDeeLaVuelta[] __asm__("s_0947a0b8");
extern const char deeLaVuelta[] __asm__("s_0947a0e0");
extern const char deeLaVuelta2[] __asm__("s_0947a0f0");
extern const char ahoraDeeLaVuelta[] __asm__("s_0947a100");
extern const char tomeLaCalle[] __asm__("s_0947a114");
extern const char tomeLaSalida[] __asm__("s_0947a124");
extern const char dentropoRotonda[] __asm__("s_0947a138");
extern const char enLaRotondaTomeLaCalle[] __asm__("s_0947a14c");
extern const char enLaRotondaTomeLaSalida[] __asm__("s_0947a170");
extern const char ahora2[] __asm__("s_0947a194");
extern const char rotonda[] __asm__("s_0947a19c");
extern const char atravieseLaRotonda[] __asm__("s_0947a1a8");
extern const char atravieseLaRotonda2[] __asm__("s_0947a1c0");
extern const char ahoraAtravieseLaRotonda[] __asm__("s_0947a1d8");
extern const char ahoraAtravieseLaRotonda2[] __asm__("s_0947a1f8");
extern const char dentropoPlaza[] __asm__("s_0947a214");
extern const char atravieseLaPlaza[] __asm__("s_0947a224");
extern const char atravieseLaPlaza2[] __asm__("s_0947a23c");
extern const char ahoraAtravieseLaPlaza[] __asm__("s_0947a254");
extern const char ahoraAtravieseLaPlaza2[] __asm__("s_0947a270");
extern const char plaza[] __asm__("s_0947a28c");
extern const char habraLlegaDo[] __asm__("s_0947a294");
extern const char haLlegaDo[] __asm__("s_0947a2a8");
extern const char dentropoLaCalleTransVersalEs[] __asm__("s_0947a2b8");
extern const char laCalleTransVersalEs[] __asm__("s_0947a2e0");
extern const char laCalleTransVersalEs2[] __asm__("s_0947a300");
extern const char laRotondaEs[] __asm__("s_0947a31c");
extern const char laRotondaEs2[] __asm__("s_0947a330");
extern const char laPlazaEs[] __asm__("s_0947a344");
extern const char laPlazaEs2[] __asm__("s_0947a354");
extern const char dentropoTransBordador[] __asm__("s_0947a364");
extern const char transBordador[] __asm__("s_0947a380");
extern const char atencionTransBordador[] __asm__("s_0947a394");
extern const char dentropoAutoExpreso[] __asm__("s_0947a3b4");
extern const char autoExpreso[] __asm__("s_0947a3cc");
extern const char atencionAutoExpreso[] __asm__("s_0947a3dc");
extern const char cambioH[] __asm__("s_0947a3f8");
extern const char atencionCambioH[] __asm__("s_0947a404");
extern const char haLlegaDoAlPunto[] __asm__("s_0947a41c");
extern const char ahora3[] __asm__("s_0947a434");
extern const char direccion[] __asm__("s_0947a43c");
extern const char sigaEstaDireccion[] __asm__("s_0947a448");
extern const char ipdAnsageNichtBehandeltKeineTexte[] __asm__("s_0947a45c");
extern const char zfsEDSageactionDNichtBehandelt[] __asm__("s_0947a488");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_0947a4b4");
extern const char laNavegacionNoEstaActiva[] __asm__("s_0947a4d4");
extern const char rutaCalCulandop[] __asm__("s_0947a4f4");
extern const char rutaCalCulandoDeNuevo[] __asm__("s_0947a508");
extern const char rutaCalCulandoDeNuevoSegunLosUltimosMensaje[] __asm__("s_0947a524");
extern const char podemosa[] __asm__("s_0947a568");
extern const char siga5[] __asm__("s_0947a574");
extern const char sigaLaFlechaDeDireccion[] __asm__("s_0947a57c");
extern const char estaMuyCerca[] __asm__("s_0947a598");
extern const char sigaDuranteAlgunT[] __asm__("s_0947a5ac");
extern const char siga6[] __asm__("s_0947a5c4");
extern const char sigaElCarilParalelo2[] __asm__("s_0947a5cc");
extern const char yySigaLa[] __asm__("s_0947a5e4");
extern const char yySigaLa2[] __asm__("s_0947a5f4");
extern const char enLa[] __asm__("s_0947a604");
extern const char enLa2[] __asm__("s_0947a60c");
extern const char yyDeInmediato[] __asm__("s_0947a614");
extern const char yyDesPues[] __asm__("s_0947a62c");
extern const char haciaElTunel[] __asm__("s_0947a63c");
extern const char noHaciaElTunel[] __asm__("s_0947a650");
extern const char porElPuente[] __asm__("s_0947a664");
extern const char noPorElPuente[] __asm__("s_0947a674");
extern const char enElParking[] __asm__("s_0947a688");
extern const char enElEstacionamiento[] __asm__("s_0947a698");
extern const char enElAreaDDes[] __asm__("s_0947a6b0");
extern const char enLaGasol[] __asm__("s_0947a6c4");
extern const char enElCarilLateral[] __asm__("s_0947a6d0");
extern const char utiliceElTransBordador[] __asm__("s_0947a6e4");
extern const char utiliceElAutoExpreso[] __asm__("s_0947a700");
extern const char elParkingEs[] __asm__("s_0947a718");
extern const char elEstacionamientoEs[] __asm__("s_0947a728");
extern const char elAreaDDesEs[] __asm__("s_0947a740");
extern const char yyHabraLlegaDo[] __asm__("s_0947a754");
extern const char enLaCalleDeDesTinop[] __asm__("s_0947a76c");
extern const char atencionZonaPeatonal[] __asm__("s_0947a788");
extern const char atencionCircLtd[] __asm__("s_0947a7a4");
extern const char hoRaDeLlegaDaEstimada[] __asm__("s_0947a7bc");
extern const char atencionTransBordadorEnLaRuta[] __asm__("s_0947a7dc");
extern const char atencionAutoExpresoEnLaRuta[] __asm__("s_0947a808");
extern const char introduzcaElCdDeNavcd[] __asm__("s_0947a830");
extern const char zfsEDSysactionDNichtBehandelt[] __asm__("s_0947a850");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_0947a87c");

const char *mexicanSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082e4b8c");
const char *mexicanSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082e5120");

const char *mexicanSayActionText(unsigned int action, unsigned short *flags)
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
        return alSalirGire;
    case 6:
        return dentropoGire;
    case 7:
        return gire;
    case 8:
        return ahora;
    case 9:
        return gire2;
    case 10:
    case 11:
        return alSalirGire;
    case 12:
        return gireEnLaCalle;
    case 13:
        return gireEnLaCalle2;
    case 14:
        return gireEnLaCalle3;
    case 15:
        return dentropoConduzca;
    case 16:
        return dentropoSiga;
    case 17:
        return conduzca;
    case 18:
        return siga;
    case 19:
        return ahoraConduzca;
    case 20:
        return ahoraSiga;
    case 21:
        return conduzca2;
    case 22:
        return siga2;
    case 23:
        return dentropo;
    case 24:
        return dentropoSiga2;
    case 25:
    case 26:
        return siga3;
    case 27:
    case 28:
        return ahoraSiga2;
    case 29:
    case 30:
        return siga4;
    case 64:
        return dentropoConduzca;
    case 65:
        return conduzca3;
    case 66:
        return ahoraConduzca2;
    case 67:
        return conduzca4;
    case 68:
        return dentropoConduzca;
    case 69:
        return dentropoSiga;
    case 70:
        return conduzca3;
    case 71:
        return siga;
    case 72:
        return ahoraConduzca2;
    case 73:
        return ahoraSiga3;
    case 74:
        return conduzca4;
    case 75:
        return siga2;
    case 48:
        return dentropoConduzca;
    case 49:
        return conduzca3;
    case 50:
        return ahoraConduzca3;
    case 51:
        return conduzca4;
    case 31:
        return salga;
    case 33:
    case 38:
        return enLaSalidaSalga;
    case 34:
        return ahoraSalga;
    case 35:
    case 39:
        return salgaEnLaSalida;
    case 36:
        return salga2;
    case 37:
        return sigaElCarilParalelo;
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
        return deeLaVuelta2;
    case 46:
        return ahoraDeeLaVuelta;
    case 47:
        return deeLaVuelta;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return tomeLaCalle;
        return tomeLaSalida;
    case 62:
        return ahora;
    case 63:
        return emptyText;
    case 52:
        return dentropoRotonda;
    case 53:
        if (s_isRightHandTraffic)
            return enLaRotondaTomeLaCalle;
        return enLaRotondaTomeLaSalida;
    case 54:
        return ahora2;
    case 55:
        return rotonda;
    case 82:
        return dentropoRotonda;
    case 83:
        return atravieseLaRotonda;
    case 84:
        return atravieseLaRotonda2;
    case 85:
        return ahoraAtravieseLaRotonda;
    case 86:
        return ahoraAtravieseLaRotonda2;
    case 87:
        return rotonda;
    case 76:
        return dentropoPlaza;
    case 77:
        return atravieseLaPlaza;
    case 78:
        return atravieseLaPlaza2;
    case 79:
        return ahoraAtravieseLaPlaza;
    case 80:
        return ahoraAtravieseLaPlaza2;
    case 81:
        return plaza;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return habraLlegaDo;
    case 95:
        return haLlegaDo;
    case 96:
        return emptyText;
    case 97:
        return dentropoLaCalleTransVersalEs;
    case 98:
        return laCalleTransVersalEs;
    case 99:
        return laCalleTransVersalEs2;
    case 100:
        return laCalleTransVersalEs2;
    case 101:
        return dentropoRotonda;
    case 102:
        return laRotondaEs;
    case 103:
        return laRotondaEs2;
    case 104:
        return laRotondaEs2;
    case 105:
        return dentropoPlaza;
    case 106:
        return laPlazaEs;
    case 107:
        return laPlazaEs2;
    case 108:
        return laPlazaEs2;
    case 113:
        return dentropoTransBordador;
    case 114:
        return transBordador;
    case 115:
    case 116:
        return atencionTransBordador;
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
        return haLlegaDoAlPunto;
    case 130:
    case 131:
        return ahora3;
    case 132:
        return direccion;
    case 133:
        return sigaEstaDireccion;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
            case 141:
            case 142:
            case 143:
            case 144:
            case 145:
            case 146:
                rgTrace(s_infoTrace, ipdAnsageNichtBehandeltKeineTexte);
                return emptyText;
            }
        }
        break;
    }
    rgTrace(s_errorTrace, zfsEDSageactionDNichtBehandelt, 588, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *mexicanSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return laNavegacionNoEstaActiva;
    case 2:
        return rutaCalCulandop;
    case 3:
        return rutaCalCulandoDeNuevo;
    case 4:
    case 5:
        return rutaCalCulandoDeNuevoSegunLosUltimosMensaje;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return podemosa;
    case 10:
        return siga5;
    case 11:
        return siga5;
    case 12:
        return sigaLaFlechaDeDireccion;
    case 15:
        return mexicanSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return estaMuyCerca;
    case 19:
        return emptyText;
    case 20:
        return mexicanSayActionText(94, flags);
    case 13:
        return sigaDuranteAlgunT;
    case 14:
        return siga6;
    case 21:
        return sigaElCarilParalelo2;
    case 22:
        return yySigaLa;
    case 23:
        return yySigaLa;
    case 24:
        return yySigaLa2;
    case 25:
        return enLa;
    case 26:
        return enLa2;
    case 27:
        *flags |= 1;
        return yyDeInmediato;
    case 28:
        return yyDeInmediato;
    case 29:
    case 31:
        *flags |= 1;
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
        return emptyText;
    case 44:
        return utiliceElAutoExpreso;
    case 45:
        return elParkingEs;
    case 46:
        return elEstacionamientoEs;
    case 47:
        return elAreaDDesEs;
    case 48:
        return yyHabraLlegaDo;
    case 49:
        return estaMuyCerca;
    case 50:
        return enLaCalleDeDesTinop;
    case 51:
        return atencionCambioH;
    case 52:
        return atencionZonaPeatonal;
    case 53:
        return atencionCircLtd;
    case 54:
        return hoRaDeLlegaDaEstimada;
    case 55:
        return atencionTransBordadorEnLaRuta;
    case 56:
        return atencionAutoExpresoEnLaRuta;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return emptyText;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return emptyText;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return emptyText;
    case 66:
        return emptyText;
    case 67:
        return emptyText;
    case 68:
        return emptyText;
    case 69:
        return introduzcaElCdDeNavcd;
    case 70:
        return mexicanSayActionText(143, flags);
    case 71:
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsEDSysactionDNichtBehandelt, 807, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
