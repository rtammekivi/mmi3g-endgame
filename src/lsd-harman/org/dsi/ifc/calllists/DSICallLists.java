/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.calllists;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSICallLists
extends DSIGlobal {
    public static final int VERSION_MAJOR = 3;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_MEDATAVALIDITY = 1;
    public static final int ATTR_LASTDIALEDNUMBERSHU = 2;
    public static final int ATTR_LASTDIALEDNUMBERSME = 3;
    public static final int ATTR_LASTANSWEREDNUMBERSHU = 4;
    public static final int ATTR_LASTANSWEREDNUMBERSME = 5;
    public static final int ATTR_MISSEDNUMBERSHU = 6;
    public static final int ATTR_MISSEDNUMBERSME = 7;
    public static final int ATTR_MISSEDCALLINDICATOR = 8;
    public static final int ATTR_ISREVERTED = 9;
    public static final int DATAVALIDITY_DATAVALID = 0;
    public static final int DATAVALIDITY_DATAINVALID = 1;
    public static final int MISSEDCALL_NEW_MISSED_CALL = 0;
    public static final int MISSEDCALL_NO_NEW_MISSED_CALL = 1;
    public static final int CALLLISTS_CALLLIST_LD = 0;
    public static final int CALLLISTS_CALLLIST_RC = 1;
    public static final int CALLLISTS_CALLLIST_MC = 2;
    public static final int CALLLISTS_CALLLIST_ALL = 3;
    public static final short RT_RESETMISSEDCALLINDICATOR = 1000;
    public static final short RT_DELETEALL = 1001;
    public static final short RT_DELETEENTRY = 1002;
    public static final short RT_REVERTCALLSTACKS = 1003;

    public void resetMissedCallIndicator() throws DSINonFatalException, DSIFatalException;

    public void deleteAll(int var1) throws DSINonFatalException, DSIFatalException;

    public void deleteEntry(int var1, long var2) throws DSINonFatalException, DSIFatalException;

    public void revertCallstacks(boolean var1) throws DSINonFatalException, DSIFatalException;
}

