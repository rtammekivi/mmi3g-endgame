/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.addressbook;

import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIAddressbook
extends DSIGlobal {
    public static final int VERSION_MAJOR = 10;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_NEWENTRYAVAILABLE = 1;
    public static final int ATTR_VIEWSIZE = 2;
    public static final int ATTR_VIEWSIZE2ND = 3;
    public static final int ATTR_NEWTOPDESTINATIONENTRYAVAILABLE = 4;
    public static final int ATTR_ADBSTATE = 5;
    public static final int DMSSTATES_S_UNDEFINED = 0;
    public static final int DMSSTATES_S_INIT = 1;
    public static final int DMSSTATES_S_READY = 2;
    public static final int DMSSTATES_S_ERROR = 3;
    public static final int DMSSTATES_S_DIAGNOSE = 4;
    public static final int DMSSTATES_S_SHUTDOWN = 5;
    public static final int PHONETYPES_PH_BUSINESS = 2;
    public static final int PHONETYPES_PH_PRIVATE = 4;
    public static final int PHONETYPES_PH_MOBILE = 64;
    public static final int PHONETYPES_PH_ISDN = 2048;
    public static final int PHONETYPES_PH_VOICE = 8;
    public static final int PHONETYPES_PH_FAX = 16;
    public static final int PHONETYPES_PH_MSG_SVC = 32;
    public static final int PHONETYPES_PH_PAGER = 128;
    public static final int PHONETYPES_PH_BULLETIN_BOARD = 256;
    public static final int PHONETYPES_PH_MODEM = 512;
    public static final int PHONETYPES_PH_CAR = 1024;
    public static final int PHONETYPES_PH_VIDEO = 4096;
    public static final int NAVITYPES_NAV_BUSINESS = 32;
    public static final int NAVITYPES_NAV_PRIVATE = 16;
    public static final int WINDOWSTEPS_CURRENT_PAGE = 0;
    public static final int WINDOWSTEPS_NEXT_PAGE = 1;
    public static final int WINDOWSTEPS_PREVIOUS_PAGE = 2;
    public static final int WINDOWSTEPS_CURRENT_PLUS_PREVIOUS_PAGE = 3;
    public static final int WINDOWSTEPS_FIRST_PAGE = 4;
    public static final int WINDOWSTEPS_LAST_PAGE = 5;
    public static final int WINDOWSTEPS_GOTO_POSITION = 6;
    public static final int SORTORDER_LASTNAME_FIRSTNAME = 0;
    public static final int SORTORDER_FIRSTNAME_LASTNAME = 1;
    public static final int ENTRYTYPES_LOC_ENTRY = 0;
    public static final int ENTRYTYPES_ME_MIRROR = 1;
    public static final int ENTRYTYPES_SIM_MIRROR = 2;
    public static final int ENTRYTYPES_OPP_ENTRY = 3;
    public static final int INVALIDDATATYPES_INVALID_UNSPECIFIC = 0;
    public static final int INVALIDDATATYPES_INVALID_NEW_PROFILE = 1;
    public static final int INVALIDDATATYPES_INVALID_DL_COMPLETE = 2;
    public static final int INVALIDDATATYPES_INVALID_BT_DISCONNECTED_WITHIN_OPEN_PROFILE = 3;
    public static final int INVALIDDATATYPES_INVALID_BT_CONNECTED_WITHIN_OPEN_PROFILE = 4;
    public static final int PREFEREDNUMBER_NO_PREFERED_NUMBER = -1;
    public static final int VOICETAG_NO_VOICE_TAG = -1;
    public static final int VOICETAG_PROFIL_VOICE_TAGS = -2;
    public static final int VOICETAG_ALL_VOICE_TAGS = -3;
    public static final int ENTRYID_NO_ENTRY = 0;
    public static final int ADBSTATES_ADB_S_UNDEFINED = 0;
    public static final int ADBSTATES_ADB_S_READY = 1;
    public static final int ADBSTATES_ADB_S_SHUTDOWN = 2;
    public static final int VIEWTYPES_V_ADB_ALL = 0;
    public static final int VIEWTYPES_V_ADB_PHONE = 1;
    public static final int VIEWTYPES_V_ADB_NAVI = 2;
    public static final int VIEWTYPES_V_ADB_TOP_DESTINATIONS = 3;
    public static final int VIEWTYPES_V_ADB_VT = 4;
    public static final int VIEWTYPES_V_ADB_CAR = 5;
    public static final int VIEWTYPES_V_BT = 6;
    public static final int VIEWTYPES_V_USB_STICK = 7;
    public static final int VIEWTYPES_V_SD_CARD_LEFT = 8;
    public static final int VIEWTYPES_V_SD_CARD_RIGHT = 9;
    public static final int SUCCESSTYPES_SUCCESS_OK = 0;
    public static final int SUCCESSTYPES_SUCCESS_INTERNAL_ERROR = 1;
    public static final int SUCCESSTYPES_SUCCESS_WRONG_PARAMETER = 2;
    public static final int SUCCESSTYPES_SUCCESS_WRONG_STATE = 3;
    public static final short RT_INSERTENTRY = 1000;
    public static final short RT_GETENTRY = 1001;
    public static final short RT_UPDATEENTRY = 1002;
    public static final short RT_DELETEENTRY = 1003;
    public static final short RT_DELETEALL = 1004;
    public static final short RT_STARTVIEW = 1005;
    public static final short RT_VIEWWINDOW = 1006;
    public static final short RT_STARTSPELLER = 1007;
    public static final short RT_SPELLERADDCHARS = 1008;
    public static final short RT_SPELLERREMOVECHAR = 1009;
    public static final short RT_GETALLVOICETAGS = 1010;
    public static final short RT_DELETEVOICETAGS = 1011;
    public static final short RT_LOCKTEF = 1012;
    public static final short RT_GETENTRIESOFLIST = 1013;
    public static final short RT_RESOLVEPHONENUMBERS = 1014;
    public static final short RT_STARTVIEW2ND = 1015;
    public static final short RT_VIEWWINDOW2ND = 1016;
    public static final short RT_STARTSPELLER2ND = 1017;
    public static final short RT_SPELLERADDCHARS2ND = 1018;
    public static final short RT_SPELLERREMOVECHAR2ND = 1019;
    public static final short RT_DELETECUSTOMERDATA = 1020;
    public static final short RT_RESETTOFACTORYSETTINGS = 1021;
    public static final short RT_SETSORTORDER = 1022;
    public static final short RT_CREATEBACKUPFILE = 1023;
    public static final short RT_IMPORTBACKUPFILE = 1024;
    public static final short RT_SETLANGUAGE = 1025;
    public static final short RT_GETLISTOFENTRYIDS = 1026;
    public static final short RT_GETENTIREENTRIESOFLIST = 1027;
    public static final short RT_DELETEALLOPP = 1028;
    public static final short RP_INSERTENTRYRESULT = 2000;
    public static final short RP_GETENTRYRESULT = 2001;
    public static final short RP_UPDATEENTRYRESULT = 2002;
    public static final short RP_DELETEENTRYRESULT = 2003;
    public static final short RP_DELETEALLRESULT = 2004;
    public static final short RP_VIEWRESULT = 2005;
    public static final short RP_INVALIDDATA = 2006;
    public static final short RP_SPELLERRESULT = 2007;
    public static final short RP_GETALLVOICETAGSRESULT = 2008;
    public static final short RP_DELETEVOICETAGSRESULT = 2009;
    public static final short RP_LOCKTEFRESULT = 2010;
    public static final short RP_GETENTRIESOFLISTRESULT = 2011;
    public static final short RP_RESOLVEPHONENUMBERSRESULT = 2012;
    public static final short RP_VIEWRESULT2ND = 2013;
    public static final short RP_SPELLERRESULT2ND = 2014;
    public static final short RP_DELETECUSTOMERDATARESULT = 2015;
    public static final short RP_RESETTOFACTORYSETTINGSRESULT = 2016;
    public static final short RP_SETSORTORDERRESULT = 2017;
    public static final short RP_CREATEBACKUPFILERESULT = 2018;
    public static final short RP_IMPORTBACKUPFILERESULT = 2019;
    public static final short RP_GETLISTOFENTRYIDSRESULT = 2020;
    public static final short RP_GETENTIREENTRIESOFLISTRESULT = 2021;
    public static final short RP_DELETEALLOPPRESULT = 2022;

    public void insertEntry(ADBEntry var1) throws DSINonFatalException, DSIFatalException;

    public void getEntry(long var1) throws DSINonFatalException, DSIFatalException;

    public void updateEntry(ADBEntry var1, boolean var2) throws DSINonFatalException, DSIFatalException;

    public void deleteEntry(long var1) throws DSINonFatalException, DSIFatalException;

    public void deleteAll() throws DSINonFatalException, DSIFatalException;

    public void startView(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void viewWindow(long var1, int var3) throws DSINonFatalException, DSIFatalException;

    public void startSpeller(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void spellerAddChars(String var1) throws DSINonFatalException, DSIFatalException;

    public void spellerRemoveChar() throws DSINonFatalException, DSIFatalException;

    public void getAllVoiceTags() throws DSINonFatalException, DSIFatalException;

    public void deleteVoiceTags(long[] var1) throws DSINonFatalException, DSIFatalException;

    public void lockTEF(boolean var1) throws DSINonFatalException, DSIFatalException;

    public void getEntriesOfList(long[] var1) throws DSINonFatalException, DSIFatalException;

    public void resolvePhoneNumbers(String[] var1) throws DSINonFatalException, DSIFatalException;

    public void startView2nd(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void viewWindow2nd(long var1, int var3) throws DSINonFatalException, DSIFatalException;

    public void startSpeller2nd(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void spellerAddChars2nd(String var1) throws DSINonFatalException, DSIFatalException;

    public void spellerRemoveChar2nd() throws DSINonFatalException, DSIFatalException;

    public void deleteCustomerData() throws DSINonFatalException, DSIFatalException;

    public void resetToFactorySettings() throws DSINonFatalException, DSIFatalException;

    public void setSortOrder(int var1) throws DSINonFatalException, DSIFatalException;

    public void createBackupFile(String var1) throws DSINonFatalException, DSIFatalException;

    public void importBackupFile(String var1) throws DSINonFatalException, DSIFatalException;

    public void setLanguage(String var1) throws DSINonFatalException, DSIFatalException;

    public void getListOfEntryIDs(int var1) throws DSINonFatalException, DSIFatalException;

    public void getEntireEntriesOfList(long[] var1) throws DSINonFatalException, DSIFatalException;

    public void deleteAllOpp() throws DSINonFatalException, DSIFatalException;
}

