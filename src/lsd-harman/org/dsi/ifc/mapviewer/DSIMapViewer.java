/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mapviewer;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;
import org.dsi.ifc.mapviewer.CPMapFlag;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPRect;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.navigation.Location;

public interface DSIMapViewer
extends DSIGlobal {
    public static final int VERSION_MAJOR = 18;
    public static final int VERSION_MINOR = 3;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_READY = 1;
    public static final int ATTR_CURRENTVIEWINDEX = 2;
    public static final int ATTR_CURRENTVIEWTYPE = 3;
    public static final int ATTR_DAYNIGHTVIEW = 4;
    public static final int ATTR_VIEWCONFIGUREDLIST = 5;
    public static final int ATTR_VIEWSCREENVIEWPORT = 6;
    public static final int ATTR_VIEWVISIBLE = 7;
    public static final int ATTR_VIEWFREEZE = 8;
    public static final int ATTR_ZOOMLEVEL = 9;
    public static final int ATTR_ZOOMLIST = 10;
    public static final int ATTR_ZOOMLISTINDEX = 11;
    public static final int ATTR_MAPROTATION = 12;
    public static final int ATTR_MAPPOSITION = 13;
    public static final int ATTR_MAPORIENTATION = 14;
    public static final int ATTR_CARPOSITION = 15;
    public static final int ATTR_TMCVISIBLE = 16;
    public static final int ATTR_POIVISIBLE = 17;
    public static final int ATTR_AUTOZOOMENABLED = 18;
    public static final int ATTR_MANOEUVREZOOMENABLED = 19;
    public static final int ATTR_ZOOMENGINESTATE = 20;
    public static final int ATTR_RECOMMENDEDZOOM = 21;
    public static final int ATTR_MANOEUVREVIEWSAVAILABLE = 22;
    public static final int ATTR_MANOEUVREVIEWACTIVE = 23;
    public static final int ATTR_TYPE3D = 24;
    public static final int ATTR_RBINFOOFSELECTEDSEGMENTS = 25;
    public static final int ATTR_MAPMODE = 26;
    public static final int ATTR_SELECTEDPOI = 27;
    public static final int ATTR_SPEEDANDFLOWVISIBLE = 28;
    public static final int ATTR_AVAILABLEROUTES = 29;
    public static final int ATTR_VIEWPORT = 30;
    public static final int MAPMODE_ROUTEMAP = 0;
    public static final int MAPMODE_POSITIONMAP = 1;
    public static final int MAPMODE_FREEMAP = 2;
    public static final int MAPMODE_CROSSHAIRMAP = 3;
    public static final int MAPMODE_POIMAP = 4;
    public static final int MAPMODE_ROUTESCROLLMAP = 5;
    public static final int MAPMODE_ALTERNATIVEROUTEMAP = 6;
    public static final int MAPMODE_RCCIMAP = 7;
    public static final int MAPMODE_ROUTEBROWSERMAP = 8;
    public static final int MAPMODE_DESTINATIONMAP = 9;
    public static final int MANOEUVRETYPE_MAP = 0;
    public static final int MANOEUVRETYPE_RGS = 1;
    public static final int MANOEUVRETYPE_INTERSECTION = 2;
    public static final int MANOEUVRETYPE_INTERSECTION_3D = 3;
    public static final int MANOEUVRETYPE_JUNCTION = 4;
    public static final int MANOEUVRETYPE_INVALID_MANOEUVRE = 5;
    public static final int LOCATION_CAR = 0;
    public static final int LOCATION_DESTINATION = 1;
    public static final int LOCATION_STOPOVER = 2;
    public static final int LOCATION_INVALID_LOCATION = 3;
    public static final int MAPVIEWTYPE_VIEW2D = 0;
    public static final int MAPVIEWTYPE_BIRDVIEW = 1;
    public static final int MAPVIEWTYPE_VIEW3D = 2;
    public static final int POSITIONINFOTYPE_LOCATION = 0;
    public static final int POSITIONINFOTYPE_POI = 1;
    public static final int POSITIONINFOTYPE_POI_3D = 2;
    public static final int POSITIONINFOTYPE_POI_CONTAINER = 3;
    public static final int POSITIONINFOTYPE_TMC_MESSAGE = 4;
    public static final int POSITIONINFOTYPE_PERSONAL_DEST = 5;
    public static final int POSITIONINFOTYPE_INVALID_POSITION = 6;
    public static final int POSITIONINFOTYPE_AREA = 7;
    public static final int ORIENTATION_HEADINGUP = 0;
    public static final int ORIENTATION_TARGETUP = 1;
    public static final int ORIENTATION_NORTHUP = 2;
    public static final int ORIENTATION_POINTUP = 3;
    public static final int ZOOMENGINESTATE_OFF = 0;
    public static final int ZOOMENGINESTATE_READY = 1;
    public static final int ZOOMENGINESTATE_AUTOZOOM = 2;
    public static final int ZOOMENGINESTATE_MANOEUVREZOOM = 3;
    public static final int ZOOMENGINESTATE_INVALID_ZOOMSTATE = 4;
    public static final int MAPTYPE_CITYMAPREAL = 0;
    public static final int MAPTYPE_CITYMAPDRAWING = 1;
    public static final int MAPTYPE_TERRAINMAP = 2;
    public static final int MAPTYPE_IMAGEMAP = 3;
    public static final int ROUTETYPE_NOTYPE = 0;
    public static final int ROUTETYPE_CURRENT = 1;
    public static final int ROUTETYPE_BLOCKED = 2;
    public static final int ROUTETYPE_PLANNED = 3;
    public static final int ROUTETYPE_ALTERNATIVE = 4;
    public static final int ROUTETYPE_TRAVELLED = 5;
    public static final int ROUTETYPE_TRAIL = 6;
    public static final int STYLETYPE_PERSONAL = 0;
    public static final int STYLETYPE_BUSINESS = 1;
    public static final int STYLETYPE_ONLINEPOI_GOOGLE = 2;
    public static final int COMMAND_ADD = 0;
    public static final int COMMAND_CLEAR = 1;
    public static final int COMMAND_REMOVE = 2;
    public static final int COMMAND_REPLACE = 3;
    public static final int STARTPOS_START_AT_DESTINATION = 0;
    public static final int STARTPOS_START_AT_CARPOSITION = 1;
    public static final int SCROLLRAMP_RAMP_1 = 0;
    public static final int SCROLLRAMP_RAMP_2 = 1;
    public static final int SCROLLRAMP_RAMP_3 = 2;
    public static final int SCROLLRAMP_RAMP_4 = 3;
    public static final int SCROLLRAMP_ABSOLUTE_PIXELS = 4;
    public static final short RT_VIEWSETSCREENVIEWPORT = 1000;
    public static final short RT_VIEWSETVISIBLE = 1001;
    public static final short RT_VIEWFREEZE = 1002;
    public static final short RT_SETDAYVIEW = 1003;
    public static final short RT_SETNIGHTVIEW = 1004;
    public static final short RT_SELECTVIEW = 1005;
    public static final short RT_SETVIEWTYPE = 1006;
    public static final short RT_SETMODE = 1007;
    public static final short RT_SETMAPPOSITION = 1008;
    public static final short RT_SETMAPVIEWPORT = 1009;
    public static final short RT_ZOOMIN = 1010;
    public static final short RT_ZOOMOUT = 1011;
    public static final short RT_SETZOOMLEVEL = 1012;
    public static final short RT_SETROTATION = 1013;
    public static final short RT_SETORIENTATION = 1014;
    public static final short RT_SETMAPVIEWPORTBYLD = 1015;
    public static final short RT_SETLOCATION = 1016;
    public static final short RT_SETLOCATIONBYLOCATION = 1017;
    public static final short RT_SETLOCATIONBYLOCATIONANDVIEW = 1018;
    public static final short RT_SETCARPOSITION = 1019;
    public static final short RT_SELECTNEXTPOI = 1020;
    public static final short RT_SELECTPREVPOI = 1021;
    public static final short RT_STARTSCROLLTODIRECTION = 1022;
    public static final short RT_STOPSCROLLTODIRECTION = 1023;
    public static final short RT_CONFIGUREVISIBLEPOIS = 1024;
    public static final short RT_SHOWTMCMESSAGES = 1025;
    public static final short RT_GOTOTMCMESSAGE = 1026;
    public static final short RT_AUTOZOOMENABLE = 1027;
    public static final short RT_MANOEUVREZOOMENABLE = 1028;
    public static final short RT_SETTYPE3D = 1029;
    public static final short RT_CONFIGUREISZ = 1030;
    public static final short RT_SELECTMANOEUVREVIEW = 1031;
    public static final short RT_HIDEMANOEUVREVIEW = 1032;
    public static final short RT_SETDISTANCESTRING = 1033;
    public static final short RT_RBSELECTNEXTSEGMENT = 1034;
    public static final short RT_RBSELECTPREVIOUSSEGMENT = 1035;
    public static final short RT_RBSELECTALTERNATIVEROUTE = 1036;
    public static final short RT_RBSETSEGMENTSCALES = 1037;
    public static final short RT_RBSTARTOFSELECTION = 1038;
    public static final short RT_RBBLOCKSEGMENTS = 1039;
    public static final short RT_RBUNBLOCKALLSEGMENTS = 1040;
    public static final short RT_SHOWLANDMARK = 1041;
    public static final short RT_GETNUMBEROFPOIS = 1042;
    public static final short RT_UNPACKPOICONTAINER = 1043;
    public static final short RT_PACKPOICONTAINER = 1044;
    public static final short RT_HIDELANDMARK = 1045;
    public static final short RT_CONFIGUREFLAGS = 1046;
    public static final short RT_SETZOOMAREA = 1047;
    public static final short RT_GETINFOFORPOSITION = 1048;
    public static final short RT_SHOWSPEEDANDFLOW = 1049;
    public static final short RT_RBSETPOSITION = 1050;
    public static final short RT_SETCITYMODELVISIBLE = 1051;
    public static final short RT_CHANGECARUPDATEINTERVAL = 1052;
    public static final short RT_SCROLLTODIRECTION = 1053;
    public static final short RP_GETNUMBEROFPOIS = 2000;
    public static final short RP_UNPACKPOICONTAINERRESULT = 2001;
    public static final short RP_CONFIGUREFLAGS = 2002;
    public static final short RP_SHOWLANDMARK = 2003;
    public static final short RP_GETINFOFORPOSITION = 2004;

    public void viewSetScreenViewport(short var1, CPRect var2) throws DSINonFatalException, DSIFatalException;

    public void viewSetVisible(short var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void viewFreeze(short var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void setDayView() throws DSINonFatalException, DSIFatalException;

    public void setNightView() throws DSINonFatalException, DSIFatalException;

    public void selectView(short var1) throws DSINonFatalException, DSIFatalException;

    public void setViewType(int var1) throws DSINonFatalException, DSIFatalException;

    public void setMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setMapPosition(CPNavLocationWgs84 var1) throws DSINonFatalException, DSIFatalException;

    public void setMapViewPort(CPNavLocationWgs84 var1, short var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void zoomIn() throws DSINonFatalException, DSIFatalException;

    public void zoomOut() throws DSINonFatalException, DSIFatalException;

    public void setZoomLevel(float var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void setRotation(short var1) throws DSINonFatalException, DSIFatalException;

    public void setOrientation(int var1, CPPoint var2) throws DSINonFatalException, DSIFatalException;

    public void setMapViewportByLD(Location var1, Location var2) throws DSINonFatalException, DSIFatalException;

    public void setLocation(int var1, short var2) throws DSINonFatalException, DSIFatalException;

    public void setLocationByLocation(Location var1) throws DSINonFatalException, DSIFatalException;

    public void setLocationByLocationAndView(Location var1, short var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void setCarPosition(CPPoint var1) throws DSINonFatalException, DSIFatalException;

    public void selectNextPOI() throws DSINonFatalException, DSIFatalException;

    public void selectPrevPOI() throws DSINonFatalException, DSIFatalException;

    public void startScrollToDirection(int var1) throws DSINonFatalException, DSIFatalException;

    public void stopScrollToDirection() throws DSINonFatalException, DSIFatalException;

    public void configureVisiblePOIs(PoiTypeVisibility[] var1) throws DSINonFatalException, DSIFatalException;

    public void showTMCMessages(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void goToTMCMessage(long var1) throws DSINonFatalException, DSIFatalException;

    public void autoZoomEnable(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void manoeuvreZoomEnable(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setType3D(int var1) throws DSINonFatalException, DSIFatalException;

    public void configureISZ(short var1) throws DSINonFatalException, DSIFatalException;

    public void selectManoeuvreView(int var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void hideManoeuvreView() throws DSINonFatalException, DSIFatalException;

    public void setDistanceString(String var1) throws DSINonFatalException, DSIFatalException;

    public void rbSelectNextSegment() throws DSINonFatalException, DSIFatalException;

    public void rbSelectPreviousSegment() throws DSINonFatalException, DSIFatalException;

    public void rbSelectAlternativeRoute(int var1) throws DSINonFatalException, DSIFatalException;

    public void rbSetSegmentScales(long var1, long var3) throws DSINonFatalException, DSIFatalException;

    public void rbStartOfSelection() throws DSINonFatalException, DSIFatalException;

    public void rbBlockSegments() throws DSINonFatalException, DSIFatalException;

    public void rbUnblockAllSegments() throws DSINonFatalException, DSIFatalException;

    public void showLandmark(CPPoint var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void getNumberOfPOIs() throws DSINonFatalException, DSIFatalException;

    public void unpackPOIContainer(long var1) throws DSINonFatalException, DSIFatalException;

    public void packPOIContainer() throws DSINonFatalException, DSIFatalException;

    public void hideLandmark() throws DSINonFatalException, DSIFatalException;

    public void configureFlags(int var1, CPMapFlag[] var2) throws DSINonFatalException, DSIFatalException;

    public void setZoomArea(CPRect var1) throws DSINonFatalException, DSIFatalException;

    public void getInfoForPosition() throws DSINonFatalException, DSIFatalException;

    public void showSpeedAndFlow(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void rbSetPosition(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCitymodelVisible(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void changeCarUpdateInterval(long var1) throws DSINonFatalException, DSIFatalException;

    public void scrollToDirection(short var1, int var2, short var3) throws DSINonFatalException, DSIFatalException;
}

