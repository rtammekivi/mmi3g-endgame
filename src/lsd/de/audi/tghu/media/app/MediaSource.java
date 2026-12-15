/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.tghu.media.app.DSIServiceManager;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIListener;

public interface MediaSource {
    public static final int MEDIA_SOURCES = 13;
    public static final int MS_UNDEFINED = -1;
    public static final int MS_CD_SINGLE = 0;
    public static final int MS_CD_CHANGER = 1;
    public static final int MS_DVD_SINGLE = 2;
    public static final int MS_DVD_CHANGER = 3;
    public static final int MS_MD_CHANGER = 4;
    public static final int MS_SD_CARD = 5;
    public static final int MS_HDD = 6;
    public static final int MS_TV_TUNER = 7;
    public static final int MS_AV_IN = 8;
    public static final int MS_AUX_IN = 9;
    public static final int MS_USB = 10;
    public static final int MS_BT = 11;
    public static final int MS_AA = 12;
    public static final int ERR_NONE = 0;
    public static final int ERR_WRONG_REGION_CODE = 1;
    public static final int ERR_CHILDLOCK = 2;
    public static final int ERR_CONNECTION_ERROR = 3;
    public static final int ERR_IMPORT_RUNNING = 4;
    public static final int ERR_EMPTY = 5;
    public static final int ERR_DELETION_RUNNING = 6;
    public static final int ERR_UNSUPPORTED = 7;
    public static final int ERR_UNREADABLE = 8;
    public static final int ERR_OVERCURRENT = 9;

    public int getSource();

    public String getSourceName();

    public boolean isStartUpFinished();

    public boolean isInitialised();

    public boolean isLoaded();

    public boolean isEmpty();

    public boolean activateAudio();

    public boolean activate();

    public void deactivate();

    public void establishAudio();

    public boolean isReadyForAudio();

    public boolean isReadyToFadeIn();

    public int getActiveContentType();

    public void registerSourceDSI(DSIBase var1) throws IllegalArgumentException;

    public void deregisterSourceDSI(DSIBase var1) throws IllegalArgumentException;

    public DSIBase getSourceDSI();

    public void initDSIListeners(DSIServiceManager var1);

    public void setSourceListener(DSIListener var1) throws IllegalArgumentException;

    public void playbackModeChanged();

    public void setError(int var1);

    public int getError();

    public boolean setScanState(boolean var1);

    public void setDataState(boolean var1, boolean var2);
}

