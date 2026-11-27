/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tts;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSITTS
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_AUDIOREQUEST = 1;
    public static final int ATTR_LANGUAGE = 2;
    public static final int ATTR_VOICE = 3;
    public static final int ATTR_VOLUME = 4;
    public static final int ATTR_SPEED = 5;
    public static final int ATTR_PITCH = 6;
    public static final int ATTR_AVAILABLELANGUAGES = 7;
    public static final int ATTR_VOICELIST = 8;
    public static final int ATTR_MINVOLUME = 9;
    public static final int ATTR_MAXVOLUME = 10;
    public static final int ATTR_MINSPEED = 11;
    public static final int ATTR_MAXSPEED = 12;
    public static final int ATTR_MINPITCH = 13;
    public static final int ATTR_MAXPITCH = 14;
    public static final int ROLENAME_TTS1 = 1;
    public static final int ROLENAME_TTS2 = 2;
    public static final int ROLENAME_TMC_SDS_SMS = 3;
    public static final int ROLENAME_NAVI_TMC_ONROUTE = 4;
    public static final int AUDIOMODE_START = 0;
    public static final int AUDIOMODE_REPEAT = 1;
    public static final int AUDIOMODE_ABORT = 2;
    public static final int AUDIOMODE_PAUSE = 3;
    public static final int AUDIOINFO_IDLE = 0;
    public static final int AUDIOINFO_ACTIVE = 1;
    public static final int INPUTMODE_TEXT = 0;
    public static final int INPUTMODE_FILE = 1;
    public static final int INPUTMODE_PREPROCESSED = 2;
    public static final int RESULT_OK = 0;
    public static final int RESULT_ABORTED = 1;
    public static final int RESULT_PAUSED = 2;
    public static final int ERROR_GENERAL = 3;
    public static final int ERROR_UNKNOWNROLE = 4;
    public static final int ERROR_ROLEALREADYSET = 5;
    public static final int ERROR_TTSALREADYRUNNING = 6;
    public static final int ERROR_TTSNOTRUNNING = 7;
    public static final int ERROR_LANGUAGENOTSUPPORTED = 8;
    public static final int ERROR_UNKNOWNVOICE = 9;
    public static final int ERROR_VALUEOUTOFRANGE = 10;
    public static final short RT_SETROLE = 1000;
    public static final short RT_REQUESTAUDIOTRIGGER = 1001;
    public static final short RT_SETLANGUAGE = 1002;
    public static final short RT_SETVOICE = 1003;
    public static final short RT_SETVOLUME = 1004;
    public static final short RT_SETSPEED = 1005;
    public static final short RT_SETPITCH = 1006;
    public static final short RP_RESPONSESETROLE = 2000;
    public static final short RP_RESPONSEAUDIOTRIGGER = 2001;
    public static final short RP_RESPONSESETLANGUAGE = 2002;
    public static final short RP_RESPONSESETVOICE = 2003;
    public static final short RP_RESPONSESETVOLUME = 2004;
    public static final short RP_RESPONSESETSPEED = 2005;
    public static final short RP_RESPONSESETPITCH = 2006;

    public void setRole(int var1) throws DSINonFatalException, DSIFatalException;

    public void requestAudioTrigger(short var1, int var2, int var3, String var4, short var5) throws DSINonFatalException, DSIFatalException;

    public void setLanguage(String var1) throws DSINonFatalException, DSIFatalException;

    public void setVoice(String var1) throws DSINonFatalException, DSIFatalException;

    public void setVolume(long var1) throws DSINonFatalException, DSIFatalException;

    public void setSpeed(long var1) throws DSINonFatalException, DSIFatalException;

    public void setPitch(long var1) throws DSINonFatalException, DSIFatalException;
}

