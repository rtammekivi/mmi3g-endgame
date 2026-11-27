/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carkombi;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.carkombi.InspectionReset;
import org.dsi.ifc.carkombi.SBCWarningSpeed;
import org.dsi.ifc.carkombi.SBordComputerDisplayData;
import org.dsi.ifc.carkombi.SClockDate;
import org.dsi.ifc.carkombi.SClockTime;
import org.dsi.ifc.carkombi.SResetBCParam;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarKombi
extends DSIGlobal {
    public static final int VERSION_MAJOR = 4;
    public static final int VERSION_MINOR = 4;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SIASERVICEDATA = 1;
    public static final int ATTR_SIAOILINSPECTION = 2;
    public static final int ATTR_CLOCKDATE = 3;
    public static final int ATTR_CLOCKTIME = 4;
    public static final int ATTR_CLOCKSOURCE = 5;
    public static final int ATTR_BCDISPLAY = 6;
    public static final int ATTR_BCWARNINGVELOCITY = 7;
    public static final int ATTR_SHIFTUPINDICATIONSTATUS = 8;
    public static final int ATTR_LANGUAGE = 9;
    public static final int ATTR_TEMPERATUREUNIT = 10;
    public static final int ATTR_DISTANCEUNIT = 11;
    public static final int ATTR_DISTANCESPEEDUNIT = 12;
    public static final int ATTR_PRESSUREUNIT = 13;
    public static final int ATTR_VOLUMEUNIT = 14;
    public static final int ATTR_CONSUMPTIONUNIT = 15;
    public static final int ATTR_CLOCKFORMAT = 16;
    public static final int ATTR_DATEFORMAT = 17;
    public static final int ATTR_BCCAPABILITIES = 18;
    public static final int ATTR_SIACAPABILITIES = 19;
    public static final int ATTR_SETTINGSCAPABILITES = 20;
    public static final int ATTR_BCDISPLAYMENUECAPABILITIES = 21;
    public static final int ATTR_BCLANGAUGE = 22;
    public static final int ATTR_CLOCKDATEBYUSERISCHANGED = 23;
    public static final int SERVICEDISTANCE_SIA_UNDEFINED = 0;
    public static final int SERVICEDISTANCE_SIA_NOTCALCULETED = 1;
    public static final int SERVICEDISTANCE_SIA_VALID_OVER_SERVICE_EVENT = 2;
    public static final int SERVICEDISTANCE_SIA_VALID_UNDER_SERVICE_EVENT = 3;
    public static final int DISTANCEUNIT_UNIT_KM = 0;
    public static final int DISTANCEUNIT_UNIT_MIL = 1;
    public static final int CLOCKSOURCE_NOT_VALID = 0;
    public static final int CLOCKSOURCE_QUARZ = 1;
    public static final int CLOCKSOURCE_DCF77_RADIO_CLOCK = 2;
    public static final int CLOCKSOURCE_GPS_CLOCK = 3;
    public static final int LANGUAGE_DEUTSCH = 0;
    public static final int LANGUAGE_UK_ENGLISH = 1;
    public static final int LANGUAGE_US_ENGLISH = 2;
    public static final int LANGUAGE_FRENCH = 3;
    public static final int LANGUAGE_ITALIAN = 4;
    public static final int LANGUAGE_SPANISH = 5;
    public static final int LANGUAGE_PORTUG = 6;
    public static final int LANGUAGE_POL = 7;
    public static final int LANGUAGE_RUSSIAN = 8;
    public static final int LANGUAGE_CZECH = 9;
    public static final int LANGUAGE_HUNGARIAN = 10;
    public static final int LANGUAGE_DANISH = 11;
    public static final int LANGUAGE_SWEDISH = 12;
    public static final int LANGUAGE_FINNISH = 13;
    public static final int LANGUAGE_DUTCH = 14;
    public static final int LANGUAGE_CHINA = 15;
    public static final int LANGUAGE_JAP = 16;
    public static final int TEMPRATUREUNIT_TEMP_C = 0;
    public static final int TEMPRATUREUNIT_TEMP_F = 1;
    public static final int DISTANCESPEEDUNIT_DIST_KM_PER_H = 0;
    public static final int DISTANCESPEEDUNIT_DIST_MIL_PER_H = 1;
    public static final int PRESSUREUNIT_PRESS_BAR = 0;
    public static final int PRESSUREUNIT_PRESS_PSI = 1;
    public static final int PRESSUREUNIT_PRESS_KPA = 2;
    public static final int VOLUMEUNIT_LITER = 0;
    public static final int VOLUMEUNIT_GALLON_UK = 1;
    public static final int VOLUMEUNIT_GALLON_US = 2;
    public static final int CLOCKDATEFORMAT_DAY_MONTH_YEAR = 0;
    public static final int CLOCKDATEFORMAT_MONTH_DAY_YEAR = 1;
    public static final int CLOCKDATEFORMAT_YEAR_MONTH_DAY = 2;
    public static final int CLOCKFORMAT_FORMAT_24_H = 0;
    public static final int CLOCKFORMAT_FORMAT_12_AM_PM = 1;
    public static final int CONSUMPTIONUNIT_MILES_PER_GALLON_UK = 0;
    public static final int CONSUMPTIONUNIT_MILES_PER_GALLON_US = 1;
    public static final int CONSUMPTIONUNIT_L_PER_100KM = 2;
    public static final int CONSUMPTIONUNIT_KM_PER_L = 3;
    public static final int AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_TEMP_NOT_AVAILABLE = 1;
    public static final int AVAILABILITY_AVAILABLE = 2;
    public static final short RT_INSPECTIONRESET = 1000;
    public static final short RT_SETCLOCKDATE = 1001;
    public static final short RT_SETCLOCKTIME = 1002;
    public static final short RT_SETCLOCKSOURCE = 1003;
    public static final short RT_SETBCDISPLAYDATA = 1004;
    public static final short RT_RESETBCDISPLAYDATA = 1005;
    public static final short RT_SETWARNINGVELOCITYDATA = 1006;
    public static final short RT_SETSHIFTUPINDICATION = 1007;
    public static final short RT_SETLANGUAGE = 1008;
    public static final short RT_SETPRESSUREUNIT = 1009;
    public static final short RT_SETVOLUMEUNIT = 1010;
    public static final short RT_SETTEMPERATUREUNIT = 1011;
    public static final short RT_SETDISTANCEUNIT = 1012;
    public static final short RT_SETDISTANCESPEEDUNIT = 1013;
    public static final short RT_SETCONSUMPTIONUNIT = 1014;
    public static final short RT_SETCLOCKFORMAT = 1015;
    public static final short RT_SETDATEFORMAT = 1016;
    public static final short RT_SETBCLANGUAGE = 1017;

    public void inspectionReset(InspectionReset var1) throws DSINonFatalException, DSIFatalException;

    public void setClockDate(SClockDate var1) throws DSINonFatalException, DSIFatalException;

    public void setClockTime(SClockTime var1) throws DSINonFatalException, DSIFatalException;

    public void setClockSource(int var1) throws DSINonFatalException, DSIFatalException;

    public void setBCDisplayData(SBordComputerDisplayData var1) throws DSINonFatalException, DSIFatalException;

    public void resetBCDisplayData(SResetBCParam var1) throws DSINonFatalException, DSIFatalException;

    public void setWarningVelocityData(SBCWarningSpeed var1) throws DSINonFatalException, DSIFatalException;

    public void setShiftUpIndication(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setLanguage(int var1) throws DSINonFatalException, DSIFatalException;

    public void setPressureUnit(int var1) throws DSINonFatalException, DSIFatalException;

    public void setVolumeUnit(int var1) throws DSINonFatalException, DSIFatalException;

    public void setTemperatureUnit(int var1) throws DSINonFatalException, DSIFatalException;

    public void setDistanceUnit(int var1) throws DSINonFatalException, DSIFatalException;

    public void setDistanceSpeedUnit(int var1) throws DSINonFatalException, DSIFatalException;

    public void setConsumptionUnit(int var1) throws DSINonFatalException, DSIFatalException;

    public void setClockFormat(int var1) throws DSINonFatalException, DSIFatalException;

    public void setDateFormat(int var1) throws DSINonFatalException, DSIFatalException;

    public void setBcLanguage(String var1) throws DSINonFatalException, DSIFatalException;
}

