/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.waveplayer;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIWavePlayer
extends DSIGlobal {
    public static final int VERSION_MAJOR = 5;
    public static final int VERSION_MINOR = 2;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_PLAYTONEINFO = 1;
    public static final int ATTR_AUDIOREQUEST = 2;
    public static final int AUDIOMODE_PLAY_ONCE = 0;
    public static final int AUDIOMODE_PLAY_REPEATEDLY = 1;
    public static final int AUDIOMODE_ABORT_PLAYING = 2;
    public static final int AUDIOSTATE_ACTIVE = 0;
    public static final int AUDIOSTATE_FINISHED = 1;
    public static final int AUDIOSTATE_ABORT = 2;
    public static final int AUDIOSTATE_BUSY = 3;
    public static final int AUDIOSTATE_PROCESSING = 4;
    public static final int PLAYERSTATE_IDLE = 0;
    public static final int PLAYERSTATE_PROCESSING_PLAY = 1;
    public static final int PLAYERSTATE_ACTIVE = 2;
    public static final int PLAYERSTATE_PROCESSING_ABORT = 3;
    public static final int PLAYERSTATE_NO_AM = 4;
    public static final int PLAYTONERESULT_SUCCESS = 0;
    public static final int PLAYTONERESULT_INVALID_TONE_ID = 1;
    public static final short RT_SETPLAYTONE = 1000;
    public static final short RT_AUDIOTRIGGER = 1001;
    public static final short RT_AUDIOTRIGGERDEFAULTTONE = 1002;
    public static final short RP_SETPLAYTONE = 2000;
    public static final short RP_AUDIOTRIGGER = 2001;

    public void setPlayTone(short var1) throws DSINonFatalException, DSIFatalException;

    public void audioTrigger(int var1) throws DSINonFatalException, DSIFatalException;

    public void audioTriggerDefaultTone(int var1) throws DSINonFatalException, DSIFatalException;
}

