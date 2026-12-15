/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.tghu.media.app.MediaChangerListener;

public interface MediaChanger {
    public static final int MEDIA_CHANGERS = 10;
    public static final int MC_DVD_CHANGER = 0;
    public static final int MC_CD_CHANGER = 1;
    public static final int MC_DVD_DRIVE = 2;
    public static final int MC_CD_DRIVE = 3;
    public static final int MC_MD_Changer = 4;
    public static final int MC_SD_CARD = 5;
    public static final int MC_USB_STORAGE = 6;
    public static final int MC_AUX_AUDIO = 7;
    public static final int MC_BT = 8;
    public static final int MC_AA = 9;
    public static final int DMT_CD = 1;
    public static final int DMT_DVD = 2;
    public static final int DMT_SD = 3;
    public static final int DMT_USB = 4;
    public static final int DMT_AUX = 5;
    public static final int DMT_BT = 6;
    public static final int DMT_AA = 7;

    public int getChangerID();

    public int getSource();

    public String getSourceName();

    public int getDeviceMediaType();

    public boolean isInitialised();

    public int slots();

    public boolean setMedia(int var1);

    public int getActiveMedia();

    public boolean isLoaded(int var1);

    public boolean isLoaded();

    public boolean isEmpty(int var1);

    public boolean isEmpty();

    public int getMediaType(int var1);

    public String getMediaID(int var1);

    public String getMediaName(int var1);

    public void addListener(MediaChangerListener var1);

    public void removeListener(MediaChangerListener var1);
}

