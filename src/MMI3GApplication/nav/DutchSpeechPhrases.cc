/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_09471a18");
extern const char uuNadertEenBochtNaar[] __asm__("s_09471a58");
extern const char bochtNaar[] __asm__("s_09471a74");
extern const char nuBochtNaar[] __asm__("s_09471a84");
extern const char bochtNaar2[] __asm__("s_09471a94");
extern const char bijVertrek[] __asm__("s_09471aa4");
extern const char zometeenAfslaan[] __asm__("s_09471ab4");
extern const char afslaan[] __asm__("s_09471ac8");
extern const char nu[] __asm__("s_09471ad4");
extern const char afslaan2[] __asm__("s_09471adc");
extern const char bijVertrekAfslaan[] __asm__("s_09471ae8");
extern const char bijVertrekRijden[] __asm__("s_09471b00");
extern const char deStraatAfslaan[] __asm__("s_09471b14");
extern const char deStraatAfslaan2[] __asm__("s_09471b28");
extern const char deStraatAfslaan3[] __asm__("s_09471b40");
extern const char zometeen[] __asm__("s_09471b54");
extern const char rijden[] __asm__("s_09471b60");
extern const char nu2[] __asm__("s_09471b6c");
extern const char rijden2[] __asm__("s_09471b70");
extern const char volgen[] __asm__("s_09471b7c");
extern const char nuVolgen[] __asm__("s_09471b88");
extern const char volgen2[] __asm__("s_09471b94");
extern const char zometeenRijden[] __asm__("s_09471ba0");
extern const char rijden3[] __asm__("s_09471bb0");
extern const char nuRijden[] __asm__("s_09471bbc");
extern const char rijden4[] __asm__("s_09471bc8");
extern const char zometeenRijden2[] __asm__("s_09471bd4");
extern const char nuRijden2[] __asm__("s_09471be4");
extern const char nuRijden3[] __asm__("s_09471bf0");
extern const char af[] __asm__("s_09471bfc");
extern const char bijDeAfslagAf[] __asm__("s_09471c04");
extern const char nuAfslaan[] __asm__("s_09471c18");
extern const char bijDeAfslagAf2[] __asm__("s_09471c24");
extern const char bijAfslagAf[] __asm__("s_09471c38");
extern const char bijAfslagAf2[] __asm__("s_09471c48");
extern const char afslaan3[] __asm__("s_09471c58");
extern const char deParallelrijstrookVolgen[] __asm__("s_09471c64");
extern const char zometeenKeren[] __asm__("s_09471c84");
extern const char indienMoegelijkKeren[] __asm__("s_09471c94");
extern const char keren[] __asm__("s_09471cac");
extern const char keren2[] __asm__("s_09471cb4");
extern const char nuKeren[] __asm__("s_09471cbc");
extern const char uuNadertEenRotondep[] __asm__("s_09471cc8");
extern const char deRotondeBijDeStraatVerlaten[] __asm__("s_09471ce0");
extern const char deRotondeBijDeAfslagVerlaten[] __asm__("s_09471d04");
extern const char nu3[] __asm__("s_09471d28");
extern const char volgtEenRotondep[] __asm__("s_09471d2c");
extern const char deRotondeBijDeStraatVerlaten2[] __asm__("s_09471d40");
extern const char deRotondeBijDeAfslagVerlaten2[] __asm__("s_09471d64");
extern const char uuNadertEenPlein[] __asm__("s_09471d88");
extern const char opHetPleinAfslaan[] __asm__("s_09471da0");
extern const char overHetPleinRijden[] __asm__("s_09471db8");
extern const char nuOpHetPleinAfslaan[] __asm__("s_09471dd0");
extern const char nuOverHetPleinRijden[] __asm__("s_09471dec");
extern const char volgtEenPlein[] __asm__("s_09471e08");
extern const char deRotondeNaVerlaten[] __asm__("s_09471e1c");
extern const char nuDeRotondeNaVerlaten[] __asm__("s_09471e34");
extern const char heeftUuBereiktp[] __asm__("s_09471e50");
extern const char uuHeeftBereiktp[] __asm__("s_09471e64");
extern const char zometeenDeDwarsstraatIsDe[] __asm__("s_09471e78");
extern const char deDwarsstraatIsDe[] __asm__("s_09471e98");
extern const char deDwarsstraatIsDe2[] __asm__("s_09471eb0");
extern const char deDwarsstraatIsDe3[] __asm__("s_09471ec8");
extern const char deRotondeIsDe[] __asm__("s_09471ee0");
extern const char deRotondeIsDe2[] __asm__("s_09471ef4");
extern const char deRotondeIsDe3[] __asm__("s_09471f08");
extern const char hetPleinIsDe[] __asm__("s_09471f1c");
extern const char hetPleinIsDe2[] __asm__("s_09471f30");
extern const char hetPleinIsDe3[] __asm__("s_09471f44");
extern const char uuNadertEenVeerboot[] __asm__("s_09471f58");
extern const char veerboot[] __asm__("s_09471f70");
extern const char letOpVeerboot[] __asm__("s_09471f7c");
extern const char letOpVeerboot2[] __asm__("s_09471f90");
extern const char uuNadertEenTolWeg[] __asm__("s_09471fa4");
extern const char tolWeg[] __asm__("s_09471fbc");
extern const char letOpTolWeg[] __asm__("s_09471fc8");
extern const char uuNadertEenAutotrein[] __asm__("s_09471fd8");
extern const char autotrein[] __asm__("s_09471ff4");
extern const char letOpAutotrein[] __asm__("s_09472000");
extern const char letOpAutotrein2[] __asm__("s_09472014");
extern const char tijdafhankelijkeVerkeersVoering[] __asm__("s_09472028");
extern const char letOpTijdafhankelijkeVerkeersVoering[] __asm__("s_0947204c");
extern const char letOpTijdafhankelijkeVerkeersVoering2[] __asm__("s_09472078");
extern const char puntBereiktp[] __asm__("s_094720a4");
extern const char nu4[] __asm__("s_094720b4");
extern const char richtingUur[] __asm__("s_094720bc");
extern const char dezeRichtingVerderVolgen[] __asm__("s_094720cc");
extern const char zometeenBereiktUuEenGebiedWaarNavigatieDoorRijadvies[] __asm__("s_094720e8");
extern const char bereiktUuEenGebiedWaarNavigatieDoorRijadviesNiet[] __asm__("s_0947213c");
extern const char nuBereiktUuEenGebiedWaarNavigatieDoorRijadvies[] __asm__("s_09472188");
extern const char uuBevindtZichInEenGebiedWaarNavigatieDoor[] __asm__("s_094721d8");
extern const char zfsNlDSageactionDNichtBehandelt[] __asm__("s_0947222c");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_09472258");
extern const char deNavigatieIsNietActief[] __asm__("s_09472278");
extern const char deRouteWordtBerekent[] __asm__("s_09472298");
extern const char deRouteWordtOpnieuwBerekent[] __asm__("s_094722b0");
extern const char deRouteWordtNaarAanleidingVanActueleVerkeersInformatie[] __asm__("s_094722d0");
extern const char deRouteWordtNaarAanleidingVanVerkeersInformatieOpnieuw[] __asm__("s_09472324");
extern const char uKuntWegrijden[] __asm__("s_09472370");
extern const char volgen3[] __asm__("s_09472384");
extern const char verderVolgen[] __asm__("s_09472390");
extern const char deRichtingSPijlVolgen[] __asm__("s_094723a0");
extern const char deIsNabij[] __asm__("s_094723bc");
extern const char heelLangVolgen[] __asm__("s_094723c8");
extern const char volgen4[] __asm__("s_094723dc");
extern const char deParallelrijstrookVolgen2[] __asm__("s_094723e8");
extern const char deVolgen[] __asm__("s_09472408");
extern const char deVerderVolgen[] __asm__("s_09472414");
extern const char deVerderVolgen2[] __asm__("s_09472428");
extern const char de[] __asm__("s_0947243c");
extern const char de2[] __asm__("s_09472444");
extern const char enDaarna[] __asm__("s_0947244c");
extern const char enDaarnaWeer[] __asm__("s_09472458");
extern const char deTunnel[] __asm__("s_09472468");
extern const char nietDeTunnel[] __asm__("s_09472474");
extern const char deBrug[] __asm__("s_09472488");
extern const char nietDeBrug[] __asm__("s_09472494");
extern const char deParkeerGarage[] __asm__("s_094724a4");
extern const char hetParkeerTerrein[] __asm__("s_094724b8");
extern const char deParkeerPlaats[] __asm__("s_094724d0");
extern const char hetTankstation[] __asm__("s_094724e4");
extern const char deVentweg[] __asm__("s_094724f8");
extern const char gaMetDeVeerboot[] __asm__("s_09472504");
extern const char letOpTolWeg2[] __asm__("s_09472518");
extern const char gaMetDeAutotrein[] __asm__("s_0947252c");
extern const char deParkeerGarageIsDe[] __asm__("s_09472540");
extern const char hetParkeerTerreinIsDe[] __asm__("s_0947255c");
extern const char deParkeerPlaatsIsDe[] __asm__("s_09472578");
extern const char danIsBereikt[] __asm__("s_09472594");
extern const char enDaarnaIsDeNabij[] __asm__("s_094725a4");
extern const char deBestemmingStraat[] __asm__("s_094725bc");
extern const char letOpVoetgangerszone[] __asm__("s_094725d4");
extern const char letOpBeperkteDoorgang[] __asm__("s_094725ec");
extern const char bereiktOmCirca[] __asm__("s_09472608");
extern const char letOpVeerbootOpDerRoutep[] __asm__("s_09472620");
extern const char letOpAutotreinOpDerRoutep[] __asm__("s_09472640");
extern const char letOpTolWegOpDerRoutep[] __asm__("s_09472660");
extern const char letOpBeperkteDoorgangOpDerRoutep[] __asm__("s_09472680");
extern const char letOpVignetVereistOpDerRoutep[] __asm__("s_094726a8");
extern const char naarDezeBestemmingKunnenGeenRoutenWordenBerekent[] __asm__("s_094726d0");
extern const char eenRouteMetAlleGekozenInstellingenKanNietWorden[] __asm__("s_09472708");
extern const char navigatieCdInvoerenNavcd[] __asm__("s_09472750");
extern const char deIs[] __asm__("s_09472770");
extern const char zfsNlDSysactionDNichtBehandelt[] __asm__("s_09472778");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_094727a4");

