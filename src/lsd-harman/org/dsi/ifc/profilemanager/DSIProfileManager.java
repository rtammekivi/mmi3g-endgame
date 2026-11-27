/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.profilemanager;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIProfileManager
extends DSIGlobal {
    public static final int VERSION_MAJOR = 6;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_ACTIVEPROFILE = 1;
    public static final int ATTR_HOMEPROFILE = 2;
    public static final int ATTR_PROFILEINFO = 3;
    public static final int ATTR_DOWNLOADCOUNT = 4;
    public static final int ATTR_DEVICECONNECTED = 5;
    public static final int ATTR_DOWNLOADACTIVE = 6;
    public static final int ATTR_MAXLOCALENTRIES = 7;
    public static final int ATTR_MAXPHONEENTRIES = 8;
    public static final int ATTR_MAXTOPDESTENTRIES = 9;
    public static final int ATTR_MAXPHONECACHESIZE = 10;
    public static final short RT_DOWNLOADTOPROFILE = 1000;
    public static final short RT_RESTARTDOWNLOAD = 1001;
    public static final short RT_SELECTACTIVEPROFILE = 1002;
    public static final short RT_SETPIN = 1003;
    public static final short RT_SAVEPIN = 1004;
    public static final short RT_SETPROFILENAME = 1005;
    public static final short RT_DELETEPROFILES = 1006;
    public static final short RT_SETMAXIMUMENTRIES = 1007;
    public static final short RT_SETMAXIMUMCACHESIZE = 1008;
    public static final short RT_MOVEHOMEPROFILE = 1009;
    public static final short RT_ENTRYMETER = 1010;
    public static final short RT_ENABLEPHONEBOOKDOWNLOAD = 1011;
    public static final short RP_NEWDEVICECONNECTED = 2000;
    public static final short RP_DOWNLOADTOPROFILERESULT = 2001;
    public static final short RP_RESTARTDOWNLOADRESULT = 2002;
    public static final short RP_DOWNLOADFINISHED = 2003;
    public static final short RP_DEVICERECONNECT = 2004;
    public static final short RP_SELECTACTIVEPROFILERESULT = 2005;
    public static final short RP_SETPINRESULT = 2006;
    public static final short RP_SAVEPINRESULT = 2007;
    public static final short RP_SETPROFILENAMERESULT = 2008;
    public static final short RP_DELETEPROFILESRESULT = 2009;
    public static final short RP_MOVEHOMEPROFILERESULT = 2010;
    public static final short RP_ENTRYMETERRESULT = 2011;

    public void downloadToProfile(long var1) throws DSINonFatalException, DSIFatalException;

    public void restartDownload() throws DSINonFatalException, DSIFatalException;

    public void selectActiveProfile(long var1) throws DSINonFatalException, DSIFatalException;

    public void setPIN(String var1) throws DSINonFatalException, DSIFatalException;

    public void savePIN() throws DSINonFatalException, DSIFatalException;

    public void setProfileName(String var1) throws DSINonFatalException, DSIFatalException;

    public void deleteProfiles(long[] var1) throws DSINonFatalException, DSIFatalException;

    public void setMaximumEntries(long var1, long var3, long var5) throws DSINonFatalException, DSIFatalException;

    public void setMaximumCacheSize(long var1) throws DSINonFatalException, DSIFatalException;

    public void moveHomeProfile(long var1, boolean var3, boolean var4) throws DSINonFatalException, DSIFatalException;

    public void entryMeter() throws DSINonFatalException, DSIFatalException;

    public void enablePhonebookDownload() throws DSINonFatalException, DSIFatalException;
}

