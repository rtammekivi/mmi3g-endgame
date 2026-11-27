/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.carsuspensioncontrol;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICarSuspensionControl
extends DSIGlobal {
    public static final int VERSION_MAJOR = 2;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_CHARISMACAPABILITIES = 1;
    public static final int ATTR_CHARISMADRIVECONCEPT = 2;
    public static final int ATTR_CHARISMASTEERING = 3;
    public static final int ATTR_CHARISMASUSPENSIONCONTROL = 4;
    public static final int ATTR_CHARISMAQUATTROSPORT = 5;
    public static final int ATTR_CHARISMAACTIVEPROFILE = 6;
    public static final int ATTR_CHARISMAAMBIENCELIGHT = 7;
    public static final int ATTR_CHARISMAACTIVESEAT = 8;
    public static final int ATTR_CHARISMASTEERINGLIGHT = 9;
    public static final int ATTR_CHARISMASOUND = 10;
    public static final int ATTR_CHARISMABELTPRETENSIONER = 11;
    public static final int ATTR_CHARISMAACC = 12;
    public static final int ATTR_AIRSUSPENSIONCAPABILITIES = 13;
    public static final int ATTR_AIRSUSPENSIONACTIVEPROFILE = 14;
    public static final int ATTR_AIRSUSPENSIONACTUALNIVEAU = 15;
    public static final int ATTR_AIRSUSPENSIONTARGETNIVEAU = 16;
    public static final int ATTR_AIRSUSPENSIONLIFTVEHICLE = 17;
    public static final int ATTR_AIRSUSPENSIONSINKVEHICLE = 18;
    public static final int ATTR_AIRSUSPENSIONLOADINGMODE = 19;
    public static final int ATTR_AIRSUSPENSIONTRAILERMODE = 20;
    public static final int ATTR_AIRSUSPENSIONCARJACKMODE = 21;
    public static final int AVAILABILITY_AVAILABILITY_NOT_AVAILABLE = 0;
    public static final int AVAILABILITY_AVAILABILITY_TEMP_NOT_AVAILABLE = 1;
    public static final int AVAILABILITY_AVAILABILITY_AVAILABLE = 2;
    public static final int CHARISMAPROFILES_CHARISMAPROFILES_NONE = 0;
    public static final int CHARISMAPROFILES_CHARISMAPROFILES_DYNAMIC = 1;
    public static final int CHARISMAPROFILES_CHARISMAPROFILES_AUTOMATIC = 2;
    public static final int CHARISMAPROFILES_CHARISMAPROFILES_COMFORT = 3;
    public static final int CHARISMAPROFILES_CHARISMAPROFILES_INDIVIDUAL = 4;
    public static final int CHARISMAPROFILES_CHARISMAPROFILES_ECO = 5;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_NONE = 0;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_COMFORT = 1;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_AUTOMATIC = 2;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_DYNAMIC = 3;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_HIGHMODE1 = 4;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_HIGHMODE2 = 5;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_SPORT1 = 6;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_SPORT2 = 7;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_DRC_PROFILE1 = 8;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_DRC_PROFILE2 = 9;
    public static final int AIRSUSPENSIONPROFILES_AIRSUSPENSIONPROFILES_DRC_PROFILE3 = 10;
    public static final int AIRSUSPENSIONNIVEAU_AIRSUSPENSIONNIVEAU_NONE = 0;
    public static final int AIRSUSPENSIONNIVEAU_AIRSUSPENSIONNIVEAU_NIVEAU_LOW1 = 1;
    public static final int AIRSUSPENSIONNIVEAU_AIRSUSPENSIONNIVEAU_NIVEAU_LOW2 = 2;
    public static final int AIRSUSPENSIONNIVEAU_AIRSUSPENSIONNIVEAU_NIVEAU_NORMAL = 3;
    public static final int AIRSUSPENSIONNIVEAU_AIRSUSPENSIONNIVEAU_NIVEAU_HIGH1 = 4;
    public static final int AIRSUSPENSIONNIVEAU_AIRSUSPENSIONNIVEAU_NIVEAU_HIGH2 = 5;
    public static final int AIRSUSPENSIONDEVICE_DEVICE_AIRSUSPENSION = 0;
    public static final int AIRSUSPENSIONDEVICE_DEVICE_DYNAMICRIDECONTROL = 1;
    public static final int AIRSUSPENSIONMODEL_MODEL_NORMAL = 0;
    public static final int AIRSUSPENSIONMODEL_MODEL_SPORT = 1;
    public static final int AIRSUSPENSIONMODEL_MODEL_SUV = 2;
    public static final int AIRSUSPENSIONMODEL_MODEL_ALLROAD = 3;
    public static final short RT_SETCHARISMADRIVECONCEPT = 1000;
    public static final short RT_SETCHARISMASTEERING = 1001;
    public static final short RT_SETCHARISMASUSPENSIONCONTROL = 1002;
    public static final short RT_SETCHARISMAQUATTROSPORT = 1003;
    public static final short RT_SETCHARISMAAMBIENCELIGHT = 1004;
    public static final short RT_SETCHARISMAACTIVESEAT = 1005;
    public static final short RT_SETCHARISMASTEERINGLIGHT = 1006;
    public static final short RT_SETCHARISMASOUND = 1007;
    public static final short RT_SETCHARISMABELTPRETENSIONER = 1008;
    public static final short RT_SETCHARISMAACC = 1009;
    public static final short RT_SETCHARISMAACTIVEPROFILE = 1010;
    public static final short RT_SETAIRSUSPENSIONPROFILE = 1011;
    public static final short RT_SETAIRSUSPENSIONCARJACKMODE = 1012;
    public static final short RT_SETAIRSUSPENSIONTRAILERMODE = 1013;
    public static final short RT_SETAIRSUSPENSIONLOADINGMODE = 1014;

    public void setCharismaDriveConcept(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaSteering(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaSuspensionControl(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaQuattroSport(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaAmbienceLight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaActiveSeat(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaSteeringLight(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaSound(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaBeltPretensioner(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaACC(int var1) throws DSINonFatalException, DSIFatalException;

    public void setCharismaActiveProfile(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAirSuspensionProfile(int var1) throws DSINonFatalException, DSIFatalException;

    public void setAirsuspensionCarJackMode(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setAirsuspensionTrailerMode(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setAirsuspensionLoadingMode(boolean var1) throws DSINonFatalException, DSIFatalException;
}

