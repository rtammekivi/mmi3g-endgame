/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
enum AudioSource {
    SRC_FOREGROUND = -3,
    SRC_INVALID,
    SRC_ALL,
    SRC_MUTE,
    SRC_TUNER_TA,
    SRC_TUNER_FM_PTY31 = 3,
    SRC_TUNER_FM_TIM = 5,
    SRC_TUNER_FM,
    SRC_TUNER_LW,
    SRC_TUNER_MW,
    SRC_TUNER_DAB_TA = 11,
    SRC_TUNER_DAB_PTY31 = 13,
    SRC_TUNER_DAB_PTY31_NOTEL,
    SRC_TUNER_DAB,
    SRC_TUNER_SDARS,
    SRC_CDA,
    SRC_CDA_MC,
    SRC_CDC,
    SRC_DVD,
    SRC_DVD20E,
    SRC_DVD51E,
    SRC_AF_MC = 26,
    SRC_AUXIN,
    SRC_AUXIN51E,
    SRC_TEL_RINGING = 36,
    SRC_MP3_RINGING,
    SRC_BT_RINGING,
    SRC_TEL_NAD = 44,
    SRC_TEL_NAD_HANDSET,
    SRC_TEL_BT,
    SRC_TEL_BT_HANDSET,
    SRC_AMP_REF = 50,
    SRC_TV,
    SRC_DVBT,
    SRC_NAVTTS_NOTEL = 54,
    SRC_NAVTTS,
    SRC_NAVTMC_NOTEL,
    SRC_NAVTMC,
    SRC_SDSTTS,
    SRC_APS,
    SRC_MENU_SDS,
    SRC_MENU_TEL,
    SRC_MENU_NAV,
    SRC_MENU_TA_AMFM,
    SRC_MENU_TA_DAB,
    SRC_MENU_TEL_BT = 66,
    SRC_MENU_TEL_RINGING,
    SRC_MENU_MP3_RINGING,
    SRC_MENU_BT_RINGING,
    SRC_MENU_SYSANN,
    SRC_MENU_WARNANN,
    SRC_VOLUMELOCK,
    SRC_SYSANN_WARN = 74,
    SRC_SYSANN_PRIO2,
    SRC_MUTE_MMISTANDBY = 79,
    SRC_MUTE_DOWNLOADMENU,
    SRC_MUTE_THEFT,
    SRC_DVDC,
    SRC_DVDC20E,
    SRC_DVDC51E,
    SRC_MDC,
    SRC_BTDEV = 89,
    SRC_MUFP,
    SRC_MUOUT_RUAMFM_TA_NOTEL,
    SRC_MUOUT_RUDAB_TA_NOTEL,
    SRC_MUOUT_RUAMFM_PTY31_NOTEL,
    SRC_MUOUT_RUAMFM_MENU = 95,
    SRC_MUOUT_RUDAB_MENU,
    SRC_MUOUT_CD,
    SRC_MUOUT_FP,
    SRC_MUOUT_AUXIN,
    SRC_MUOUT_BT,
    SRC_MUOUT_DVDC,
    SRC_MUOUT_TV,
    SRC_MUOUT_SDARS,
    SRC_MUOUT_MDC,
    SRC_MUOUT_RUDAB,
    SRC_MUOUT_CDC,
    SRC_MUOUT_RUAUX,
    SRC_MUOUT_RUMW,
    SRC_MUOUT_RULW,
    SRC_MUOUT_RUUKW,
    SRC_MUOUT51_RUMW,
    SRC_MUOUT51_RULW,
    SRC_MUOUT51_RUUKW,
    SRC_MUOUT51_TIM,
    SRC_MUOUT51_RUAUX,
    SRC_MUOUT51_CDC,
    SRC_MUOUT51_DAB,
    SRC_MUOUT51_DVBT,
    SRC_MUOUT51_DVDC,
    SRC_MUOUT51_MDC,
    SRC_MUOUT51_SDARS,
    SRC_MUOUT51_TV,
    SRC_MUOUT51_BT,
    SRC_DVDCBB = 145,
    SRC_DVDBB,
    SRC_CDCBB,
    SRC_MP3BB,
    SRC_RUAUX,
    SRC_RULINEIN,
    SRC_NAVTTSTMC_NOTEL = 157,
    SRC_NAVTTSTMC,
    SRC_MUTEPIN_SECURITY,
    SRC_MUTEPIN_NORMAL2G,
    SRC_MUTEPIN_NORMAL,
    SRC_RELEASE_ALL,
    SRC_MUAUXADAPT51,
    SRC_MUAUXADAPT20,
    SRC_SRCDVDC51E_CDA,
    SRC_MENU_APSANN
};

