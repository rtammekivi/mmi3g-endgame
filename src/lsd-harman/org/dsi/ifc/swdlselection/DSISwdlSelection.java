/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.swdlselection;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSISwdlSelection
extends DSIGlobal {
    public static final int VERSION_MAJOR = 2;
    public static final int VERSION_MINOR = 7;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_LAMECLIENTS = 1;
    public static final int ATTR_SOFTWAREENABLING = 2;
    public static final int ATTR_ILLEGALFSCS = 3;
    public static final int ATTR_AREFSCSSIGNED = 4;
    public static final int ATTR_LIMITEDLIFETIME = 5;
    public static final int ATTR_ENGINEERING = 6;
    public static final int ATTR_USERSWDL = 7;
    public static final int ATTR_RINGNOTOK = 8;
    public static final int ATTR_ENDDOWNLOAD = 9;
    public static final int ATTR_CONFIGCHECK = 10;
    public static final int ATTR_CONFIGPREPARE = 11;
    public static final int ATTR_CONFIGFINALIZE = 12;
    public static final int ATTR_INSERTEDSDCARDS = 13;
    public static final int RELEASERESULT_NOT_INITIALIZED = 0;
    public static final int RELEASERESULT_OK = 1;
    public static final int RELEASERESULT_ERROR_OPEN = 2;
    public static final int RELEASERESULT_ERROR_READ = 3;
    public static final int RELEASERESULT_ERROR_PARSE = 4;
    public static final int RELEASERESULT_ERROR_SIGNATURE = 5;
    public static final int RELEASERESULT_ERROR_CRC = 6;
    public static final int RELEASERESULT_ERROR_NO_RELEASES = 7;
    public static final int RELEASERESULT_ERROR_MEDIUM_UNAVAILABLE = 8;
    public static final int RELEASERESULT_ERROR_VARIANT = 9;
    public static final int RELEASERESULT_ERROR_REGION = 10;
    public static final int RELEASERESULT_ERROR_MEMORY = 11;
    public static final int METAINFORESULT_NOT_INITIALIZED = 0;
    public static final int METAINFORESULT_OK = 1;
    public static final int METAINFORESULT_ERROR_OPEN_METAINFO = 2;
    public static final int METAINFORESULT_ERROR_READ = 3;
    public static final int METAINFORESULT_ERROR_PARSE = 4;
    public static final int METAINFORESULT_ERROR_SIGNATURE = 5;
    public static final int METAINFORESULT_ERROR_CRC = 6;
    public static final int METAINFORESULT_ERROR_REGION = 7;
    public static final int METAINFORESULT_ERROR_MEDIUM_UNAVAILABLE = 8;
    public static final int METAINFORESULT_ERROR_VARIANT = 9;
    public static final int METAINFORESULT_ERROR_CRC_CHANGED = 10;
    public static final int MEDIUM_NOT_INITIALIZED = 0;
    public static final int MEDIUM_NFS = 1;
    public static final int MEDIUM_INTERNAL_DRIVE = 2;
    public static final int MEDIUM_USB_FS = 3;
    public static final int MEDIUM_SD_1 = 4;
    public static final int MEDIUM_SD_2 = 5;
    public static final int MEDIUM_CIFS = 6;
    public static final int MEDIUM_FS = 7;
    public static final int CONSISTENCY_NOT_INITIALIZED = 0;
    public static final int CONSISTENCY_OK = 1;
    public static final int CONSISTENCY_IMAGE_LAYOUT = 2;
    public static final int CONSISTENCY_APP_DEAD = 3;
    public static final int CONSISTENCY_EMERGENCY_DEAD = 4;
    public static final int CONSISTENCY_IOC_BOLO = 5;
    public static final int CONSISTENCY_USER_MODE = 6;
    public static final int CRYPTERR_NOT_INITIALIZED = 0;
    public static final int CRYPTERR_OK = 1;
    public static final int CRYPTERR_READ_ERROR = 2;
    public static final int CRYPTERR_WRITE_ERROR = 3;
    public static final int CRYPTERR_CRYPTO_ERROR = 4;
    public static final int CRYPTERR_ALGORITHM_UNKNOWN = 5;
    public static final int CRYPTERR_WRONG_KEY_SIZE = 6;
    public static final int CRYPTERR_OUT_OF_MEMORY = 7;
    public static final int FSC_NOT_INITIALIZED = -1;
    public static final int FSC_OK = 0;
    public static final int FSC_INVALID_SW_ID = 3;
    public static final int FSC_INVALID_CONTENT = 4;
    public static final int FSC_INVALID_SIGNATURE = 5;
    public static final int CONSISTENCY_EX_NOT_INITIALIZED = 0;
    public static final int CONSISTENCY_EX_OK = 1;
    public static final int CONSISTENCY_EX_IMAGE_LAYOUT = 2;
    public static final int CONSISTENCY_EX_APP_DEAD = 4;
    public static final int CONSISTENCY_EX_EMERGENCY_DEAD = 8;
    public static final int CONSISTENCY_EX_IOC_BOLO = 16;
    public static final int CONSISTENCY_EX_USER_SWDL_RUNNING = 32;
    public static final int CONSISTENCY_EX_WINZIP_CORRUPTED = 64;
    public static final int CONSISTENCY_EX_NOT_AUTHENTICATED = 128;
    public static final int CONSISTENCY_EX_INSUFFICIENT_SPACE = 256;
    public static final int FINALIZE_TARGET_INITIALIZED = 0;
    public static final int FINALIZE_TARGET_OK = 1;
    public static final int FINALIZE_TARGET_ERROR_SIZE = 2;
    public static final int FINALIZE_TARGET_ERROR_MOUNT_PATH = 4;
    public static final int FINALIZE_TARGET_ERROR_GENERAL = 3;
    public static final short RT_SETUSERSWDL = 1000;
    public static final short RT_SETGOTFOCUS = 1001;
    public static final short RT_GETMEDIA = 1002;
    public static final short RT_STORENFSIPADDRESS = 1003;
    public static final short RT_STORENFSPATH = 1004;
    public static final short RT_SETMEDIUM = 1005;
    public static final short RT_SETRELEASE = 1006;
    public static final short RT_GETUSERDEFINEDALLOWED = 1007;
    public static final short RT_SETINSTALLATIONTYPE = 1008;
    public static final short RT_SETTARGETLANGUAGE = 1009;
    public static final short RT_GETINCOMPATIBLEDEVICES = 1010;
    public static final short RT_CHECKCONSISTENCY = 1011;
    public static final short RT_STARTDOWNLOAD = 1012;
    public static final short RT_CREATECRITICALUNLOCK = 1013;
    public static final short RT_ABORTVERSIONUPLOAD = 1014;
    public static final short RT_ENDVERSIONUPLOAD = 1015;
    public static final short RT_STORECIFSSERVER = 1016;
    public static final short RT_STORECIFSPATH = 1017;
    public static final short RT_STORECIFSUSER = 1018;
    public static final short RT_STORECIFSPASSWORD = 1019;
    public static final short RT_UPDATESOFTWAREENABLING = 1020;
    public static final short RT_STOREFSPATH = 1021;
    public static final short RT_ENCRYPTFILE = 1022;
    public static final short RT_CHECKSIGNATURE = 1023;
    public static final short RT_GETPUBLICKEY = 1024;
    public static final short RT_CHECKSINGLEFSC = 1025;
    public static final short RT_CHECKCONSISTENCYEX = 1026;
    public static final short RT_DECRYPTFILE = 1027;
    public static final short RT_ABORTSETMEDIUM = 1028;
    public static final short RT_ABORTSETRELEASE = 1029;
    public static final short RT_GETFINALIZETARGETS = 1030;
    public static final short RT_SETFINALIZETARGET = 1031;
    public static final short RP_GETMEDIA = 2000;
    public static final short RP_STORENFSIPADDRESS = 2001;
    public static final short RP_SETMEDIUM = 2002;
    public static final short RP_SETRELEASE = 2003;
    public static final short RP_GETUSERDEFINEDALLOWED = 2004;
    public static final short RP_SETTARGETLANGUAGE = 2005;
    public static final short RP_GETINCOMPATIBLEDEVICES = 2006;
    public static final short RP_CHECKCONSISTENCY = 2007;
    public static final short RP_STARTVERSIONUPLOAD = 2008;
    public static final short RP_ENCRYPTFILE = 2009;
    public static final short RP_CHECKSIGNATURE = 2010;
    public static final short RP_GETPUBLICKEY = 2011;
    public static final short RP_CHECKSINGLEFSC = 2012;
    public static final short RP_DECRYPTFILE = 2013;
    public static final short RP_CHECKCONSISTENCYEX = 2014;
    public static final short RP_ABORTSETMEDIUM = 2015;
    public static final short RP_ABORTSETRELEASE = 2016;
    public static final short RP_GETFINALIZETARGETS = 2017;
    public static final short RP_SETFINALIZETARGET = 2018;

    public void setUserSwdl(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setGotFocus(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void getMedia() throws DSINonFatalException, DSIFatalException;

    public void storeNfsIpAddress(String var1) throws DSINonFatalException, DSIFatalException;

    public void storeNfsPath(String var1) throws DSINonFatalException, DSIFatalException;

    public void setMedium(int var1) throws DSINonFatalException, DSIFatalException;

    public void setRelease(long var1) throws DSINonFatalException, DSIFatalException;

    public void getUserDefinedAllowed() throws DSINonFatalException, DSIFatalException;

    public void setInstallationType(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void setTargetLanguage(short var1) throws DSINonFatalException, DSIFatalException;

    public void getIncompatibleDevices() throws DSINonFatalException, DSIFatalException;

    public void checkConsistency() throws DSINonFatalException, DSIFatalException;

    public void startDownload() throws DSINonFatalException, DSIFatalException;

    public void createCriticalUnlock() throws DSINonFatalException, DSIFatalException;

    public void abortVersionUpload() throws DSINonFatalException, DSIFatalException;

    public void endVersionUpload() throws DSINonFatalException, DSIFatalException;

    public void storeCifsServer(String var1) throws DSINonFatalException, DSIFatalException;

    public void storeCifsPath(String var1) throws DSINonFatalException, DSIFatalException;

    public void storeCifsUser(String var1) throws DSINonFatalException, DSIFatalException;

    public void storeCifsPassword(String var1) throws DSINonFatalException, DSIFatalException;

    public void updateSoftwareEnabling() throws DSINonFatalException, DSIFatalException;

    public void storeFsPath(String var1) throws DSINonFatalException, DSIFatalException;

    public void encryptFile(String var1, String var2, byte[] var3) throws DSINonFatalException, DSIFatalException;

    public void checkSignature(String var1, short[] var2, int var3, long var4) throws DSINonFatalException, DSIFatalException;

    public void getPublicKey() throws DSINonFatalException, DSIFatalException;

    public void checkSingleFsc(int var1) throws DSINonFatalException, DSIFatalException;

    public void checkConsistencyEx() throws DSINonFatalException, DSIFatalException;

    public void decryptFile(String var1, String var2, byte[] var3) throws DSINonFatalException, DSIFatalException;

    public void abortSetMedium() throws DSINonFatalException, DSIFatalException;

    public void abortSetRelease() throws DSINonFatalException, DSIFatalException;

    public void getFinalizeTargets() throws DSINonFatalException, DSIFatalException;

    public void setFinalizeTarget(int var1) throws DSINonFatalException, DSIFatalException;
}

