/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSISound
extends DSIGlobal {
    public static final int VERSION_MAJOR = 8;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_LOWERINGENTERTAINMENT = 1;
    public static final int ATTR_VOLUME = 2;
    public static final int ATTR_TREBLE = 3;
    public static final int ATTR_BASS = 4;
    public static final int ATTR_BALANCE = 5;
    public static final int ATTR_FADER = 6;
    public static final int ATTR_SUBWOOFER = 7;
    public static final int ATTR_DYNSOUNDCONTROL = 8;
    public static final int ATTR_SURROUNDLEVEL = 9;
    public static final int ATTR_VOLUMELEVELING = 10;
    public static final int ATTR_SOUNDSET = 11;
    public static final int ATTR_INPUTGAINOFFSET = 12;
    public static final int ATTR_VOLUMERANGE = 13;
    public static final int ATTR_TREBLERANGE = 14;
    public static final int ATTR_BASSRANGE = 15;
    public static final int ATTR_BALANCERANGE = 16;
    public static final int ATTR_FADERRANGE = 17;
    public static final int ATTR_SUBWOOFERRANGE = 18;
    public static final int ATTR_SURRLEVELRANGE = 19;
    public static final int ATTR_VOLLEVELRANGE = 20;
    public static final int ATTR_MUTEPINSTATE = 21;
    public static final int ATTR_SOUNDSETLIST = 22;
    public static final int ATTR_ACTIVEAMPLIFIERS = 23;
    public static final int ATTR_CURRENTCONNECTION = 24;
    public static final int AUDIOCONNECTION_UNDEFINED = 0;
    public static final int AUDIOCONNECTION_RELEASEALL = 1;
    public static final int AUDIOCONNECTION_WILDCARD = 2;
    public static final int AUDIOCONNECTION_MUTE_MMISTANDBY = 3;
    public static final int AUDIOCONNECTION_SRCAPSANN = 4;
    public static final int AUDIOCONNECTION_VOLUMELOCK = 5;
    public static final int AUDIOCONNECTION_MUTE_THEFTPROTECTION = 6;
    public static final int AUDIOCONNECTION_MUTE_DOWNLOADMENU = 7;
    public static final int AUDIOCONNECTION_MUTE_ENT = 8;
    public static final int AUDIOCONNECTION_MUTE_ENT_MUHP = 9;
    public static final int AUDIOCONNECTION_MUTE_ENT_HP1 = 10;
    public static final int AUDIOCONNECTION_MUTE_ENT_HP2 = 11;
    public static final int AUDIOCONNECTION_AMFM_UKW_AMP = 12;
    public static final int AUDIOCONNECTION_AMFM_LW_AMP = 13;
    public static final int AUDIOCONNECTION_AMFM_MW_AMP = 14;
    public static final int AUDIOCONNECTION_RUAUX_AMP = 15;
    public static final int AUDIOCONNECTION_MUAUX_AMP = 16;
    public static final int AUDIOCONNECTION_MUAUXADAPT_AMP = 17;
    public static final int AUDIOCONNECTION_MUCD_AMP = 18;
    public static final int AUDIOCONNECTION_MUDVD_AMP = 19;
    public static final int AUDIOCONNECTION_MUMFP_AMP = 20;
    public static final int AUDIOCONNECTION_MUBTDEVICE_AMP = 21;
    public static final int AUDIOCONNECTION_CDC_AMP = 22;
    public static final int AUDIOCONNECTION_DVDC_AMP = 23;
    public static final int AUDIOCONNECTION_DVDC_CDA_AMP = 24;
    public static final int AUDIOCONNECTION_MDC_AMP = 25;
    public static final int AUDIOCONNECTION_DAB_AMP = 26;
    public static final int AUDIOCONNECTION_DVBT_AMP = 27;
    public static final int AUDIOCONNECTION_SDARS_AMP = 28;
    public static final int AUDIOCONNECTION_TV_AMP = 29;
    public static final int AUDIOCONNECTION_TIM_AMP = 30;
    public static final int AUDIOCONNECTION_AMFM_TA = 31;
    public static final int AUDIOCONNECTION_DAB_TA = 32;
    public static final int AUDIOCONNECTION_AMFM_PTY31 = 33;
    public static final int AUDIOCONNECTION_DAB_PTY31 = 34;
    public static final int AUDIOCONNECTION_AMFM_UKW_MUHP = 35;
    public static final int AUDIOCONNECTION_AMFM_LW_MUHP = 36;
    public static final int AUDIOCONNECTION_AMFM_MW_MUHP = 37;
    public static final int AUDIOCONNECTION_RUAUXIN_MUHP = 38;
    public static final int AUDIOCONNECTION_MUAUX_MUHP = 39;
    public static final int AUDIOCONNECTION_MUCD_MUHP = 40;
    public static final int AUDIOCONNECTION_MUDVD_MUHP = 41;
    public static final int AUDIOCONNECTION_MUMFP_MUHP = 42;
    public static final int AUDIOCONNECTION_MUBTDEVICE_MUHP = 43;
    public static final int AUDIOCONNECTION_SRCCDC20_MUHP = 44;
    public static final int AUDIOCONNECTION_DVDC_MUHP = 45;
    public static final int AUDIOCONNECTION_MDC_MUHP = 46;
    public static final int AUDIOCONNECTION_DAB_MUHP = 47;
    public static final int AUDIOCONNECTION_DVBT_MUHP = 48;
    public static final int AUDIOCONNECTION_SDARS_MUHP = 49;
    public static final int AUDIOCONNECTION_TV_MUHP = 50;
    public static final int AUDIOCONNECTION_AMFM_UKW_HP1 = 51;
    public static final int AUDIOCONNECTION_AMFM_LW_HP1 = 52;
    public static final int AUDIOCONNECTION_AMFM_MW_HP1 = 53;
    public static final int AUDIOCONNECTION_RUAUXIN_HP1 = 54;
    public static final int AUDIOCONNECTION_MUAUX_HP1 = 55;
    public static final int AUDIOCONNECTION_MUCD_HP1 = 56;
    public static final int AUDIOCONNECTION_MUDVD_HP1 = 57;
    public static final int AUDIOCONNECTION_MUMFP_HP1 = 58;
    public static final int AUDIOCONNECTION_MUBTDEVICE_HP1 = 59;
    public static final int AUDIOCONNECTION_SRCCDC20_HP1 = 60;
    public static final int AUDIOCONNECTION_DVDC_HP1 = 61;
    public static final int AUDIOCONNECTION_MDC_HP1 = 62;
    public static final int AUDIOCONNECTION_DAB_HP1 = 63;
    public static final int AUDIOCONNECTION_DVBT_HP1 = 64;
    public static final int AUDIOCONNECTION_SDARS_HP1 = 65;
    public static final int AUDIOCONNECTION_TV_HP1 = 66;
    public static final int AUDIOCONNECTION_AMFM_UKW_HP2 = 67;
    public static final int AUDIOCONNECTION_AMFM_LW_HP2 = 68;
    public static final int AUDIOCONNECTION_AMFM_MW_HP2 = 69;
    public static final int AUDIOCONNECTION_RUAUXIN_HP2 = 70;
    public static final int AUDIOCONNECTION_MUAUX_HP2 = 71;
    public static final int AUDIOCONNECTION_MUCD_HP2 = 72;
    public static final int AUDIOCONNECTION_MUDVD_HP2 = 73;
    public static final int AUDIOCONNECTION_MUMFP_HP2 = 74;
    public static final int AUDIOCONNECTION_MUBTDEVICE_HP2 = 75;
    public static final int AUDIOCONNECTION_SRCCDC20_HP2 = 76;
    public static final int AUDIOCONNECTION_DVDC_HP2 = 77;
    public static final int AUDIOCONNECTION_MDC_HP2 = 78;
    public static final int AUDIOCONNECTION_DAB_HP2 = 79;
    public static final int AUDIOCONNECTION_DVBT_HP2 = 80;
    public static final int AUDIOCONNECTION_SDARS_HP2 = 81;
    public static final int AUDIOCONNECTION_TV_HP2 = 82;
    public static final int AUDIOCONNECTION_MENUSRCNAVTTSANN = 83;
    public static final int AUDIOCONNECTION_MENUSRCTAANN = 84;
    public static final int AUDIOCONNECTION_MENUSRCTADABANN = 85;
    public static final int AUDIOCONNECTION_MENUSRCSDSTTSANN = 86;
    public static final int AUDIOCONNECTION_MENUSRCTELRINGERTONE = 87;
    public static final int AUDIOCONNECTION_MENUSRCTELRINGERTONEBT = 88;
    public static final int AUDIOCONNECTION_MENUSRCTELGSM = 89;
    public static final int AUDIOCONNECTION_MENUSRCTELBT = 90;
    public static final int AUDIOCONNECTION_MENUSRCMP3RINGER = 91;
    public static final int AUDIOCONNECTION_MENUSRCSYSANN = 92;
    public static final int AUDIOCONNECTION_MENUSRCWARNANN = 93;
    public static final int AUDIOCONNECTION_MENUSRCAPSANN = 94;
    public static final int AUDIOCONNECTION_SRCMP3RINGER = 95;
    public static final int AUDIOCONNECTION_MUTEPIN = 96;
    public static final int AUDIOCONNECTION_RULINEIN_SNKAMPANN1 = 97;
    public static final int AUDIOCONNECTION_TELRINGERTONE = 98;
    public static final int AUDIOCONNECTION_SRCTELANN1_SNKAMPANN1 = 99;
    public static final int AUDIOCONNECTION_TELEPHONY_GSM = 100;
    public static final int AUDIOCONNECTION_MUTE_SRCTELANN1 = 101;
    public static final int AUDIOCONNECTION_MUTE_TELEPHONY_GSM = 102;
    public static final int AUDIOCONNECTION_TELRINGERTONEBT = 103;
    public static final int AUDIOCONNECTION_SRCTELBTANN1_SNKAMPANN1 = 104;
    public static final int AUDIOCONNECTION_TELEPHONY_BT = 105;
    public static final int AUDIOCONNECTION_MUTE_SRCTELBTANN1 = 106;
    public static final int AUDIOCONNECTION_MUTE_TELEPHONY_BT = 107;
    public static final int AUDIOCONNECTION_BTHEADSET1 = 108;
    public static final int AUDIOCONNECTION_BTHEADSET2 = 109;
    public static final int AUDIOCONNECTION_BTHS1 = 110;
    public static final int AUDIOCONNECTION_BTHS2 = 111;
    public static final int AUDIOCONNECTION_SRCSDSTTSANN_SNKAMPANN1 = 112;
    public static final int AUDIOCONNECTION_SDS = 113;
    public static final int AUDIOCONNECTION_SRCNAVTTSTMC = 114;
    public static final int AUDIOCONNECTION_SRCNAVTTSTMC_NO_TEL = 115;
    public static final int AUDIOCONNECTION_SRCNAVTTSANN_SNKAMPANN2 = 116;
    public static final int AUDIOCONNECTION_SRCNAVTTSANN_NO_TEL = 117;
    public static final int AUDIOCONNECTION_NAVTMC = 118;
    public static final int AUDIOCONNECTION_NAVTMC_NO_TEL = 119;
    public static final int AUDIOCONNECTION_SRCSYSANN3_PRIO2 = 120;
    public static final int AUDIOCONNECTION_SRCSYSANN3_WARN = 121;
    public static final int DSP_HIGH = 0;
    public static final int RU_BASIC = 1;
    public static final int RU_STD = 2;
    public static final int BO_D3 = 3;
    public static final int BO_LEAR = 4;
    public static final int B8_LEAR = 5;
    public static final int BO_Q7 = 6;
    public static final int BO_Q5 = 7;
    public static final int DSP_UNKNOWN = 8;
    public static final int SOUNDSET_NORMAL = 0;
    public static final int SOUNDSET_FRONT = 1;
    public static final int SOUNDSET_REAR = 2;
    public static final int SOUNDSET_SURROUND_FRONT = 3;
    public static final int SOUNDSET_SURROUND_REAR = 4;
    public static final int SOUNDSET_ALL = 5;
    public static final int SOUNDSET_SYMMETRIC = 6;
    public static final int SOUNDSET_DRIVER = 7;
    public static final int SOUNDSET_SHOWROOM_MODE = 8;
    public static final int SOUNDSET_SURROUND_NORMAL = 9;
    public static final int SOUNDSET_SURROUND_DRIVER = 10;
    public static final int SOUNDSET_SURROUND_ALL = 11;
    public static final int LOWERINGENTERTTYPE_NT_NAV = 0;
    public static final int LOWERINGENTERTTYPE_NT_APS = 1;
    public static final short RT_SETVOLUME = 1000;
    public static final short RT_GETVOLUME = 1001;
    public static final short RT_INCREASEVOLUME = 1002;
    public static final short RT_DECREASEVOLUME = 1003;
    public static final short RT_SETBASS = 1004;
    public static final short RT_GETBASS = 1005;
    public static final short RT_INCREASEBASS = 1006;
    public static final short RT_DECREASEBASS = 1007;
    public static final short RT_SETTREBLE = 1008;
    public static final short RT_GETTREBLE = 1009;
    public static final short RT_INCREASETREBLE = 1010;
    public static final short RT_DECREASETREBLE = 1011;
    public static final short RT_SETFADER = 1012;
    public static final short RT_GETFADER = 1013;
    public static final short RT_INCREASEFADER = 1014;
    public static final short RT_DECREASEFADER = 1015;
    public static final short RT_SETBALANCE = 1016;
    public static final short RT_GETBALANCE = 1017;
    public static final short RT_INCREASEBALANCE = 1018;
    public static final short RT_DECREASEBALANCE = 1019;
    public static final short RT_SETSUBWOOFER = 1020;
    public static final short RT_GETSUBWOOFER = 1021;
    public static final short RT_SETSURROUNDLEVEL = 1022;
    public static final short RT_GETSURROUNDLEVEL = 1023;
    public static final short RT_SETVOLUMELEVELING = 1024;
    public static final short RT_GETVOLUMELEVELING = 1025;
    public static final short RT_SETSOUNDSET = 1026;
    public static final short RT_GETSOUNDSET = 1027;
    public static final short RT_SETDYNSOUNDCONTROL = 1028;
    public static final short RT_GETDYNSOUNDCONTROL = 1029;
    public static final short RT_SETINPUTGAINOFFSET = 1030;
    public static final short RT_GETINPUTGAINOFFSET = 1031;
    public static final short RT_SETLOWERINGENTERTAINMENT = 1032;
    public static final short RT_GETLOWERINGENTERTAINMENT = 1033;
    public static final short RT_REVERTTOFACTORYSETTINGS = 1034;
    public static final short RT_GETMENUVOLUMERANGE = 1035;
    public static final short RT_GETINPUTGAINOFFSETRANGE = 1036;
    public static final short RT_SETSURROUNDONOFF = 1037;
    public static final short RT_GETMENUVOLENTRANGE = 1038;
    public static final short RT_CREATEEXPORTFILE = 1039;
    public static final short RT_IMPORTFILE = 1040;
    public static final short RP_MENUVOLUMERANGE = 2000;
    public static final short RP_INPUTGAINOFFSETRANGE = 2001;
    public static final short RP_SURROUNDONOFF = 2002;
    public static final short RP_MENUVOLENTRANGE = 2003;
    public static final short RP_UPDATECREATEEXPORTFILE = 2004;
    public static final short RP_UPDATEIMPORTFILE = 2005;

    public void setVolume(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getVolume(int var1) throws DSINonFatalException, DSIFatalException;

    public void increaseVolume(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void decreaseVolume(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void setBass(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getBass(int var1) throws DSINonFatalException, DSIFatalException;

    public void increaseBass(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void decreaseBass(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void setTreble(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getTreble(int var1) throws DSINonFatalException, DSIFatalException;

    public void increaseTreble(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void decreaseTreble(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void setFader(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getFader(int var1) throws DSINonFatalException, DSIFatalException;

    public void increaseFader(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void decreaseFader(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void setBalance(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getBalance(int var1) throws DSINonFatalException, DSIFatalException;

    public void increaseBalance(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void decreaseBalance(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void setSubwoofer(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getSubwoofer(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSurroundLevel(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getSurroundLevel(int var1) throws DSINonFatalException, DSIFatalException;

    public void setVolumeLeveling(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getVolumeLeveling(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSoundSet(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void getSoundSet(int var1) throws DSINonFatalException, DSIFatalException;

    public void setDynSoundControl(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getDynSoundControl(int var1) throws DSINonFatalException, DSIFatalException;

    public void setInputGainOffset(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void getInputGainOffset(int var1) throws DSINonFatalException, DSIFatalException;

    public void setLoweringEntertainment(int var1, int var2, short var3) throws DSINonFatalException, DSIFatalException;

    public void getLoweringEntertainment(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void revertToFactorySettings(int var1) throws DSINonFatalException, DSIFatalException;

    public void getMenuVolumeRange(int var1) throws DSINonFatalException, DSIFatalException;

    public void getInputGainOffsetRange(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSurroundOnOff(int var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void getMenuVolEntRange(int var1) throws DSINonFatalException, DSIFatalException;

    public void createExportFile(String var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void importFile(String var1, int var2) throws DSINonFatalException, DSIFatalException;
}

