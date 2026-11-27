/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.tuner.ifc.ITunerGUIHandler;
import org.dsi.ifc.base.DSIBase;

public interface ISimpleTuner {
    public static final int TUNER_TYPE_DUMMY = 0;
    public static final int TUNER_TYPE_AMFM = 1;
    public static final int TUNER_TYPE_DAB = 2;
    public static final int TUNER_TYPE_SDARS = 3;
    public static final int TUNER_TYPE_DRM = 4;
    public static final int TUNER_TYPE_SDS = 5;
    public static final String STRING_EMPTY = "";
    public static final String STRING_EMPTY_SPACE = " ";
    public static final String STRING_KHZ = "kHz";
    public static final String STRING_KHZ_LS = " kHz";
    public static final String STRING_MHZ = "MHz";
    public static final String STRING_MHZ_LS = " MHz";
    public static final String STRING_DSI_FATAL_EXCEPTION = "DSIFatalException occured!";
    public static final String STRING_DSI_NONFATAL_EXCEPTION = "DSINonFatalException occured!";
    public static final String STRING_COMPONENT = "Component";
    public static final String STRING_SERVICE = "Service";
    public static final String STRING_STATION = "Station";
    public static final String STRING_LINKING = "Linking";
    public static final TextListCell emptyTextListCell = new TextListCell("");

    public void setNotification(short[] var1);

    public void clearNotification(short[] var1);

    public void init();

    public void deinit();

    public boolean getDsiState();

    public ITunerGUIHandler getGUIHandler();

    public void setDeviceService(DSIBase var1);

    public void seekStep(int var1, int var2);

    public void seekStation(int var1);

    public void tune(Object var1);

    public int getType();

    public void resetToDefaultSettings();

    public void abortAnnouncement();

    public void setComponentUsage(boolean var1);

    public void updateVolumelock();
}