const char *dutchSayActionText(int form, unsigned int action, unsigned short *flags) __asm__("FUN_082db3f8");
const char *dutchSystemActionText(int form, unsigned int action, unsigned short *flags) __asm__("FUN_082db9e4");

const char *dutchSayActionText(int form, unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return uuNadertEenBochtNaar;
    case 2:
        return bochtNaar;
    case 3:
        return nuBochtNaar;
    case 4:
        return bochtNaar2;
    case 5:
        return bijVertrek;
    case 6:
        return zometeenAfslaan;
    case 7:
        return afslaan;
    case 8:
        return nu;
    case 9:
        return afslaan2;
    case 10:
        return bijVertrekAfslaan;
    case 11:
        return bijVertrekRijden;
    case 12:
        return deStraatAfslaan;
    case 13:
        return deStraatAfslaan2;
    case 14:
        return deStraatAfslaan3;
    case 15:
    case 16:
        return zometeen;
    case 17:
    case 18:
        return rijden;
    case 19:
    case 20:
        return nu2;
    case 21:
    case 22:
        return rijden2;
    case 23:
    case 24:
        return zometeen;
    case 25:
    case 26:
        return volgen;
    case 27:
    case 28:
        return nuVolgen;
    case 29:
    case 30:
        return volgen2;
    case 64:
        return zometeenRijden;
    case 65:
        return rijden3;
    case 66:
        return nuRijden;
    case 67:
        return rijden4;
    case 68:
    case 69:
        return zometeenRijden2;
    case 70:
    case 71:
        return rijden;
    case 72:
    case 73:
        return nuRijden2;
    case 74:
    case 75:
        return rijden2;
    case 48:
        return zometeenRijden;
    case 49:
        return rijden3;
    case 50:
        return nuRijden3;
    case 51:
        return rijden4;
    case 31:
        return af;
    case 33:
        return bijDeAfslagAf;
    case 34:
        return nuAfslaan;
    case 35:
        return bijDeAfslagAf2;
    case 38:
        return bijAfslagAf;
    case 39:
        return bijAfslagAf2;
    case 36:
        return afslaan3;
    case 37:
        return deParallelrijstrookVolgen;
    case 40:
        return zometeenKeren;
    case 41:
    case 42:
        return indienMoegelijkKeren;
    case 43:
        return keren;
    case 44:
        return zometeenKeren;
    case 45:
        return keren2;
    case 46:
        return nuKeren;
    case 47:
        return keren;
    case 52:
        return uuNadertEenRotondep;
    case 53:
        if (s_isRightHandTraffic)
            return deRotondeBijDeStraatVerlaten;
        return deRotondeBijDeAfslagVerlaten;
    case 54:
        return nu3;
    case 55:
        return volgtEenRotondep;
    case 60:
        return emptyText;
    case 61:
        if (s_isRightHandTraffic)
            return deRotondeBijDeStraatVerlaten2;
        return deRotondeBijDeAfslagVerlaten2;
    case 62:
        return nu3;
    case 63:
        return emptyText;
    case 76:
        return uuNadertEenPlein;
    case 77:
        return opHetPleinAfslaan;
    case 78:
        return overHetPleinRijden;
    case 79:
        return nuOpHetPleinAfslaan;
    case 80:
        return nuOverHetPleinRijden;
    case 81:
        return volgtEenPlein;
    case 82:
        return uuNadertEenRotondep;
    case 83:
    case 84:
        return deRotondeNaVerlaten;
    case 85:
    case 86:
        return nuDeRotondeNaVerlaten;
    case 87:
        return volgtEenRotondep;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return heeftUuBereiktp;
    case 95:
        return uuHeeftBereiktp;
    case 96:
        return emptyText;
    case 97:
        return zometeenDeDwarsstraatIsDe;
    case 98:
        return deDwarsstraatIsDe;
    case 99:
        return deDwarsstraatIsDe2;
    case 100:
        return deDwarsstraatIsDe3;
    case 101:
        return uuNadertEenRotondep;
    case 102:
        return deRotondeIsDe;
    case 103:
        return deRotondeIsDe2;
    case 104:
        return deRotondeIsDe3;
    case 105:
        return uuNadertEenPlein;
    case 106:
        return hetPleinIsDe;
    case 107:
        return hetPleinIsDe2;
    case 108:
        return hetPleinIsDe3;
    case 113:
        return uuNadertEenVeerboot;
    case 114:
        return veerboot;
    case 115:
        return letOpVeerboot;
    case 116:
        return letOpVeerboot2;
    case 117:
        return uuNadertEenTolWeg;
    case 118:
        return tolWeg;
    case 119:
    case 120:
        return letOpTolWeg;
    case 121:
        return uuNadertEenAutotrein;
    case 122:
        return autotrein;
    case 123:
        return letOpAutotrein;
    case 124:
        return letOpAutotrein2;
    case 125:
        return emptyText;
    case 126:
        return tijdafhankelijkeVerkeersVoering;
    case 127:
        return letOpTijdafhankelijkeVerkeersVoering;
    case 128:
        return letOpTijdafhankelijkeVerkeersVoering2;
    case 129:
        return puntBereiktp;
    case 130:
    case 131:
        return nu4;
    case 132:
        return richtingUur;
    case 133:
        return dezeRichtingVerderVolgen;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return zometeenBereiktUuEenGebiedWaarNavigatieDoorRijadvies;
            case 141:
                return bereiktUuEenGebiedWaarNavigatieDoorRijadviesNiet;
            case 142:
                return nuBereiktUuEenGebiedWaarNavigatieDoorRijadvies;
            case 143:
                return uuBevindtZichInEenGebiedWaarNavigatieDoor;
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
    rgTrace(s_errorTrace, zfsNlDSageactionDNichtBehandelt, 900, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *dutchSystemActionText(int form, unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return deNavigatieIsNietActief;
    case 2:
        return deRouteWordtBerekent;
    case 3:
        return deRouteWordtOpnieuwBerekent;
    case 4:
        return deRouteWordtNaarAanleidingVanActueleVerkeersInformatie;
    case 5:
        return deRouteWordtNaarAanleidingVanVerkeersInformatieOpnieuw;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return uKuntWegrijden;
    case 10:
        return volgen3;
    case 11:
        return verderVolgen;
    case 12:
        return deRichtingSPijlVolgen;
    case 15:
        return dutchSayActionText(form, 95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return deIsNabij;
    case 19:
        return emptyText;
    case 20:
        return dutchSayActionText(form, 94, flags);
    case 13:
        return heelLangVolgen;
    case 14:
        return volgen4;
    case 21:
        return deParallelrijstrookVolgen2;
    case 22:
        return deVolgen;
    case 23:
        return deVerderVolgen;
    case 24:
        return deVerderVolgen2;
    case 25:
        return de;
    case 26:
        return de2;
    case 27:
        *flags |= 8;
        return enDaarna;
    case 28:
        *flags |= 4;
        return enDaarna;
    case 29:
    case 31:
        return enDaarnaWeer;
    case 30:
    case 32:
        return enDaarna;
    case 33:
        return deTunnel;
    case 34:
        return nietDeTunnel;
    case 35:
        return deBrug;
    case 36:
        return nietDeBrug;
    case 37:
        return deParkeerGarage;
    case 38:
        return hetParkeerTerrein;
    case 39:
        return deParkeerPlaats;
    case 40:
        return hetTankstation;
    case 41:
        return deVentweg;
    case 42:
        return gaMetDeVeerboot;
    case 43:
        return letOpTolWeg2;
    case 44:
        return gaMetDeAutotrein;
    case 45:
        return deParkeerGarageIsDe;
    case 46:
        return hetParkeerTerreinIsDe;
    case 47:
        return deParkeerPlaatsIsDe;
    case 48:
        return danIsBereikt;
    case 49:
        return enDaarnaIsDeNabij;
    case 50:
        return deBestemmingStraat;
    case 51:
        return letOpTijdafhankelijkeVerkeersVoering;
    case 52:
        return letOpVoetgangerszone;
    case 53:
        return letOpBeperkteDoorgang;
    case 54:
        return bereiktOmCirca;
    case 55:
        return letOpVeerbootOpDerRoutep;
    case 56:
        return letOpAutotreinOpDerRoutep;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return letOpTolWegOpDerRoutep;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return letOpBeperkteDoorgangOpDerRoutep;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return letOpVignetVereistOpDerRoutep;
    case 66:
        return emptyText;
    case 67:
        return naarDezeBestemmingKunnenGeenRoutenWordenBerekent;
    case 68:
        return eenRouteMetAlleGekozenInstellingenKanNietWorden;
    case 69:
        return navigatieCdInvoerenNavcd;
    case 70:
        return dutchSayActionText(form, 143, flags);
    case 71:
        return deIs;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsNlDSysactionDNichtBehandelt, 1123, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
