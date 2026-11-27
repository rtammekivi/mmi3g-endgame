/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carparkingsystem;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarParkingSystem
extends DSIGlobal {
    public static final int VERSION_MAJOR = 2;
    public static final int VERSION_MINOR = 4;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_PARKINGSYSTEMCAPABILITIES = 1;
    public static final int ATTR_APSDEFAULTPARKINGMODE = 2;
    public static final int ATTR_APSFREQUENCEFRONT = 3;
    public static final int ATTR_APSFREQUENCEREAR = 4;
    public static final int ATTR_APSVOLUMEFRONT = 5;
    public static final int ATTR_APSVOLUMEREAR = 6;
    public static final int ATTR_TRAILERHITCHED = 7;
    public static final int ATTR_DISTANCEVALUESFRONT = 8;
    public static final int ATTR_DISTANCEVALUESREAR = 9;
    public static final int ATTR_APSMUTE = 10;
    public static final int ATTR_RVCDEFAULTPARKINGMODE = 11;
    public static final int ATTR_RVCPARKINGMODE = 12;
    public static final int ATTR_RVCINFO = 13;
    public static final int ATTR_ACTIVEOPSRVCMODE = 14;
    public static final int ATTR_ACTIVESVCMODE = 15;
    public static final int ATTR_SVCRVCACTIVATESEQUENCE = 16;
    public static final int AVAILABILITY_AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_AVAILABILITY_TEMP_NOT_AVAILABLE = 1;
    public static final int AVAILABILITY_AVAILABILITY_AVAILABLE = 2;
    public static final int POPUP_POPUP_NONE = 0;
    public static final int POPUP_POPUP_OPS = 1;
    public static final int POPUP_POPUP_RVC = 2;
    public static final int POPUP_POPUP_OPSINRVC = 3;
    public static final int POPUP_POPUP_SETTINGS = 4;
    public static final int POPUP_POPUP_GENERAL = 5;
    public static final int APSDEFAULTPARKINGMODE_APSDEFAULTPARKINGMODE_NONE = 0;
    public static final int APSDEFAULTPARKINGMODE_APSDEFAULTPARKINGMODE_OPS = 1;
    public static final int APSDEFAULTPARKINGMODE_APSDEFAULTPARKINGMODE_RVC = 2;
    public static final int APSDEFAULTPARKINGMODE_APSDEFAULTPARKINGMODE_AUTOMATIC = 3;
    public static final int RVCDEFAULTPARKINGMODE_RVCDEFAULTPARKINGMODE_PARKBOX = 0;
    public static final int RVCDEFAULTPARKINGMODE_RVCDEFAULTPARKINGMODE_PARALLELTOROAD = 1;
    public static final int RVCPARKINGMODE_RVCPARKINGMODE_PARKBOX = 0;
    public static final int RVCPARKINGMODE_RVCPARKINGMODE_PARALLELTOROAD = 1;
    public static final int SVCPOPUP_SVC_NONE = 0;
    public static final int SVCPOPUP_SVC_ACTIVE = 1;
    public static final int SVCPOPUP_SVC_GENERAL = 2;
    public static final int SVCRVCACTIVATESEQUENCE_ONLY_ONE_DEVICE_IS_ACTIVE = 0;
    public static final int SVCRVCACTIVATESEQUENCE_SVC_MUST_ACTIVETED = 1;
    public static final int SVCRVCACTIVATESEQUENCE_RVC_MUST_ACTIVETED = 2;
    public static final short RT_SETAPSDEFAULTPARKINGMODE = 1000;
    public static final short RT_SETAPSMUTE = 1001;
    public static final short RT_SETAPSFREQUENCEFRONT = 1002;
    public static final short RT_SETAPSFREQUENCEREAR = 1003;
    public static final short RT_SETAPSVOLUMEFRONT = 1004;
    public static final short RT_SETAPSVOLUMEREAR = 1005;
    public static final short RT_SETRVCPARKINGMODE = 1006;
    public static final short RT_SETHMISTATEISREADY = 1007;
    public static final short RT_SHOWPOPUP = 1008;
    public static final short RT_QUEUEPOPUP = 1009;
    public static final short RT_CANCELPOPUPNEW = 1010;
    public static final short RT_SHOWPOPUPSVC = 1011;
    public static final short RT_QUEUEPOPUPSVC = 1012;
    public static final short RT_CANCELPOPUPNEWSVC = 1013;
    public static final short RP_CANCELPOPUP = 2000;
    public static final short RP_ACKNOWLEDGEPOPUP = 2001;
    public static final short RP_CANCELPOPUPSVC = 2002;
    public static final short RP_ACKNOWLEDGEPOPUPSVC = 2003;

    public void setAPSDefaultParkingMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAPSMute(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setAPSFrequenceFront(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAPSFrequenceRear(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAPSVolumeFront(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAPSVolumeRear(int var1) throws DSINonFatalException, DSIFatalException;

    public void setRVCParkingMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setHMIStateIsReady(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void showPopup(int var1) throws DSINonFatalException, DSIFatalException;

    public void queuePopup(int var1) throws DSINonFatalException, DSIFatalException;

    public void cancelPopupNew(int var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void showPopupSvc(int var1) throws DSINonFatalException, DSIFatalException;

    public void queuePopupSvc(int var1) throws DSINonFatalException, DSIFatalException;

    public void cancelPopupNewSvc(int var1, boolean var2) throws DSINonFatalException, DSIFatalException;
}