extern const char textDvd51e[] __asm__("s_094e1b50");
extern const char textDvdc51e[] __asm__("s_094e1b5c");
extern const char textMute[] __asm__("s_094e1b6c");
extern const char textTelNad[] __asm__("s_094e1b78");
extern const char textRulinein[] __asm__("s_094e1b88");
extern const char textAmpRef[] __asm__("s_094e1b98");
extern const char textTelBt[] __asm__("s_094e1ba8");
extern const char textAps[] __asm__("s_094e1bb4");
extern const char textVolumelock[] __asm__("s_094e1bc0");
extern const char textTelNadHandset[] __asm__("s_094e1bd0");
extern const char textSysannWarn[] __asm__("s_094e1be8");
extern const char textSysannPrio2[] __asm__("s_094e1bfc");
extern const char textDvdbb[] __asm__("s_094e1c10");
extern const char textCdcbb[] __asm__("s_094e1c1c");
extern const char textMp3bb[] __asm__("s_094e1c28");
extern const char textDvdcbb[] __asm__("s_094e1c34");
extern const char textNavttsNotel[] __asm__("s_094e1c40");
extern const char textSdstts[] __asm__("s_094e1c54");
extern const char textNavtts[] __asm__("s_094e1c60");
extern const char textMenuSds[] __asm__("s_094e1c6c");
extern const char textMenuTel[] __asm__("s_094e1c7c");
extern const char textMenuNav[] __asm__("s_094e1c8c");
extern const char textMenuSysann[] __asm__("s_094e1c9c");
extern const char textNavtmcNotel[] __asm__("s_094e1cb0");
extern const char textNavtmc[] __asm__("s_094e1cc4");
extern const char textMenuTelRinging[] __asm__("s_094e1cd0");
extern const char textMenuTelBt[] __asm__("s_094e1ce8");
extern const char textTelBtHandset[] __asm__("s_094e1cfc");
extern const char textMuteMmistandby[] __asm__("s_094e1d10");
extern const char textTelRinging[] __asm__("s_094e1d28");
extern const char textCdaMc[] __asm__("s_094e1d3c");
extern const char textAfMc[] __asm__("s_094e1d48");
extern const char textAuxin51e[] __asm__("s_094e1d54");
extern const char textCda[] __asm__("s_094e1d64");
extern const char textMufp[] __asm__("s_094e1d70");
extern const char textAuxin[] __asm__("s_094e1d7c");
extern const char textMuoutCd[] __asm__("s_094e1d88");
extern const char textMuoutFp[] __asm__("s_094e1d98");
extern const char textMuoutAuxin[] __asm__("s_094e1da8");
extern const char textMuteDownloadmenu[] __asm__("s_094e1dbc");
extern const char textReleaseAll[] __asm__("s_094e1dd4");
extern const char textMuout51Bt[] __asm__("s_094e1de8");
extern const char textBtdev[] __asm__("s_094e1df8");
extern const char textTv[] __asm__("s_094e1e04");
extern const char textDvbt[] __asm__("s_094e1e0c");
extern const char textTunerSdars[] __asm__("s_094e1e18");
extern const char textTunerFm[] __asm__("s_094e1e2c");
extern const char textTunerDab[] __asm__("s_094e1e3c");
extern const char textDvdc20e[] __asm__("s_094e1e4c");
extern const char textMdc[] __asm__("s_094e1e5c");
extern const char textCdc[] __asm__("s_094e1e68");
extern const char textDvdc[] __asm__("s_094e1e74");
extern const char textTunerLw[] __asm__("s_094e1e80");
extern const char textTunerMw[] __asm__("s_094e1e90");
extern const char textRuaux[] __asm__("s_094e1ea0");
extern const char textBtRinging[] __asm__("s_094e1eac");
extern const char textMenuBtRinging[] __asm__("s_094e1ebc");
extern const char textMenuMp3Ringing[] __asm__("s_094e1ed4");
extern const char textMp3Ringing[] __asm__("s_094e1eec");
extern const char textMenuWarnann[] __asm__("s_094e1f00");
extern const char textTunerFmTim[] __asm__("s_094e1f14");
extern const char textMuout51Ruukw[] __asm__("s_094e1f28");
extern const char textMuout51Rulw[] __asm__("s_094e1f3c");
extern const char textMuout51Rumw[] __asm__("s_094e1f50");
extern const char textMuout51Tim[] __asm__("s_094e1f64");
extern const char textMuout51Ruaux[] __asm__("s_094e1f78");
extern const char textMuout51Cdc[] __asm__("s_094e1f8c");
extern const char textMuout51Dab[] __asm__("s_094e1fa0");
extern const char textMuout51Dvbt[] __asm__("s_094e1fb4");
extern const char textMuout51Dvdc[] __asm__("s_094e1fc8");
extern const char textMuout51Mdc[] __asm__("s_094e1fdc");
extern const char textMuout51Sdars[] __asm__("s_094e1ff0");
extern const char textMuout51Tv[] __asm__("s_094e2004");
extern const char textMuoutRuamfmTaNotel[] __asm__("s_094e2014");
extern const char textMuoutRudabTaNotel[] __asm__("s_094e2030");
extern const char textMuoutRuamfmPty31Notel[] __asm__("s_094e204c");
extern const char textTunerDabPty31Notel[] __asm__("s_094e206c");
extern const char textMuteTheft[] __asm__("s_094e2088");
extern const char textMuoutBt[] __asm__("s_094e2098");
extern const char textMuoutTv[] __asm__("s_094e20a8");
extern const char textMuoutSdars[] __asm__("s_094e20b8");
extern const char textMuoutMdc[] __asm__("s_094e20cc");
extern const char textMuoutDvdc[] __asm__("s_094e20dc");
extern const char textMuoutRudab[] __asm__("s_094e20ec");
extern const char textMuoutCdc[] __asm__("s_094e2100");
extern const char textMuoutRuaux[] __asm__("s_094e2110");
extern const char textMuoutRumw[] __asm__("s_094e2124");
extern const char textMuoutRulw[] __asm__("s_094e2134");
extern const char textMuoutRuukw[] __asm__("s_094e2144");
extern const char textNavttstmcNotel[] __asm__("s_094e2158");
extern const char textNavttstmc[] __asm__("s_094e2170");
extern const char textMutepinNormal[] __asm__("s_094e2180");
extern const char textMutepinNormal2g[] __asm__("s_094e2194");
extern const char textMutepinSecurity[] __asm__("s_094e21ac");
extern const char textMuoutRuamfmMenu[] __asm__("s_094e21c4");
extern const char textMuoutRudabMenu[] __asm__("s_094e21dc");
extern const char textDvd[] __asm__("s_094e21f4");
extern const char textDvd20e[] __asm__("s_094e2200");
extern const char textTunerTa[] __asm__("s_094e220c");
extern const char textTunerDabTa[] __asm__("s_094e221c");
extern const char textTunerFmPty31[] __asm__("s_094e2230");
extern const char textTunerDabPty31[] __asm__("s_094e2244");
extern const char textMenuTaAmfm[] __asm__("s_094e225c");
extern const char textMenuTaDab[] __asm__("s_094e2270");
extern const char textMuauxadapt51[] __asm__("s_094e2284");
extern const char textMuauxadapt20[] __asm__("s_094e2298");
extern const char textSrcdvdc51eCda[] __asm__("s_094e22ac");
extern const char textMenuApsann[] __asm__("s_094e22c0");
extern const char textInvalid[] __asm__("s_094e22d4");
extern const char textForeground[] __asm__("s_094e22e4");
extern const char textAll[] __asm__("s_094e22f4");
extern const char textNoString[] __asm__("s_094e2300");

