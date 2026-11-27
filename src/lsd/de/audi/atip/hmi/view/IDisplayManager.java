/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.view;

public interface IDisplayManager {
    public static final int INDEX_DISPLAYABLE_HMI = 0;
    public static final int INDEX_DISPLAYABLE_REAR_VIEW_CAM = 1;
    public static final int INDEX_DISPLAYABLE_BROWSER = 2;
    public static final int INDEX_DISPLAYABLE_MAPVIEWER = 3;
    public static final int INDEX_DISPLAYABLE_MAP_ROUTE_GUIDANCE = 4;
    public static final int INDEX_DISPLAYABLE_MAP_INTERSECTION_VIEW = 5;
    public static final int INDEX_DISPLAYABLE_MAP_JUNCTION_VIEW = 7;
    public static final int INDEX_DISPLAYABLE_DVD_VIDEO = 8;
    public static final int INDEX_DISPLAYABLE_TV_TUNER = 9;
    public static final int INDEX_DISPLAYABLE_AMI = 10;
    public static final int INDEX_DISPLAYABLE_OPS = 11;
    public static final int INDEX_DISPLAYABLE_MAP_INTERSECTION_VIEW_3D = 12;
    public static final int INDEX_DISPLAYABLE_MAP_LANDMARK_VIEW = 13;
    public static final int MAX_DISPLAYABLES = 14;
    public static final int[] displayableMapping = new int[14];

    public void switchContext(int var1, int var2);

    public int getCurrentContextID(int var1);

    public void setOpacity(int var1, int var2, int var3);

    public void fadeToOpacity(int var1, int var2, int var3, int var4);

    public int[] getDisplayables(int var1);

    public void setPosition(int var1, int var2, int var3, int var4);

    public void setDisplayBrightness(int var1, int var2);

    public void lockDisplay(int var1);

    public void unlockDisplay(int var1);
}

