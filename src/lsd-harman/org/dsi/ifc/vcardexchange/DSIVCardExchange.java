/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.vcardexchange;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIVCardExchange
extends DSIGlobal {
    public static final int VERSION_MAJOR = 5;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_SDCARDLEFTINSERTED = 1;
    public static final int ATTR_SDCARDRIGHTINSERTED = 2;
    public static final int ATTR_USBSTICKINSERTED = 3;
    public static final int ATTR_SCANPROGRESS = 4;
    public static final int ATTR_IMPORTPROGRESS = 5;
    public static final int ATTR_OBJECTPUSHINPROGRESS = 6;
    public static final int ATTR_EXPORTPROGRESS = 7;
    public static final int ATTR_VIEWSIZE = 8;
    public static final int REASONTYPES_R_OKAY = 0;
    public static final int REASONTYPES_R_ADB_FULL = 1;
    public static final int REASONTYPES_R_USER_ABORT = 2;
    public static final int REASONTYPES_R_PROFILE_CHANGED = 4;
    public static final int REASONTYPES_R_MEDIA_REMOVED = 8;
    public static final int REASONTYPES_R_INVALID_LOCATION = 16;
    public static final int REASONTYPES_R_WRONG_FORMAT = 32;
    public static final int REASONTYPES_R_DUPLICATES = 64;
    public static final int LISTMODETYPES_LIST_ALL = 0;
    public static final int LISTMODETYPES_LIST_POSITIVE = 1;
    public static final int LISTMODETYPES_LIST_NEGATIVE = 2;
    public static final int EXPORTFORMATTYPES_EXPORT_FILEPERVCARD = 0;
    public static final int EXPORTFORMATTYPES_EXPORT_COMMONFILE = 1;
    public static final int MEDIAMOUNTTYPES_MEDIA_UNMOUNTED = 0;
    public static final int MEDIAMOUNTTYPES_MOUNTED_READ_ONLY = 1;
    public static final int MEDIAMOUNTTYPES_MOUNTED_READ_WRITE = 2;
    public static final short RT_STARTVIEW = 1000;
    public static final short RT_VIEWWINDOW = 1001;
    public static final short RT_STARTSPELLER = 1002;
    public static final short RT_SPELLERADDCHARS = 1003;
    public static final short RT_SPELLERREMOVECHAR = 1004;
    public static final short RT_IMPORTVCARD = 1005;
    public static final short RT_ABORTIMPORT = 1006;
    public static final short RT_EXPORTVCARD = 1007;
    public static final short RT_ABORTEXPORT = 1008;
    public static final short RT_SETSORTORDER = 1009;
    public static final short RP_VIEWRESULT = 2000;
    public static final short RP_INVALIDDATA = 2001;
    public static final short RP_SPELLERRESULT = 2002;
    public static final short RP_IMPORTVCARDRESULT = 2003;
    public static final short RP_EXPORTVCARDRESULT = 2004;
    public static final short RP_SETSORTORDERRESULT = 2005;

    public void startView(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void viewWindow(long var1, int var3) throws DSINonFatalException, DSIFatalException;

    public void startSpeller(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void spellerAddChars(String var1) throws DSINonFatalException, DSIFatalException;

    public void spellerRemoveChar() throws DSINonFatalException, DSIFatalException;

    public void importVCard(int var1, int var2, long[] var3) throws DSINonFatalException, DSIFatalException;

    public void abortImport() throws DSINonFatalException, DSIFatalException;

    public void exportVCard(int var1, String var2, int var3, int var4, long[] var5) throws DSINonFatalException, DSIFatalException;

    public void abortExport() throws DSINonFatalException, DSIFatalException;

    public void setSortOrder(int var1) throws DSINonFatalException, DSIFatalException;
}