const char *sourceName(int source) __asm__("FUN_083816d8");

const char *sourceName(int source)
{
    switch (source) {
    case SRC_DVD51E:
        return textDvd51e;
    case SRC_DVDC51E:
        return textDvdc51e;
    case SRC_MUTE:
        return textMute;
    case SRC_TEL_NAD:
        return textTelNad;
    case SRC_RULINEIN:
        return textRulinein;
    case SRC_AMP_REF:
        return textAmpRef;
    case SRC_TEL_BT:
        return textTelBt;
    case SRC_APS:
        return textAps;
    case SRC_VOLUMELOCK:
        return textVolumelock;
    case SRC_TEL_NAD_HANDSET:
        return textTelNadHandset;
    case SRC_SYSANN_WARN:
        return textSysannWarn;
    case SRC_SYSANN_PRIO2:
        return textSysannPrio2;
    case SRC_DVDBB:
        return textDvdbb;
    case SRC_CDCBB:
        return textCdcbb;
    case SRC_MP3BB:
        return textMp3bb;
    case SRC_DVDCBB:
        return textDvdcbb;
    case SRC_NAVTTS_NOTEL:
        return textNavttsNotel;
    case SRC_SDSTTS:
        return textSdstts;
    case SRC_NAVTTS:
        return textNavtts;
    case SRC_MENU_SDS:
        return textMenuSds;
    case SRC_MENU_TEL:
        return textMenuTel;
    case SRC_MENU_NAV:
        return textMenuNav;
    case SRC_MENU_SYSANN:
        return textMenuSysann;
    case SRC_NAVTMC_NOTEL:
        return textNavtmcNotel;
    case SRC_NAVTMC:
        return textNavtmc;
    case SRC_MENU_TEL_RINGING:
        return textMenuTelRinging;
    case SRC_MENU_TEL_BT:
        return textMenuTelBt;
    case SRC_TEL_BT_HANDSET:
        return textTelBtHandset;
    case SRC_MUTE_MMISTANDBY:
        return textMuteMmistandby;
    case SRC_TEL_RINGING:
        return textTelRinging;
    case SRC_CDA_MC:
        return textCdaMc;
    case SRC_AF_MC:
        return textAfMc;
    case SRC_AUXIN51E:
        return textAuxin51e;
    case SRC_CDA:
        return textCda;
    case SRC_MUFP:
        return textMufp;
    case SRC_AUXIN:
        return textAuxin;
    case SRC_MUOUT_CD:
        return textMuoutCd;
    case SRC_MUOUT_FP:
        return textMuoutFp;
    case SRC_MUOUT_AUXIN:
        return textMuoutAuxin;
    case SRC_MUTE_DOWNLOADMENU:
        return textMuteDownloadmenu;
    case SRC_RELEASE_ALL:
        return textReleaseAll;
    case SRC_MUOUT51_BT:
        return textMuout51Bt;
    case SRC_BTDEV:
        return textBtdev;
    case SRC_TV:
        return textTv;
    case SRC_DVBT:
        return textDvbt;
    case SRC_TUNER_SDARS:
        return textTunerSdars;
    case SRC_TUNER_FM:
        return textTunerFm;
    case SRC_TUNER_DAB:
        return textTunerDab;
    case SRC_DVDC20E:
        return textDvdc20e;
    case SRC_MDC:
        return textMdc;
    case SRC_CDC:
        return textCdc;
    case SRC_DVDC:
        return textDvdc;
    case SRC_TUNER_LW:
        return textTunerLw;
    case SRC_TUNER_MW:
        return textTunerMw;
    case SRC_RUAUX:
        return textRuaux;
    case SRC_BT_RINGING:
        return textBtRinging;
    case SRC_MENU_BT_RINGING:
        return textMenuBtRinging;
    case SRC_MENU_MP3_RINGING:
        return textMenuMp3Ringing;
    case SRC_MP3_RINGING:
        return textMp3Ringing;
    case SRC_MENU_WARNANN:
        return textMenuWarnann;
    case SRC_TUNER_FM_TIM:
        return textTunerFmTim;
    case SRC_MUOUT51_RUUKW:
        return textMuout51Ruukw;
    case SRC_MUOUT51_RULW:
        return textMuout51Rulw;
    case SRC_MUOUT51_RUMW:
        return textMuout51Rumw;
    case SRC_MUOUT51_TIM:
        return textMuout51Tim;
    case SRC_MUOUT51_RUAUX:
        return textMuout51Ruaux;
    case SRC_MUOUT51_CDC:
        return textMuout51Cdc;
    case SRC_MUOUT51_DAB:
        return textMuout51Dab;
    case SRC_MUOUT51_DVBT:
        return textMuout51Dvbt;
    case SRC_MUOUT51_DVDC:
        return textMuout51Dvdc;
    case SRC_MUOUT51_MDC:
        return textMuout51Mdc;
    case SRC_MUOUT51_SDARS:
        return textMuout51Sdars;
    case SRC_MUOUT51_TV:
        return textMuout51Tv;
    case SRC_MUOUT_RUAMFM_TA_NOTEL:
        return textMuoutRuamfmTaNotel;
    case SRC_MUOUT_RUDAB_TA_NOTEL:
        return textMuoutRudabTaNotel;
    case SRC_MUOUT_RUAMFM_PTY31_NOTEL:
        return textMuoutRuamfmPty31Notel;
    case SRC_TUNER_DAB_PTY31_NOTEL:
        return textTunerDabPty31Notel;
    case SRC_MUTE_THEFT:
        return textMuteTheft;
    case SRC_MUOUT_BT:
        return textMuoutBt;
    case SRC_MUOUT_TV:
        return textMuoutTv;
    case SRC_MUOUT_SDARS:
        return textMuoutSdars;
    case SRC_MUOUT_MDC:
        return textMuoutMdc;
    case SRC_MUOUT_DVDC:
        return textMuoutDvdc;
    case SRC_MUOUT_RUDAB:
        return textMuoutRudab;
    case SRC_MUOUT_CDC:
        return textMuoutCdc;
    case SRC_MUOUT_RUAUX:
        return textMuoutRuaux;
    case SRC_MUOUT_RUMW:
        return textMuoutRumw;
    case SRC_MUOUT_RULW:
        return textMuoutRulw;
    case SRC_MUOUT_RUUKW:
        return textMuoutRuukw;
    case SRC_NAVTTSTMC_NOTEL:
        return textNavttstmcNotel;
    case SRC_NAVTTSTMC:
        return textNavttstmc;
    case SRC_MUTEPIN_NORMAL:
        return textMutepinNormal;
    case SRC_MUTEPIN_NORMAL2G:
        return textMutepinNormal2g;
    case SRC_MUTEPIN_SECURITY:
        return textMutepinSecurity;
    case SRC_MUOUT_RUAMFM_MENU:
        return textMuoutRuamfmMenu;
    case SRC_MUOUT_RUDAB_MENU:
        return textMuoutRudabMenu;
    case SRC_DVD:
        return textDvd;
    case SRC_DVD20E:
        return textDvd20e;
    case SRC_TUNER_TA:
        return textTunerTa;
    case SRC_TUNER_DAB_TA:
        return textTunerDabTa;
    case SRC_TUNER_FM_PTY31:
        return textTunerFmPty31;
    case SRC_TUNER_DAB_PTY31:
        return textTunerDabPty31;
    case SRC_MENU_TA_AMFM:
        return textMenuTaAmfm;
    case SRC_MENU_TA_DAB:
        return textMenuTaDab;
    case SRC_MUAUXADAPT51:
        return textMuauxadapt51;
    case SRC_MUAUXADAPT20:
        return textMuauxadapt20;
    case SRC_SRCDVDC51E_CDA:
        return textSrcdvdc51eCda;
    case SRC_MENU_APSANN:
        return textMenuApsann;
    case SRC_INVALID:
        return textInvalid;
    case SRC_FOREGROUND:
        return textForeground;
    case SRC_ALL:
        return textAll;
    default:
        return textNoString;
    }
}
