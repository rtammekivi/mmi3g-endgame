/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi;

import de.audi.atip.hmi.ILegalDisclaimer;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.view.IDisplayManager;

public interface HMIService {
    public static final int CONTEXT_HMI = 0;
    public static final int CONTEXT_HMI_MAP_VIEWER = 1;
    public static final int CONTEXT_MAP_VIEWER = 2;
    public static final int CONTEXT_HMI_TV = 3;
    public static final int CONTEXT_TV = 4;
    public static final int CONTEXT_HMI_DVD_VIDEO = 5;
    public static final int CONTEXT_DVD_VIDEO = 6;
    public static final int CONTEXT_HMI_MAP_VIEWER_INTERSECTION = 7;
    public static final int CONTEXT_HMI_MAP_VIEWER_INTERSECTION_3D = 8;
    public static final int CONTEXT_HMI_MAP_VIEWER_JUNCTION = 9;
    public static final int CONTEXT_HMI_MAP_VIEWER_RG = 10;
    public static final int CONTEXT_REARVIEW_CAMERA = 11;
    public static final int CONTEXT_HMI_BROWSER = 12;
    public static final int CONTEXT_HMI_MAP_VIEWER_LANDMARK = 13;
    public static final int CONTEXT_HMI_SPLASH_SCREEN = 14;
    public static final int CONTEXT_HMI_MAP_VIEWER_RG_JUNCTION = 15;
    public static final int CONTEXT_HMI_VIEWER_INTERSECTION = 16;
    public static final int MAX_CONTEXTS = 17;

    public void showScreen(int var1, int var2, boolean var3, boolean var4, int[] var5);

    public void showScreen(int var1, int var2, boolean var3, boolean var4, int[] var5, boolean var6);

    public void lockCurrentScreen(int var1, boolean var2);

    public void showPopup(int var1);

    public void removePopup(int var1);

    public int getCurrentPopup();

    public void enablePopups();

    public void disablePopups();

    public HMIModel getModel(int var1);

    public void setSkin(String var1);

    public String getSkin();

    public void setLogging(boolean var1);

    public boolean getLogging();

    public void fireSMEvent(int var1, int var2);

    public void fireSDSEvent(int var1, int var2, int var3);

    public void postModelUpdateEvent(ModelUpdateEvent var1);

    public ModelUpdateEvent getModelUpdateEvent();

    public Object getImage(String var1, int var2, int var3);

    public Object getImage(int var1, int var2, int var3);

    public Object getUncachedImage(int var1, int var2, int var3);

    public String getText(int var1);

    public void switchToDisplayContext(int var1, int var2, int var3, int var4);

    public void takeScreenshot(int var1, String var2);

    public IDisplayManager getDisplayManager();

    public ILegalDisclaimer getLegalDisclaimer();
}

