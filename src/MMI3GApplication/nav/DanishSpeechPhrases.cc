/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_0947898c");
extern const char snartEtSving[] __asm__("s_094789b8");
extern const char etSving[] __asm__("s_094789cc");
extern const char nuEtSving[] __asm__("s_094789d8");
extern const char foelgSvinget[] __asm__("s_094789e8");
extern const char vedUdKoerslen[] __asm__("s_094789fc");
extern const char drejSnart[] __asm__("s_09478a10");
extern const char drej[] __asm__("s_09478a1c");
extern const char nu[] __asm__("s_09478a24");
extern const char drej2[] __asm__("s_09478a28");
extern const char drejVedUdKoerslen[] __asm__("s_09478a34");
extern const char fortsaetLigeUdVedUdKoerslen[] __asm__("s_09478a4c");
extern const char drejIndAdVej[] __asm__("s_09478a70");
extern const char drejIndAdVej2[] __asm__("s_09478a84");
extern const char drejIndAdVej3[] __asm__("s_09478a98");
extern const char koerSnart[] __asm__("s_09478aac");
extern const char fortsaetSnartLigeUd[] __asm__("s_09478ab8");
extern const char koer[] __asm__("s_09478ad0");
extern const char fortsaetLigeUd[] __asm__("s_09478ad8");
extern const char nu2[] __asm__("s_09478aec");
extern const char nuLigeUd[] __asm__("s_09478af0");
extern const char koer2[] __asm__("s_09478afc");
extern const char fortsaetLigeUd2[] __asm__("s_09478b08");
extern const char foelg[] __asm__("s_09478b1c");
extern const char foelgLigeUd[] __asm__("s_09478b28");
extern const char foelg2[] __asm__("s_09478b38");
extern const char foelgLigeUd2[] __asm__("s_09478b44");
extern const char foelg3[] __asm__("s_09478b54");
extern const char foelgLigeUd3[] __asm__("s_09478b60");
extern const char koerFra[] __asm__("s_09478b70");
extern const char koerFraVedDenFraKoersel[] __asm__("s_09478b7c");
extern const char koerFra2[] __asm__("s_09478b9c");
extern const char koerFraVedDenFraKoersel2[] __asm__("s_09478ba8");
extern const char koerFra3[] __asm__("s_09478bcc");
extern const char foelgSidesporet[] __asm__("s_09478bd8");
extern const char koerFraVedFraKoersel[] __asm__("s_09478bec");
extern const char koerFraVedFraKoersel2[] __asm__("s_09478c08");
extern const char koer3[] __asm__("s_09478c28");
extern const char fortsaetLigeUd3[] __asm__("s_09478c30");
extern const char vendOmSnart[] __asm__("s_09478c44");
extern const char hvisDetErMuligtVendOm[] __asm__("s_09478c54");
extern const char vendOm[] __asm__("s_09478c70");
extern const char vendOm2[] __asm__("s_09478c7c");
extern const char vendOm3[] __asm__("s_09478c88");
extern const char koerFraIiRundKoerslenVedDenVej[] __asm__("s_09478c94");
extern const char koerFraIiRundKoerslenVedDenFraKoersel[] __asm__("s_09478cbc");
extern const char rundKoerselForude[] __asm__("s_09478cf0");
extern const char derefterKommerEnRundKoersel[] __asm__("s_09478d08");
extern const char koerFraIiRundKoerslenEfterOmgang[] __asm__("s_09478d2c");
extern const char koerFraIiRundKoerslenEfterOmgang2[] __asm__("s_09478d58");
extern const char pladsForude[] __asm__("s_09478d84");
extern const char koerFraPladsen[] __asm__("s_09478d94");
extern const char koerLigeUdHenOverPladsen[] __asm__("s_09478da8");
extern const char koerFraPladsen2[] __asm__("s_09478dc8");
extern const char koerLigeUdHenOverPladsen2[] __asm__("s_09478ddc");
extern const char derefterKommerEnPlads[] __asm__("s_09478dfc");
extern const char viErFremmeVed[] __asm__("s_09478e18");
extern const char viErFremmeVed2[] __asm__("s_09478e2c");
extern const char snartKommerEnTvaerVejSomEr[] __asm__("s_09478e40");
extern const char kommerEnTvaerVejSomEr[] __asm__("s_09478e64");
extern const char tvaerVejenEr[] __asm__("s_09478e84");
extern const char derefterKommerEnTvaerVejSomEr[] __asm__("s_09478e98");
extern const char kommerEnRundKoerselSomEr[] __asm__("s_09478ec0");
extern const char rundKoerslenEr[] __asm__("s_09478ee4");
extern const char derefterKommerEnRundKoerselSomEr[] __asm__("s_09478ef8");
extern const char kommerEnPladsSomEr[] __asm__("s_09478f24");
extern const char pladsenEr[] __asm__("s_09478f40");
extern const char derefterKommerEnPladsSomEr[] __asm__("s_09478f4c");
extern const char faergeForude[] __asm__("s_09478f70");
extern const char faerge[] __asm__("s_09478f80");
extern const char pasPaFaerge[] __asm__("s_09478f8c");
extern const char vejAfgiftsPligtigVejForude[] __asm__("s_09478fa4");
extern const char vejAfgiftsPligtigVej[] __asm__("s_09478fc8");
extern const char pasPaVejAfgiftsPligtigVej[] __asm__("s_09478fe8");
extern const char bilTogForude[] __asm__("s_09479014");
extern const char bilTog[] __asm__("s_09479024");
extern const char pasPaBilTog[] __asm__("s_09479030");
extern const char trafikReguleringenVariererAfhaengigtAfTpd[] __asm__("s_09479048");
extern const char pasPaTrafikReguleringenVariererAfhaengigtAfTpd[] __asm__("s_0947907c");
extern const char deKommerSnartTilEtOmradeHvorNavigationVed[] __asm__("s_094790bc");
extern const char kommerDeTilEtOmradeHvorNavigationVedHjaelp[] __asm__("s_0947911c");
extern const char nuKommerDeIndIiEtOmradeHvorNavigation[] __asm__("s_09479178");
extern const char deBefinderDemIiEtOmradeHvorNavigationVed[] __asm__("s_094791d8");
extern const char zfsDkDSageactionDNichtBehandelt[] __asm__("s_09479234");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_09479260");
extern const char navigationErIkkeAktiv[] __asm__("s_09479280");
extern const char rutenBeregnes[] __asm__("s_0947929c");
extern const char rutenBeregnesIgen[] __asm__("s_094792ac");
extern const char rutenBeregnesIgenPaGrundAfNyeTrafikInformationer[] __asm__("s_094792c0");
extern const char klarTilAfgang[] __asm__("s_094792fc");
extern const char foelg4[] __asm__("s_0947930c");
extern const char fortsaetMedAtFoelge[] __asm__("s_09479314");
extern const char foelgPilensRetning[] __asm__("s_0947932c");
extern const char erIiNaerheden[] __asm__("s_09479344");
extern const char foelgEtMegetLangtStykkeTid[] __asm__("s_09479358");
extern const char foelg5[] __asm__("s_09479378");
extern const char foelgSidesporet2[] __asm__("s_09479380");
extern const char ogFoelg[] __asm__("s_09479394");
extern const char ogFortsaetMedAtFoelge[] __asm__("s_094793a0");
extern const char ogFortsaetMedAtFoelge2[] __asm__("s_094793c0");
extern const char indPa[] __asm__("s_094793dc");
extern const char indPa2[] __asm__("s_094793e8");
extern const char indIiTunnelen[] __asm__("s_094793f0");
extern const char ikkeIndIiTunnelen[] __asm__("s_09479400");
extern const char opPaBroen[] __asm__("s_0947941c");
extern const char ikkeOpPaBroen[] __asm__("s_09479428");
extern const char indIiParkeringsHuset[] __asm__("s_09479440");
extern const char indPaParkeringsPladsen[] __asm__("s_09479458");
extern const char indPaRastPladsen[] __asm__("s_09479474");
extern const char indPaTankstationen[] __asm__("s_09479488");
extern const char indPaSidesporet[] __asm__("s_094794a0");
extern const char faergenAnbefales[] __asm__("s_094794b4");
extern const char pasPaVejAfgiftsPligtigVej2[] __asm__("s_094794c8");
extern const char bilTogetAnbefales[] __asm__("s_09479500");
extern const char parkeringsHusetEr[] __asm__("s_09479518");
extern const char parkeringsPladsenEr[] __asm__("s_09479530");
extern const char rastPladsenEr[] __asm__("s_09479548");
extern const char saErViFremmeVed[] __asm__("s_0947955c");
extern const char saErIiNaerheden[] __asm__("s_09479574");
extern const char indPaDenVejSomEr[] __asm__("s_09479588");
extern const char pasPaGagade[] __asm__("s_094795a0");
extern const char pasPaBegraensetGenemKoersel[] __asm__("s_094795b8");
extern const char forventetAnkomstCirca[] __asm__("s_094795e4");
extern const char pasPaFaergePaRuten[] __asm__("s_09479600");
extern const char pasPaBilTogPaRuten[] __asm__("s_09479620");
extern const char pasPaVejAfgiftsPligtigVejPaRuten[] __asm__("s_09479644");
extern const char pasPaBegraensetGenemKoerselPaRuten[] __asm__("s_09479678");
extern const char pasPaVejAfgiftsMaerkatPakraevetPaRuten[] __asm__("s_094796ac");
extern const char derKanIkkeBeregnesNogenRuteTilDetOenskede[] __asm__("s_094796e8");
extern const char derKanIkkeBeregnesEnRuteMedAlleValgte[] __asm__("s_09479728");
extern const char indsaetNavigationSCdNavcd[] __asm__("s_09479768");
extern const char zfsDkDSysactionDNichtBehandelt[] __asm__("s_0947978c");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_094797b8");

