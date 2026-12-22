/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navSpeechTexts.h"

extern const char emptyText[] __asm__("s_09470310");
extern const char daquiAPoucoCurva[] __asm__("s_09470340");
extern const char curva[] __asm__("s_09470358");
extern const char agoraCurva[] __asm__("s_09470360");
extern const char vemUmaCurva[] __asm__("s_09470370");
extern const char aoSairVire[] __asm__("s_09470380");
extern const char daquiAPoucoVire[] __asm__("s_09470390");
extern const char vire[] __asm__("s_094703a4");
extern const char agora[] __asm__("s_094703ac");
extern const char vire2[] __asm__("s_094703b4");
extern const char argumentText[] __asm__("s_094703bc");
extern const char aoSairSiga[] __asm__("s_094703c0");
extern const char entreNaRua[] __asm__("s_094703d0");
extern const char entreNaRua2[] __asm__("s_094703e0");
extern const char naRua[] __asm__("s_094703f0");
extern const char daquiAPoucoSiga[] __asm__("s_094703fc");
extern const char daquiAPoucoSiga2[] __asm__("s_09470414");
extern const char siga[] __asm__("s_09470428");
extern const char siga2[] __asm__("s_09470430");
extern const char agoraSiga[] __asm__("s_09470438");
extern const char agoraSiga2[] __asm__("s_09470448");
extern const char siga3[] __asm__("s_09470454");
extern const char argumentText2[] __asm__("s_0947045c");
extern const char siga4[] __asm__("s_09470460");
extern const char argumentText3[] __asm__("s_09470468");
extern const char daquiAPoucoSiga3[] __asm__("s_0947046c");
extern const char continueNa[] __asm__("s_09470480");
extern const char agoraContinueNa[] __asm__("s_09470490");
extern const char continueNa2[] __asm__("s_094704a8");
extern const char daquiAPoucoSiga4[] __asm__("s_094704b8");
extern const char siga5[] __asm__("s_094704cc");
extern const char agoraSiga3[] __asm__("s_094704d4");
extern const char siga6[] __asm__("s_094704e0");
extern const char argumentText4[] __asm__("s_094704e8");
extern const char saia[] __asm__("s_094704ec");
extern const char entreNaSaida[] __asm__("s_094704f4");
extern const char agoraSaia[] __asm__("s_09470504");
extern const char naSaida[] __asm__("s_09470510");
extern const char saia2[] __asm__("s_0947051c");
extern const char continueNaFaixaParalela[] __asm__("s_09470524");
extern const char naSaidaEntre[] __asm__("s_09470540");
extern const char naSaida2[] __asm__("s_09470550");
extern const char daquiAPoucoInverterAaMarcha[] __asm__("s_0947055c");
extern const char sePossivelInverterAaMarcha[] __asm__("s_09470580");
extern const char inverterAaMarcha[] __asm__("s_094705a0");
extern const char inverterAaMarcha2[] __asm__("s_094705b4");
extern const char agoraInverterAaMarcha[] __asm__("s_094705cc");
extern const char naRotunDaEntreNaEstradap[] __asm__("s_094705e8");
extern const char naRotunDaEntreNaSaida[] __asm__("s_0947060c");
extern const char agora2[] __asm__("s_09470630");
extern const char daquiAPoucoVemUmaRotunDap[] __asm__("s_09470638");
extern const char vemUmaRotunDap[] __asm__("s_0947065c");
extern const char depoisDeTerContornadoDaRotunDaSaiap[] __asm__("s_09470670");
extern const char agoraDepoisDeTerContornadoDaRotunDaSaiap[] __asm__("s_094706a4");
extern const char daquiAPoucoVemUmaPraca[] __asm__("s_094706e0");
extern const char atravesseAaPraca[] __asm__("s_094706fc");
extern const char agoraAtravesseAaPraca[] __asm__("s_09470714");
extern const char vemUmaPraca[] __asm__("s_09470730");
extern const char chegaraAo[] __asm__("s_09470740");
extern const char chegouAo[] __asm__("s_09470750");
extern const char daquiAPoucoAaTransversalE[] __asm__("s_0947075c");
extern const char aaTransversalE[] __asm__("s_09470784");
extern const char aaTransversalE2[] __asm__("s_094707a0");
extern const char aaRotunDaE[] __asm__("s_094707b8");
extern const char aaRotunDaE2[] __asm__("s_094707d0");
extern const char aaPracaE[] __asm__("s_094707e8");
extern const char aaPracaE2[] __asm__("s_094707fc");
extern const char daquiAPoucoBarco[] __asm__("s_09470810");
extern const char barco[] __asm__("s_09470828");
extern const char atencaoBarco[] __asm__("s_09470830");
extern const char daquiAPoucoRotaComPortagem[] __asm__("s_0947084c");
extern const char rotaComPortagem[] __asm__("s_09470870");
extern const char atencaoRotaComPortagem[] __asm__("s_09470884");
extern const char daquiAPoucoComboioParaAutoMoveis[] __asm__("s_094708ac");
extern const char comboioParaAutoMoveis[] __asm__("s_094708d8");
extern const char atencaoComboioParaAutoMoveis[] __asm__("s_094708f4");
extern const char sentidoDoTransitoDependenteDoHorario[] __asm__("s_09470924");
extern const char atencaoSentidoDoTransitoDependenteDoHorario[] __asm__("s_09470950");
extern const char daquiAPoucoChegaraAaUmaAreaSemRecomendacoes[] __asm__("s_09470990");
extern const char chegaraAaUmaAreaSemRecomendacoesDeConducaoPara[] __asm__("s_094709ec");
extern const char agoraEstaAChegarAaUmaAreaSemRecomendacoes[] __asm__("s_09470a38");
extern const char encontraSeNumaAreaSemRecomendacoesDeConducaoPara[] __asm__("s_09470a90");
extern const char zfsPorDSageactionDNichtBehandelt[] __asm__("s_09470ad8");
extern const char zfsSageactionNichtBehandelt[] __asm__("s_09470b04");
extern const char aaNavegacaoNaoSeEncontraActiva[] __asm__("s_09470b24");
extern const char aaRotaEstaASerCalCuladap[] __asm__("s_09470b4c");
extern const char aaRotaEstaASerCalCuladaNovamenTep[] __asm__("s_09470b70");
extern const char aaRotaEstaASerCalCuladaNovamenTe[] __asm__("s_09470ba0");
extern const char podemosPartir[] __asm__("s_09470c08");
extern const char sigaAa[] __asm__("s_09470c18");
extern const char continueNa3[] __asm__("s_09470c24");
extern const char sigaAaSetaDeDireccaop[] __asm__("s_09470c34");
extern const char ficaAquiPerto[] __asm__("s_09470c50");
extern const char sigaAaPorAlgumTiempo[] __asm__("s_09470c64");
extern const char sigaAa2[] __asm__("s_09470c80");
extern const char sigaNaFaixaParalela[] __asm__("s_09470c8c");
extern const char eeContinuePela[] __asm__("s_09470ca4");
extern const char eeContinueNa[] __asm__("s_09470cc0");
extern const char eeContinueNa2[] __asm__("s_09470cd8");
extern const char paraAa[] __asm__("s_09470cf0");
extern const char paraAa2[] __asm__("s_09470cfc");
extern const char eeLogoASeguirNovamenTe[] __asm__("s_09470d08");
extern const char eeLogoASeguir[] __asm__("s_09470d28");
extern const char eeDepoisNovamenTe[] __asm__("s_09470d3c");
extern const char eeDepois[] __asm__("s_09470d54");
extern const char paraOTunel[] __asm__("s_09470d60");
extern const char naoEntreNoTunel[] __asm__("s_09470d74");
extern const char paraAaPonte[] __asm__("s_09470d8c");
extern const char naoEntreNaPonte[] __asm__("s_09470da0");
extern const char paraOAutoSilo[] __asm__("s_09470db8");
extern const char paraOEstacionamento[] __asm__("s_09470dd0");
extern const char paraAaEstacaoDeServico[] __asm__("s_09470dec");
extern const char paraAaBombaDeGasolina[] __asm__("s_09470e0c");
extern const char paraAaFaixaLateral[] __asm__("s_09470e2c");
extern const char utilizeOBarco[] __asm__("s_09470e48");
extern const char atencaoRotaComPortagem2[] __asm__("s_09470e5c");
extern const char utilizeOComboioParaAutoMoveis[] __asm__("s_09470e90");
extern const char oAutoSiloE[] __asm__("s_09470eb8");
extern const char oEstacionamentoE[] __asm__("s_09470ecc");
extern const char aaEstacaoDeServicoE[] __asm__("s_09470ee4");
extern const char depoisChegaraAo[] __asm__("s_09470f00");
extern const char depoisFicaAquiPerto[] __asm__("s_09470f18");
extern const char paraAaRuaDeDesTinop[] __asm__("s_09470f34");
extern const char atencaoZonaDePeoes[] __asm__("s_09470f54");
extern const char atencaoPassagemLimitada[] __asm__("s_09470f78");
extern const char chegadaPrevista[] __asm__("s_09470fa0");
extern const char atencaoRotaComBarco[] __asm__("s_09470fb4");
extern const char atencaoRotaComComboioParaAutoMoveis[] __asm__("s_09470fd8");
extern const char atencaoRotaComPassagemLimitada[] __asm__("s_09471010");
extern const char atencaoRotaSujeitaAaVignette[] __asm__("s_09471040");
extern const char atencaoRotaComEstradaFechadaSazonalmenTep[] __asm__("s_09471070");
extern const char naoEPossivelCalCularRotaSParaEste[] __asm__("s_094710b0");
extern const char naoEPossivelCalCularRotaSComTodos[] __asm__("s_094710ec");
extern const char introduzaOCdDeNavcd[] __asm__("s_09471134");
extern const char zfsPorDSysactionDNichtBehandelt[] __asm__("s_09471150");
extern const char zfsSysactionNichtBehandelt[] __asm__("s_0947117c");

