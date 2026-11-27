/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.persistence;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIPersistence
extends DSIGlobal {
    public static final int VERSION_MAJOR = 10;
    public static final int VERSION_MINOR = 1;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_ACTIVESQLDATABASEMEDIUM = 1;
    public static final int ERRORCODE_NO_ERRORS = 0;
    public static final int ERRORCODE_INVALID_NAMESPACE = 1;
    public static final int ERRORCODE_INVALID_KEY = 2;
    public static final int ERRORCODE_NOSPACE = 3;
    public static final int ERRORCODE_TRANSACTION_FAILED = 4;
    public static final int ERRORCODE_CORRUPT_DATA = 5;
    public static final int ERRORCODE_NO_DEVICE_AVAILABLE = 6;
    public static final int ERRORCODE_WRONG_PARAMETER_LENGTH = 7;
    public static final int ERRORCODE_STATUS_TIME_OUT = 8;
    public static final int ERRORCODE_DEVICE_BUSY = 9;
    public static final int ERRORCODE_DUMMY_DATA = 10;
    public static final int ERRORCODE_NOT_NOTIFIED = 11;
    public static final int NAMESPACE_SIS = 0;
    public static final int NAMESPACE_ENGINEERING = 1;
    public static final int NAMESPACE_DTC = 2;
    public static final int NAMESPACE_IOC = 3;
    public static final int NAMESPACE_DATABASE = 4;
    public static final int NAMESPACE_IRC = 5;
    public static final int NAMESPACE_RAC = 6;
    public static final int NAMESPACE_NDR = 7;
    public static final int RAM = 0;
    public static final int FLASH = 1;
    public static final int OTHER = 0;
    public static final int GREEN_MENU = 1;
    public static final int DIAGNOSIS = 2;
    public static final short RT_WRITEINT = 1000;
    public static final short RT_READINT = 1001;
    public static final short RT_WRITEBUFFER = 1002;
    public static final short RT_READBUFFER = 1003;
    public static final short RT_WRITESTRING = 1004;
    public static final short RT_READSTRING = 1005;
    public static final short RT_WRITEARRAY = 1006;
    public static final short RT_READARRAY = 1007;
    public static final short RT_WRITEINTSET = 1008;
    public static final short RT_READINTSET = 1009;
    public static final short RT_WRITESTRINGSET = 1010;
    public static final short RT_READSTRINGSET = 1011;
    public static final short RT_ENTERENGINEERINGSESSION = 1012;
    public static final short RT_EXITENGINEERINGSESSION = 1013;
    public static final short RT_GETVISIBLESYSTEMLANGUAGES = 1014;
    public static final short RT_FLUSHSQLDATABASE = 1015;
    public static final short RT_SETSQLDATABASEMEDIUM = 1016;
    public static final short RP_WRITEINT = 2000;
    public static final short RP_READINT = 2001;
    public static final short RP_WRITEBUFFER = 2002;
    public static final short RP_READBUFFER = 2003;
    public static final short RP_WRITESTRING = 2004;
    public static final short RP_READSTRING = 2005;
    public static final short RP_WRITEARRAY = 2006;
    public static final short RP_READARRAY = 2007;
    public static final short RP_WRITEINTSET = 2008;
    public static final short RP_READINTSET = 2009;
    public static final short RP_WRITESTRINGSET = 2010;
    public static final short RP_READSTRINGSET = 2011;
    public static final short RP_GETVISIBLESYSTEMLANGUAGES = 2012;
    public static final short RP_FLUSHSQLDATABASE = 2013;

    public void writeInt(int var1, long var2, int var4) throws DSINonFatalException, DSIFatalException;

    public void readInt(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void writeBuffer(int var1, long var2, byte[] var4) throws DSINonFatalException, DSIFatalException;

    public void readBuffer(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void writeString(int var1, long var2, String var4) throws DSINonFatalException, DSIFatalException;

    public void readString(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void writeArray(int var1, long var2, int[] var4) throws DSINonFatalException, DSIFatalException;

    public void readArray(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void writeIntSet(int var1, long var2, int var4, int[] var5) throws DSINonFatalException, DSIFatalException;

    public void readIntSet(int var1, long var2, int var4) throws DSINonFatalException, DSIFatalException;

    public void writeStringSet(int var1, long var2, int var4, String[] var5) throws DSINonFatalException, DSIFatalException;

    public void readStringSet(int var1, long var2, int var4) throws DSINonFatalException, DSIFatalException;

    public void enterEngineeringSession(int var1) throws DSINonFatalException, DSIFatalException;

    public void exitEngineeringSession(int var1) throws DSINonFatalException, DSIFatalException;

    public void getVisibleSystemLanguages() throws DSINonFatalException, DSIFatalException;

    public void flushSQLDatabase() throws DSINonFatalException, DSIFatalException;

    public void setSQLDatabaseMedium(int var1) throws DSINonFatalException, DSIFatalException;
}