const char *danishSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082e3588");
const char *danishSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082e3b78");

const char *danishSayActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return snartEtSving;
    case 2:
        return etSving;
    case 3:
        return nuEtSving;
    case 4:
        return foelgSvinget;
    case 5:
        return vedUdKoerslen;
    case 6:
        return drejSnart;
    case 7:
        return drej;
    case 8:
        return nu;
    case 9:
        return drej2;
    case 10:
        return drejVedUdKoerslen;
    case 11:
        return fortsaetLigeUdVedUdKoerslen;
    case 12:
        return drejIndAdVej;
    case 13:
        return drejIndAdVej2;
    case 14:
        return drejIndAdVej3;
    case 15:
        return koerSnart;
    case 16:
        return fortsaetSnartLigeUd;
    case 17:
        return koer;
    case 18:
        return fortsaetLigeUd;
    case 19:
        return nu2;
    case 20:
        return nuLigeUd;
    case 21:
        return koer2;
    case 22:
        return fortsaetLigeUd2;
    case 23:
        return koerSnart;
    case 24:
        return fortsaetSnartLigeUd;
    case 25:
        return foelg;
    case 26:
        return foelgLigeUd;
    case 27:
        return foelg2;
    case 28:
        return foelgLigeUd2;
    case 29:
        return foelg3;
    case 30:
        return foelgLigeUd3;
    case 31:
        return koerFra;
    case 33:
        return koerFraVedDenFraKoersel;
    case 34:
        return koerFra2;
    case 35:
        return koerFraVedDenFraKoersel2;
    case 36:
        return koerFra3;
    case 37:
        return foelgSidesporet;
    case 38:
        return koerFraVedFraKoersel;
    case 39:
        return koerFraVedFraKoersel2;
    case 48:
        return koerSnart;
    case 49:
        return koer;
    case 50:
        return nu2;
    case 51:
        return koer2;
    case 64:
        return koerSnart;
    case 65:
        return koer;
    case 66:
        return koer3;
    case 67:
        return koer2;
    case 68:
        return koerSnart;
    case 69:
        return fortsaetSnartLigeUd;
    case 70:
        return koer;
    case 71:
        return fortsaetLigeUd;
    case 72:
        return koer3;
    case 73:
        return fortsaetLigeUd3;
    case 74:
        return koer2;
    case 75:
        return fortsaetLigeUd2;
    case 40:
        return vendOmSnart;
    case 41:
    case 42:
        return hvisDetErMuligtVendOm;
    case 43:
        return vendOm;
    case 44:
        return vendOmSnart;
    case 45:
        return vendOm2;
    case 46:
        return vendOm3;
    case 47:
        return vendOm;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return koerFraIiRundKoerslenVedDenVej;
        return koerFraIiRundKoerslenVedDenFraKoersel;
    case 62:
        return nu2;
    case 63:
        return emptyText;
    case 52:
        return rundKoerselForude;
    case 53:
        if (s_isRightHandTraffic)
            return koerFraIiRundKoerslenVedDenVej;
        return koerFraIiRundKoerslenVedDenFraKoersel;
    case 54:
        return nu2;
    case 55:
        return derefterKommerEnRundKoersel;
    case 82:
        return rundKoerselForude;
    case 83:
    case 84:
        return koerFraIiRundKoerslenEfterOmgang;
    case 85:
    case 86:
        return koerFraIiRundKoerslenEfterOmgang2;
    case 87:
        return derefterKommerEnRundKoersel;
    case 76:
        return pladsForude;
    case 77:
        return koerFraPladsen;
    case 78:
        return koerLigeUdHenOverPladsen;
    case 79:
        return koerFraPladsen2;
    case 80:
        return koerLigeUdHenOverPladsen2;
    case 81:
        return derefterKommerEnPlads;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return viErFremmeVed;
    case 95:
        return viErFremmeVed2;
    case 96:
        return emptyText;
    case 97:
        return snartKommerEnTvaerVejSomEr;
    case 98:
        return kommerEnTvaerVejSomEr;
    case 99:
        return tvaerVejenEr;
    case 100:
        return derefterKommerEnTvaerVejSomEr;
    case 101:
        return rundKoerselForude;
    case 102:
        return kommerEnRundKoerselSomEr;
    case 103:
        return rundKoerslenEr;
    case 104:
        return derefterKommerEnRundKoerselSomEr;
    case 105:
        return pladsForude;
    case 106:
        return kommerEnPladsSomEr;
    case 107:
        return pladsenEr;
    case 108:
        return derefterKommerEnPladsSomEr;
    case 113:
        return faergeForude;
    case 114:
        return faerge;
    case 115:
    case 116:
        return pasPaFaerge;
    case 117:
        return vejAfgiftsPligtigVejForude;
    case 118:
        return vejAfgiftsPligtigVej;
    case 119:
    case 120:
        return pasPaVejAfgiftsPligtigVej;
    case 121:
        return bilTogForude;
    case 122:
        return bilTog;
    case 123:
    case 124:
        return pasPaBilTog;
    case 125:
        return emptyText;
    case 126:
        return trafikReguleringenVariererAfhaengigtAfTpd;
    case 127:
    case 128:
        return pasPaTrafikReguleringenVariererAfhaengigtAfTpd;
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
                return deKommerSnartTilEtOmradeHvorNavigationVed;
            case 141:
                return kommerDeTilEtOmradeHvorNavigationVedHjaelp;
            case 142:
                return nuKommerDeIndIiEtOmradeHvorNavigation;
            case 143:
                return deBefinderDemIiEtOmradeHvorNavigationVed;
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
    rgTrace(s_errorTrace, zfsDkDSageactionDNichtBehandelt, 647, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *danishSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return navigationErIkkeAktiv;
    case 2:
        return rutenBeregnes;
    case 3:
        return rutenBeregnesIgen;
    case 4:
    case 5:
        return rutenBeregnesIgenPaGrundAfNyeTrafikInformationer;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return klarTilAfgang;
    case 10:
        return foelg4;
    case 11:
        return fortsaetMedAtFoelge;
    case 12:
        return foelgPilensRetning;
    case 15:
        return danishSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return erIiNaerheden;
    case 19:
        return emptyText;
    case 20:
        return danishSayActionText(94, flags);
    case 13:
        return foelgEtMegetLangtStykkeTid;
    case 14:
        return foelg5;
    case 21:
        return foelgSidesporet2;
    case 22:
        return ogFoelg;
    case 23:
        return ogFortsaetMedAtFoelge;
    case 24:
        return ogFortsaetMedAtFoelge2;
    case 25:
        return indPa;
    case 26:
        return indPa2;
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
        return indIiTunnelen;
    case 34:
        return ikkeIndIiTunnelen;
    case 35:
        return opPaBroen;
    case 36:
        return ikkeOpPaBroen;
    case 37:
        return indIiParkeringsHuset;
    case 38:
        return indPaParkeringsPladsen;
    case 39:
        return indPaRastPladsen;
    case 40:
        return indPaTankstationen;
    case 41:
        return indPaSidesporet;
    case 42:
        return faergenAnbefales;
    case 43:
        return pasPaVejAfgiftsPligtigVej2;
    case 44:
        return bilTogetAnbefales;
    case 45:
        return parkeringsHusetEr;
    case 46:
        return parkeringsPladsenEr;
    case 47:
        return rastPladsenEr;
    case 48:
        return saErViFremmeVed;
    case 49:
        return saErIiNaerheden;
    case 50:
        return indPaDenVejSomEr;
    case 51:
        return pasPaTrafikReguleringenVariererAfhaengigtAfTpd;
    case 52:
        return pasPaGagade;
    case 53:
        return pasPaBegraensetGenemKoersel;
    case 54:
        return forventetAnkomstCirca;
    case 55:
        return pasPaFaergePaRuten;
    case 56:
        return pasPaBilTogPaRuten;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return pasPaVejAfgiftsPligtigVejPaRuten;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return pasPaBegraensetGenemKoerselPaRuten;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return pasPaVejAfgiftsMaerkatPakraevetPaRuten;
    case 66:
        return emptyText;
    case 67:
        return derKanIkkeBeregnesNogenRuteTilDetOenskede;
    case 68:
        return derKanIkkeBeregnesEnRuteMedAlleValgte;
    case 69:
        return indsaetNavigationSCdNavcd;
    case 70:
        return danishSayActionText(143, flags);
    case 71:
        return emptyText;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsDkDSysactionDNichtBehandelt, 870, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
