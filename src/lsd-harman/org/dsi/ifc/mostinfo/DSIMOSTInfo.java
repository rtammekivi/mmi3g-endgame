/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.mostinfo;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIMOSTInfo
extends DSIGlobal {
    public static final int VERSION_MAJOR = 3;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_MOSTNODECOUNT = 1;
    public static final int ATTR_MOSTCOMMUNICATIONSTATE = 2;
    public static final int ATTR_DEVICEINFODATA = 3;
    public static final int MOSTCOMMUNICATIONSTATE_UNDEFINED = 0;
    public static final int MOSTCOMMUNICATIONSTATE_NOTOK = 1;
    public static final int MOSTCOMMUNICATIONSTATE_OK = 2;
    public static final int DEVICEINFODESCRIPTIONID_UNDEFINED = 0;
    public static final int DEVICEINFODESCRIPTIONID_VEHICLE_MANUFACTURER_ECU_HARWARE_NUMBER = 145;
    public static final int DEVICEINFODESCRIPTIONID_PROGRAMMING_DATE = 153;
    public static final int DEVICEINFODESCRIPTIONID_VEHICLE_MANUFACTURER_CODING_INDEX = 155;
    public static final int DEVICEINFODESCRIPTIONID_MOST_VERSION = 160;
    public static final int REQUESTSTATUS_UNDEFINED = 0;
    public static final int REQUESTSTATUS_ERROR = 1;
    public static final int REQUESTSTATUS_OK = 2;
    public static final short RT_DEVICEINFO = 1000;
    public static final short RT_FBLOCKLIST = 1001;
    public static final short RT_GROUPADDRESS = 1002;
    public static final short RP_DEVICEINFO = 2000;
    public static final short RP_FBLOCKLIST = 2001;
    public static final short RP_GROUPADDRESS = 2002;

    public void deviceInfo(short var1, int var2) throws DSINonFatalException, DSIFatalException;

    public void fBlockList(int var1) throws DSINonFatalException, DSIFatalException;

    public void groupAddress(short var1) throws DSINonFatalException, DSIFatalException;
}

