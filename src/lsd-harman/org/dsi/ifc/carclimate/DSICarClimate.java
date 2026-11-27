/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carclimate;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carclimate.AUXTimer;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarClimate
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_ACCONFIGURATION = 1;
    public static final int ATTR_ACCAPABILITIES = 2;
    public static final int ATTR_ACTEMPFRONTLEFT = 3;
    public static final int ATTR_ACTEMPFRONTRIGHT = 4;
    public static final int ATTR_ACTEMPREARLEFT = 5;
    public static final int ATTR_ACTEMPREARRIGHT = 6;
    public static final int ATTR_ACTEMPMETRICS = 7;
    public static final int ATTR_ACAIRDISTRIBUTIONFRONTLEFT = 8;
    public static final int ATTR_ACAIRDISTRIBUTIONFRONTRIGHT = 9;
    public static final int ATTR_ACAIRDISTRIBUTIONREARLEFT = 10;
    public static final int ATTR_ACAIRDISTRIBUTIONREARRIGHT = 11;
    public static final int ATTR_ACAIRVOLUMEFRONTLEFT = 12;
    public static final int ATTR_ACAIRVOLUMEFRONTRIGHT = 13;
    public static final int ATTR_ACAIRVOLUMEREARLEFT = 14;
    public static final int ATTR_ACAIRVOLUMEREARRIGHT = 15;
    public static final int ATTR_ACECON = 16;
    public static final int ATTR_ACAIRCIRCULATION = 17;
    public static final int ATTR_ACMIDDLEEXHAUSTION = 18;
    public static final int ATTR_ACINDIRECTAIRVENTILATION = 19;
    public static final int ATTR_ACSOLAR = 20;
    public static final int ATTR_ACSYNCMODE = 21;
    public static final int ATTR_ACSETUPINFO = 22;
    public static final int ATTR_AUXHEATERCAPABILITIES = 23;
    public static final int ATTR_AUXAUXHEATER = 24;
    public static final int ATTR_AUXVENTILATION = 25;
    public static final int ATTR_AUXENGINEPREHEATER = 26;
    public static final int ATTR_AUXHEATER = 27;
    public static final int ATTR_AUXQUICKHEATER = 28;
    public static final int ATTR_AUXOPERATIONTIME = 29;
    public static final int ATTR_AUXTIMERSTATUS = 30;
    public static final int ATTR_SEATCAPABILITIES = 31;
    public static final int ATTR_SEATHEATERFRONTLEFT = 32;
    public static final int ATTR_SEATHEATERFRONTRIGHT = 33;
    public static final int ATTR_SEATHEATERREARLEFT = 34;
    public static final int ATTR_SEATHEATERREARRIGHT = 35;
    public static final int ATTR_SEATVENTILATIONFRONTLEFT = 36;
    public static final int ATTR_SEATVENTILATIONFRONTRIGHT = 37;
    public static final int ATTR_SEATVENTILATIONREARLEFT = 38;
    public static final int ATTR_SEATVENTILATIONREARRIGHT = 39;
    public static final int ATTR_AUXTIMER1 = 40;
    public static final int ATTR_AUXTIMER2 = 41;
    public static final int ATTR_AUXTIMER3 = 42;
    public static final int ATTR_ACREQUESTPOPUPMODE = 43;
    public static final int ATTR_ACSTGONOFFSTATE = 44;
    public static final int ATTR_ACTEMPMETRICSREAR = 45;
    public static final int TEMPUNIT_TEMP_UNIT_CELSIUS = 0;
    public static final int TEMPUNIT_TEMP_UNIT_FAHRENHEIT = 1;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_NONE = 0;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_UP_DOWN = 1;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_UP = 2;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_UP_MIDDLE = 3;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_MIDDLE = 4;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_MIDDLE_DOWN = 5;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_DOWN = 6;
    public static final int AIRDISTRIBUTION_AIR_DISTRIBUTION_ALL = 7;
    public static final int AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_TEMP_NOT_AVAILABLE = 1;
    public static final int AVAILABILITY_AVAILABLE = 2;
    public static final int SYNCMODE_SYNC_NONE = 0;
    public static final int SYNCMODE_SYNC_FRONT = 1;
    public static final int SYNCMODE_SYNC_REAR = 2;
    public static final int SYNCMODE_SYNC_ALL = 3;
    public static final int TIMERSTATUS_TIMER_OFF = 0;
    public static final int TIMERSTATUS_TIMER_1 = 1;
    public static final int TIMERSTATUS_TIMER_2 = 2;
    public static final int TIMERSTATUS_TIMER_3 = 3;
    public static final int POPUP_NO_POPUP = 0;
    public static final int POPUP_POPUP_AIRDISTRIBUTION = 1;
    public static final int POPUP_POPUP_TEMPERATURE = 2;
    public static final int POPUP_POPUP_SEATHEATER = 3;
    public static final int POPUP_POPUP_SEATVENTILATION = 4;
    public static final int POPUP_POPUP_AIRVOLUME = 5;
    public static final int POPUP_POPUP_EXHAUSTION = 6;
    public static final int POPUP_POPUP_SETUP = 7;
    public static final int ZONE_NOT_RELEVANT = 0;
    public static final int ZONE_ZONE_FRONT_LEFT = 1;
    public static final int ZONE_ZONE_FRONT_RIGHT = 2;
    public static final int ZONE_ZONE_REAR_LEFT = 3;
    public static final int ZONE_ZONE_REAR_RIGHT = 4;
    public static final int VENDOR_AUDI = 0;
    public static final int VENDOR_VW = 1;
    public static final int VENDOR_SEAT = 2;
    public static final int VENDOR_BENTLEY = 3;
    public static final int VENDOR_LAMBORGHINI = 4;
    public static final int VENDOR_SKODA = 5;
    public static final int VENDOR_BUGATTI = 6;
    public static final int AUXHEATER_HEATER_OFF = 0;
    public static final int AUXHEATER_HEATER_AUTO = 1;
    public static final int AUXHEATER_HEATER_ON = 2;
    public static final short RT_SETACTEMPFRONTLEFT = 1000;
    public static final short RT_SETACTEMPFRONTRIGHT = 1001;
    public static final short RT_SETACTEMPREARLEFT = 1002;
    public static final short RT_SETACTEMPREARRIGHT = 1003;
    public static final short RT_SETACAIRDISTRIBUTIONFRONTLEFT = 1004;
    public static final short RT_SETACAIRDISTRIBUTIONFRONTRIGHT = 1005;
    public static final short RT_SETACAIRDISTRIBUTIONREARLEFT = 1006;
    public static final short RT_SETACAIRDISTRIBUTIONREARRIGHT = 1007;
    public static final short RT_SETACAIRVOLUMEFRONTLEFT = 1008;
    public static final short RT_SETACAIRVOLUMEFRONTRIGHT = 1009;
    public static final short RT_SETACAIRVOLUMEREARLEFT = 1010;
    public static final short RT_SETACAIRVOLUMEREARRIGHT = 1011;
    public static final short RT_SWITCHACECON = 1012;
    public static final short RT_SWITCHACAIRCIRCULATION = 1013;
    public static final short RT_SETACSYNCMODE = 1014;
    public static final short RT_SETACMIDDLEEXHAUSTION = 1015;
    public static final short RT_SWITCHACINDIRECTAIRVENTILATION = 1016;
    public static final short RT_SWITCHACSOLAR = 1017;
    public static final short RT_SWITCHAUXAUXHEATER = 1018;
    public static final short RT_SWITCHAUXVENTILATION = 1019;
    public static final short RT_SWITCHAUXHEATER = 1020;
    public static final short RT_SWITCHAUXQUICKHEATER = 1021;
    public static final short RT_SWITCHAUXENGINEPREHEATER = 1022;
    public static final short RT_SETAUXOPERATIONTIME = 1023;
    public static final short RT_SWITCHAUXTIMERSTATUS = 1024;
    public static final short RT_GETAUXTIMER = 1025;
    public static final short RT_SETAUXTIMER = 1026;
    public static final short RT_SETSEATHEATERFRONTLEFT = 1027;
    public static final short RT_SETSEATHEATERFRONTRIGHT = 1028;
    public static final short RT_SETSEATHEATERREARLEFT = 1029;
    public static final short RT_SETSEATHEATERREARRIGHT = 1030;
    public static final short RT_SETSEATVENTILATIONFRONTLEFT = 1031;
    public static final short RT_SETSEATVENTILATIONFRONTRIGHT = 1032;
    public static final short RT_SETSEATVENTILATIONREARLEFT = 1033;
    public static final short RT_SETSEATVENTILATIONREARRIGHT = 1034;
    public static final short RT_SHOWPOPUP = 1035;
    public static final short RT_CANCELPOPUP = 1036;
    public static final short RT_QUEUEPOPUP = 1037;
    public static final short RT_REQUESTPOPUP = 1038;
    public static final short RT_CANCELPOPUPNEW = 1039;
    public static final short RT_HMIISREADY = 1040;
    public static final short RT_SETBLOWERLOWERING = 1041;
    public static final short RP_RESPONSEAUXTIMER = 2000;
    public static final short RP_REQUESTPOPUP = 2001;
    public static final short RP_CANCELPOPUP = 2002;

    public void setACTempFrontLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACTempFrontRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACTempRearLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACTempRearRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirDistributionFrontLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirDistributionFrontRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirDistributionRearLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirDistributionRearRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirVolumeFrontLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirVolumeFrontRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirVolumeRearLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACAirVolumeRearRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchACEcon(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchACAircirculation(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setACSyncMode(int var1) throws DSINonFatalException, DSIFatalException;

    public void setACMiddleExhaustion(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchACIndirectAirVentilation(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchACSolar(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchAUXAuxHeater(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchAUXVentilation(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void switchAUXHeater(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchAUXQuickheater(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchAUXEnginePreHeater(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setAUXOperationTime(int var1) throws DSINonFatalException, DSIFatalException;

    public void switchAUXTimerStatus(int var1) throws DSINonFatalException, DSIFatalException;

    public void getAuxTimer(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAUXTimer(int var1, AUXTimer var2) throws DSINonFatalException, DSIFatalException;

    public void setSEATHeaterFrontLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSEATHeaterFrontRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSEATHeaterRearLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSEATHeaterRearRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSEATVentilationFrontLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSEATVentilationFrontRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSEATVentilationRearLeft(int var1) throws DSINonFatalException, DSIFatalException;

    public void setSEATVentilationRearRight(int var1) throws DSINonFatalException, DSIFatalException;

    public void showPopup(int var1, int var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void cancelPopup(int var1, int var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void queuePopup(int var1, int var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void requestPopup(int var1, int var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void cancelPopupNew(int var1, int var2, int var3, int var4, boolean var5) throws DSINonFatalException, DSIFatalException;

    public void hmiIsReady(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setBlowerLowering(boolean var1) throws DSINonFatalException, DSIFatalException;
}