const char *portugueseSayActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082d9aec");
const char *portugueseSystemActionText(unsigned int action, unsigned short *flags) __asm__("FUN_082da170");

const char *portugueseSayActionText(unsigned int action, unsigned short *flags)
{
    s_isDestinationFeminine = 0;
    int previous = s_sentenceKind;
    s_sentenceKind = 0;
    switch (action) {
    case 0:
    case 147:
        return emptyText;
    case 1:
        return daquiAPoucoCurva;
    case 2:
        return curva;
    case 3:
        return agoraCurva;
    case 4:
        return vemUmaCurva;
    case 5:
        s_sentenceKind = 1;
        return aoSairVire;
    case 6:
        s_sentenceKind = 1;
        return daquiAPoucoVire;
    case 7:
        s_sentenceKind = 1;
        return vire;
    case 8:
        return agora;
    case 9:
        if (previous != 1)
            return vire2;
        return argumentText;
    case 10:
        s_sentenceKind = 1;
        return aoSairVire;
    case 11:
        s_sentenceKind = 2;
        return aoSairSiga;
    case 12:
        s_sentenceKind = 6;
        return entreNaRua;
    case 13:
        s_sentenceKind = 6;
        return entreNaRua2;
    case 14:
        if (previous != 6)
            return entreNaRua;
        return naRua;
    case 15:
        s_sentenceKind = 2;
        return daquiAPoucoSiga;
    case 16:
        s_sentenceKind = 2;
        return daquiAPoucoSiga2;
    case 17:
        s_sentenceKind = 2;
        return siga;
    case 18:
        s_sentenceKind = 2;
        return siga2;
    case 19:
        s_sentenceKind = 2;
        return agoraSiga;
    case 20:
        s_sentenceKind = 2;
        return agoraSiga2;
    case 21:
        if (previous != 2)
            return siga3;
        return argumentText2;
    case 22:
        if (previous != 2)
            return siga4;
        return argumentText3;
    case 23:
    case 24:
        s_sentenceKind = 2;
        return daquiAPoucoSiga3;
    case 25:
    case 26:
        return continueNa;
    case 27:
    case 28:
        return agoraContinueNa;
    case 29:
    case 30:
        return continueNa2;
    case 64:
        s_sentenceKind = 2;
        return daquiAPoucoSiga4;
    case 65:
        s_sentenceKind = 2;
        return siga5;
    case 66:
        s_sentenceKind = 2;
        return agoraSiga3;
    case 67:
        if (previous != 2)
            return siga6;
        return argumentText4;
    case 68:
        s_sentenceKind = 2;
        return daquiAPoucoSiga4;
    case 69:
        s_sentenceKind = 2;
        return daquiAPoucoSiga2;
    case 70:
        s_sentenceKind = 2;
        return siga5;
    case 71:
        s_sentenceKind = 2;
        return siga2;
    case 72:
        s_sentenceKind = 2;
        return agoraSiga3;
    case 73:
        s_sentenceKind = 2;
        return agoraSiga2;
    case 74:
        if (previous != 2)
            return siga6;
        return argumentText4;
    case 75:
        if (previous != 2)
            return siga4;
        return argumentText3;
    case 48:
        s_sentenceKind = 2;
        return daquiAPoucoSiga4;
    case 49:
        s_sentenceKind = 2;
        return siga5;
    case 50:
        s_sentenceKind = 2;
        return agoraSiga3;
    case 51:
        if (previous != 2)
            return siga6;
        return argumentText4;
    case 31:
        s_sentenceKind = 5;
        return saia;
    case 33:
        s_sentenceKind = 6;
        return entreNaSaida;
    case 34:
        s_sentenceKind = 5;
        return agoraSaia;
    case 35:
        if (previous != 6)
            return entreNaSaida;
        return naSaida;
    case 36:
        if (previous != 5)
            return saia2;
        return argumentText4;
    case 37:
        return continueNaFaixaParalela;
    case 38:
        s_sentenceKind = 6;
        return naSaidaEntre;
    case 39:
        if (previous != 6)
            return naSaidaEntre;
        return naSaida2;
    case 88:
    case 89:
    case 90:
    case 91:
        return emptyText;
    case 40:
        return daquiAPoucoInverterAaMarcha;
    case 41:
    case 42:
        return sePossivelInverterAaMarcha;
    case 43:
        return inverterAaMarcha;
    case 44:
        return daquiAPoucoInverterAaMarcha;
    case 45:
        return inverterAaMarcha2;
    case 46:
        return agoraInverterAaMarcha;
    case 47:
        return inverterAaMarcha;
    case 60:
        return emptyText;
    case 61:
        s_sentenceKind = 6;
        if (s_isRightHandTraffic)
            return naRotunDaEntreNaEstradap;
        return naRotunDaEntreNaSaida;
    case 62:
        return agora2;
    case 63:
        return emptyText;
    case 52:
        return daquiAPoucoVemUmaRotunDap;
    case 53:
        s_sentenceKind = 6;
        if (s_isRightHandTraffic)
            return naRotunDaEntreNaEstradap;
        return naRotunDaEntreNaSaida;
    case 54:
        return agora2;
    case 55:
        return vemUmaRotunDap;
    case 82:
        return daquiAPoucoVemUmaRotunDap;
    case 83:
    case 84:
        s_sentenceKind = 5;
        return depoisDeTerContornadoDaRotunDaSaiap;
    case 85:
    case 86:
        s_sentenceKind = 5;
        return agoraDepoisDeTerContornadoDaRotunDaSaiap;
    case 87:
        return vemUmaRotunDap;
    case 76:
        return daquiAPoucoVemUmaPraca;
    case 77:
    case 78:
        return atravesseAaPraca;
    case 79:
    case 80:
        return agoraAtravesseAaPraca;
    case 81:
        return vemUmaPraca;
    case 92:
        return emptyText;
    case 93:
    case 94:
        return chegaraAo;
    case 95:
        return chegouAo;
    case 96:
        return emptyText;
    case 97:
        return daquiAPoucoAaTransversalE;
    case 98:
        return aaTransversalE;
    case 99:
        return aaTransversalE2;
    case 100:
        return aaTransversalE2;
    case 101:
        return daquiAPoucoVemUmaRotunDap;
    case 102:
        return aaRotunDaE;
    case 103:
        return aaRotunDaE2;
    case 104:
        return aaRotunDaE2;
    case 105:
        return daquiAPoucoVemUmaPraca;
    case 106:
        return aaPracaE;
    case 107:
        return aaPracaE2;
    case 108:
        return aaPracaE2;
    case 113:
        return daquiAPoucoBarco;
    case 114:
        return barco;
    case 115:
    case 116:
        return atencaoBarco;
    case 117:
        return daquiAPoucoRotaComPortagem;
    case 118:
        return rotaComPortagem;
    case 119:
    case 120:
        return atencaoRotaComPortagem;
    case 121:
        return daquiAPoucoComboioParaAutoMoveis;
    case 122:
        return comboioParaAutoMoveis;
    case 123:
    case 124:
        return atencaoComboioParaAutoMoveis;
    case 125:
        return emptyText;
    case 126:
        return sentidoDoTransitoDependenteDoHorario;
    case 127:
    case 128:
        return atencaoSentidoDoTransitoDependenteDoHorario;
    default:
        if (hasRouteGuidance(routeState())) {
            switch (action) {
            case 140:
                return daquiAPoucoChegaraAaUmaAreaSemRecomendacoes;
            case 141:
                return chegaraAaUmaAreaSemRecomendacoesDeConducaoPara;
            case 142:
                return agoraEstaAChegarAaUmaAreaSemRecomendacoes;
            case 143:
                return encontraSeNumaAreaSemRecomendacoesDeConducaoPara;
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
    rgTrace(s_errorTrace, zfsPorDSageactionDNichtBehandelt, 717, action);
    speechError(3, zfsSageactionNichtBehandelt);
    return 0;
}

const char *portugueseSystemActionText(unsigned int action, unsigned short *flags)
{
    switch (action) {
    case 0:
    case 74:
        return emptyText;
    case 1:
        return aaNavegacaoNaoSeEncontraActiva;
    case 2:
        return aaRotaEstaASerCalCuladap;
    case 3:
        return aaRotaEstaASerCalCuladaNovamenTep;
    case 4:
    case 5:
        return aaRotaEstaASerCalCuladaNovamenTe;
    case 6:
    case 7:
    case 8:
        return emptyText;
    case 9:
        return podemosPartir;
    case 10:
        return sigaAa;
    case 11:
        return continueNa3;
    case 12:
        return sigaAaSetaDeDireccaop;
    case 15:
        return portugueseSayActionText(95, flags);
    case 17:
    case 18:
        return emptyText;
    case 16:
        return ficaAquiPerto;
    case 19:
        return emptyText;
    case 20:
        return portugueseSayActionText(94, flags);
    case 13:
        return sigaAaPorAlgumTiempo;
    case 14:
        return sigaAa2;
    case 21:
        return sigaNaFaixaParalela;
    case 22:
        return eeContinuePela;
    case 23:
        return eeContinueNa;
    case 24:
        return eeContinueNa2;
    case 25:
        return paraAa;
    case 26:
        return paraAa2;
    case 27:
        s_isDestinationFeminine = 1;
        return eeLogoASeguirNovamenTe;
    case 28:
        s_isDestinationFeminine = 1;
        return eeLogoASeguir;
    case 29:
    case 31:
        s_isDestinationFeminine = 1;
        return eeDepoisNovamenTe;
    case 30:
    case 32:
        s_isDestinationFeminine = 1;
        return eeDepois;
    case 33:
        return paraOTunel;
    case 34:
        return naoEntreNoTunel;
    case 35:
        return paraAaPonte;
    case 36:
        return naoEntreNaPonte;
    case 37:
        return paraOAutoSilo;
    case 38:
        return paraOEstacionamento;
    case 39:
        return paraAaEstacaoDeServico;
    case 40:
        return paraAaBombaDeGasolina;
    case 41:
        return paraAaFaixaLateral;
    case 42:
        return utilizeOBarco;
    case 43:
        return atencaoRotaComPortagem2;
    case 44:
        return utilizeOComboioParaAutoMoveis;
    case 45:
        return oAutoSiloE;
    case 46:
        return oEstacionamentoE;
    case 47:
        return aaEstacaoDeServicoE;
    case 48:
        return depoisChegaraAo;
    case 49:
        return depoisFicaAquiPerto;
    case 50:
        return paraAaRuaDeDesTinop;
    case 51:
        return atencaoSentidoDoTransitoDependenteDoHorario;
    case 52:
        return atencaoZonaDePeoes;
    case 53:
        return atencaoPassagemLimitada;
    case 54:
        return chegadaPrevista;
    case 55:
        return atencaoRotaComBarco;
    case 56:
        return atencaoRotaComComboioParaAutoMoveis;
    case 57:
        return emptyText;
    case 58:
        return emptyText;
    case 59:
        return atencaoRotaComPortagem;
    case 60:
        return emptyText;
    case 61:
        return emptyText;
    case 62:
        return atencaoRotaComPassagemLimitada;
    case 63:
        return emptyText;
    case 64:
        return emptyText;
    case 65:
        return atencaoRotaSujeitaAaVignette;
    case 66:
        return atencaoRotaComEstradaFechadaSazonalmenTep;
    case 67:
        return naoEPossivelCalCularRotaSParaEste;
    case 68:
        return naoEPossivelCalCularRotaSComTodos;
    case 69:
        return introduzaOCdDeNavcd;
    case 70:
        return portugueseSayActionText(143, flags);
    case 71:
        return emptyText;
    case 72:
    case 73:
        return emptyText;
    }
    rgTrace(s_errorTrace, zfsPorDSysactionDNichtBehandelt, 936, action);
    speechError(3, zfsSysactionNichtBehandelt);
    return 0;
}
