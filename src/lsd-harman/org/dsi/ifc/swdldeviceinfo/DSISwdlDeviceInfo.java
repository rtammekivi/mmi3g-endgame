/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.swdldeviceinfo;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSISwdlDeviceInfo
extends DSIGlobal {
    public static final int VERSION_MAJOR = 1;
    public static final int VERSION_MINOR = 1;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SUMMARYCHANGED = 1;
    public static final int UPDATEAMOUT_NOT_INITIALIZED = 0;
    public static final int UPDATEAMOUT_YES = 1;
    public static final int UPDATEAMOUT_NO = 2;
    public static final int UPDATEAMOUT_NOT_EXISTING = 3;
    public static final int UPDATEAMOUT_NOT_AVAILABLE = 4;
    public static final int UPDATEAMOUT_PARTIAL = 5;
    public static final int UPDATEAMOUT_INCOMPATIBLE = 6;
    public static final int UPDATEAMOUT_ERROR = 7;
    public static final int UPDATEAMOUT_CORRUPTED = 8;
    public static final int UPDATEAMOUT_NOT_ACTIVATED = 9;
    public static final int UPDATEAMOUT_CHECK_TIMEOUT = 10;
    public static final int UPDATEAMOUT_COMPONENT_NOT_REGISTERED = 11;
    public static final int UPDATEAMOUT_PACKET_ERROR = 12;
    public static final int UPDATEAMOUT_RESULT_ERROR = 13;
    public static final int SUMMARYRESULT_NOT_INITIALIZED = 0;
    public static final int SUMMARYRESULT_NO_UPDATE = 1;
    public static final int SUMMARYRESULT_SUCCESS = 2;
    public static final int SUMMARYRESULT_FAILED = 3;
    public static final int SUMMARYRESULT_NEW_MODULE = 4;
    public static final int SUMMARYRESULT_REMOVED_MODULE = 5;
    public static final int DEVICEINFOACCESSTYPE_NOT_INITIALIZED = 0;
    public static final int DEVICEINFOACCESSTYPE_SELECTION = 1;
    public static final int DEVICEINFOACCESSTYPE_SUMMARY = 2;
    public static final int DEVICEINFOACCESSTYPE_PRECONDITION = 3;
    public static final int DEVICEINFOACCESSTYPE_POSTCONDITION = 4;
    public static final int DETAILEDSUMMARYTYPES_NOT_INITIALIZED = 0;
    public static final int DETAILEDSUMMARYTYPES_REMOVED_MODULE = 1;
    public static final int DETAILEDSUMMARYTYPES_INTERNAL_ERROR_EXPECTED_VERSION_IS_SET = 2;
    public static final int DETAILEDSUMMARYTYPES_NEW_MODULE_VERSION = 3;
    public static final int DETAILEDSUMMARYTYPES_NO_UPDATE = 4;
    public static final int DETAILEDSUMMARYTYPES_CDVERSION_0_UNEXPECTED_UPDATE = 5;
    public static final int DETAILEDSUMMARYTYPES_CDVERSION_0 = 6;
    public static final int DETAILEDSUMMARYTYPES_NO_UPDATE_VERSION_UNCHANGED = 7;
    public static final int DETAILEDSUMMARYTYPES_NO_UPDATE_VERSION_CHANGED = 8;
    public static final int DETAILEDSUMMARYTYPES_NEW_MODULE_UPDATE_OK = 9;
    public static final int DETAILEDSUMMARYTYPES_UPDATE_OK = 10;
    public static final int DETAILEDSUMMARYTYPES_NEW_MODULE_UPDATE_FROM_0_OK = 11;
    public static final int DETAILEDSUMMARYTYPES_UPDATE_FROM_0_OK = 12;
    public static final int DETAILEDSUMMARYTYPES_MISSING = 13;
    public static final int DETAILEDSUMMARYTYPES_UNEXPECTED_UPDATE = 14;
    public static final int DETAILEDSUMMARYTYPES_INTERNAL_ERROR = 15;
    public static final int DETAILEDSUMMARYTYPES_NONE = 16;
    public static final int ERR_NOT_INITIALIZED = 0;
    public static final int ERR_DEVICE_ERROR = 1;
    public static final int ERR_USER_CANCELLED = 2;
    public static final int ERR_MEDIUM_ERROR = 3;
    public static final int ERR_MAX_TIME = 4;
    public static final int ERR_UNKNOWN = 5;
    public static final int ERR_SKIPPED_NO_DL_MODE = 6;
    public static final int ERR_SKIPPED = 7;
    public static final short RT_SETACCESSTYPE = 1000;
    public static final short RT_GETDEVICES = 1001;
    public static final short RT_SETDEVICE = 1002;
    public static final short RT_GETMODULES = 1003;
    public static final short RT_GETLANGUAGES = 1004;
    public static final short RT_GETERRORS = 1005;
    public static final short RT_SETMODULE = 1006;
    public static final short RT_ISDATAMODULE = 1007;
    public static final short RT_ISNOEXCLUSIVEBOLOUPDATE = 1008;
    public static final short RT_GETVERSIONS = 1009;
    public static final short RT_GETTARGETVERSIONS = 1010;
    public static final short RT_GETADDITIONALINFO = 1011;
    public static final short RT_TOGGLESELECTION = 1012;
    public static final short RT_GETFILENAMES = 1013;
    public static final short RT_GETFILEDETAILS = 1014;
    public static final short RT_GETINFOFILEPATH = 1015;
    public static final short RP_GETDEVICES = 2000;
    public static final short RP_GETMODULES = 2001;
    public static final short RP_GETLANGUAGES = 2002;
    public static final short RP_GETERRORS = 2003;
    public static final short RP_ISDATAMODULE = 2004;
    public static final short RP_ISNOEXCLUSIVEBOLOUPDATE = 2005;
    public static final short RP_GETVERSIONS = 2006;
    public static final short RP_GETTARGETVERSIONS = 2007;
    public static final short RP_GETADDITIONALINFO = 2008;
    public static final short RP_GETFILENAMES = 2009;
    public static final short RP_GETFILEDETAILS = 2010;
    public static final short RP_GETINFOFILEPATH = 2011;

    public void setAccessType(int var1) throws DSINonFatalException, DSIFatalException;

    public void getDevices() throws DSINonFatalException, DSIFatalException;

    public void setDevice(short var1) throws DSINonFatalException, DSIFatalException;

    public void getModules() throws DSINonFatalException, DSIFatalException;

    public void getLanguages() throws DSINonFatalException, DSIFatalException;

    public void getErrors() throws DSINonFatalException, DSIFatalException;

    public void setModule(short var1) throws DSINonFatalException, DSIFatalException;

    public void isDataModule() throws DSINonFatalException, DSIFatalException;

    public void isNoExclusiveBoloUpdate() throws DSINonFatalException, DSIFatalException;

    public void getVersions() throws DSINonFatalException, DSIFatalException;

    public void getTargetVersions() throws DSINonFatalException, DSIFatalException;

    public void getAdditionalInfo() throws DSINonFatalException, DSIFatalException;

    public void toggleSelection(short var1) throws DSINonFatalException, DSIFatalException;

    public void getFileNames() throws DSINonFatalException, DSIFatalException;

    public void getFileDetails(int var1) throws DSINonFatalException, DSIFatalException;

    public void getInfoFilePath() throws DSINonFatalException, DSIFatalException;
}

