/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.displaymanagement;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.displaymanagement.DisplayContext;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIDisplayManagement
extends DSIGlobal {
    public static final int VERSION_MAJOR = 9;
    public static final int VERSION_MINOR = 6;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int DISPLAYABLE_INVALID = -1;
    public static final int DISPLAYABLE_RESERVED = 15;
    public static final int DISPLAYABLE_HMI = 16;
    public static final int DISPLAYABLE_REAR_VIEW_CAM = 17;
    public static final int DISPLAYABLE_BROWSER = 18;
    public static final int DISPLAYABLE_MAPVIEWER = 19;
    public static final int DISPLAYABLE_MAP_ROUTE_GUIDANCE = 20;
    public static final int DISPLAYABLE_MAP_INTERSECTION_VIEW = 21;
    public static final int DISPLAYABLE_MAP_3D_INTERSECTION_VIEW = 22;
    public static final int DISPLAYABLE_MAP_JUNCTION_VIEW = 23;
    public static final int DISPLAYABLE_MAP_LANDMARK_VIEW = 24;
    public static final int DISPLAYABLE_DVD_VIDEO = 25;
    public static final int DISPLAYABLE_TV_TUNER = 26;
    public static final int DISPLAYABLE_AMI = 27;
    public static final int DISPLAYABLE_OPS = 28;
    public static final int DISPLAYABLE_TV_AUX1 = 29;
    public static final int DISPLAYABLE_TV_AUX2 = 30;
    public static final int DISPLAYABLE_TV_VIDEOTEXT = 31;
    public static final int DISPLAYABLE_SIDE_VIEW_CAM = 32;
    public static final int DISPLAYABLE_LAST_ELEMENT = 33;
    public static final int DISPLAYSTATE_UNKNOWN = -1;
    public static final int DISPLAYSTATE_OFF = 0;
    public static final int DISPLAYSTATE_ON = 1;
    public static final short RT_DECLARECONTEXTS = 1000;
    public static final short RT_SWITCHCONTEXT = 1001;
    public static final short RT_SETOPACITY = 1002;
    public static final short RT_FADETOOPACITY = 1003;
    public static final short RT_SETPOSITION = 1004;
    public static final short RT_GETEXTENTS = 1005;
    public static final short RT_TAKESCREENSHOT = 1006;
    public static final short RT_LOCKDISPLAY = 1007;
    public static final short RT_UNLOCKDISPLAY = 1008;
    public static final short RT_SWITCHDISPLAYPOWER = 1009;
    public static final short RT_GETDISPLAYPOWER = 1010;
    public static final short RT_SETDISPLAYBRIGHTNESS = 1011;
    public static final short RT_SETBRIGHTNESS = 1012;
    public static final short RT_GETBRIGHTNESS = 1013;
    public static final short RT_SETCONTRAST = 1014;
    public static final short RT_GETCONTRAST = 1015;
    public static final short RT_SETCOLOR = 1016;
    public static final short RT_GETCOLOR = 1017;
    public static final short RT_SETTINT = 1018;
    public static final short RT_GETTINT = 1019;
    public static final short RP_GETEXTENTS = 2000;
    public static final short RP_ACTIVECONTEXT = 2001;
    public static final short RP_FADESTARTED = 2002;
    public static final short RP_FADECOMPLETE = 2003;
    public static final short RP_GETDISPLAYPOWER = 2004;
    public static final short RP_GETBRIGHTNESS = 2005;
    public static final short RP_GETCONTRAST = 2006;
    public static final short RP_GETCOLOR = 2007;
    public static final short RP_GETTINT = 2008;

    public void declareContexts(DisplayContext[] var1) throws DSINonFatalException, DSIFatalException;

    public void switchContext(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void setOpacity(int var1, int var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void fadeToOpacity(int var1, int var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void setPosition(int var1, int var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void getExtents(int var1) throws DSINonFatalException, DSIFatalException;

    public void takeScreenshot(int var1, String var2) throws DSINonFatalException, DSIFatalException;

    public void lockDisplay(int var1) throws DSINonFatalException, DSIFatalException;

    public void unlockDisplay(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchDisplayPower(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void getDisplayPower(int var1) throws DSINonFatalException, DSIFatalException;

    public void setDisplayBrightness(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void setBrightness(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void getBrightness(int var1) throws DSINonFatalException, DSIFatalException;

    public void setContrast(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void getContrast(int var1) throws DSINonFatalException, DSIFatalException;

    public void setColor(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void getColor(int var1) throws DSINonFatalException, DSIFatalException;

    public void setTint(int var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void getTint(int var1) throws DSINonFatalException, DSIFatalException;
}

