/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.media.app.AudioListener;
import de.audi.tghu.media.app.MediaSource;

public interface MediaContent
extends AudioListener {
    public static final int CONTENT_TYPES = 10;
    public static final int CT_UNDEFINED = -1;
    public static final int CT_CDDA = 0;
    public static final int CT_DATA = 1;
    public static final int CT_VCD = 2;
    public static final int CT_DVDA = 3;
    public static final int CT_DVDV = 4;
    public static final int CT_TV_BROADCAST = 5;
    public static final int CT_AV_STREAM = 6;
    public static final int CT_AUDIO_STREAM = 7;
    public static final int CT_MD = 8;
    public static final int CT_VIDEO_STREAM = 9;

    public int getContentType();

    public String getContentName();

    public void initSettings();

    public void resetData();

    public void resetSettings();

    public void activateAudio(MediaSource var1);

    public void activate(MediaSource var1);

    public void deactivate();

    public void setHMIVisible(int var1, boolean var2);

    public void joinListCursors(int var1);

    public void enableControls();

    public void disableControls();

    public void resetControls();

    public ButtonListener getHardKeyListener();

    public void languageChanged(int var1, String var2);

    public void updateVolumelock();
}

