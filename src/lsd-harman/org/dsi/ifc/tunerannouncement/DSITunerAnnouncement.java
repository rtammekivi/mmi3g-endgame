/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tunerannouncement;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSITunerAnnouncement
extends DSIGlobal {
    public static final int VERSION_MAJOR = 1;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_FILTER = 1;
    public static final int ATTR_AVAILABILITY = 2;
    public static final int ATTR_STATUS = 3;
    public static final int ATTR_STATIONNAME = 4;
    public static final int TYPE_UNDEFINED = 0;
    public static final int TYPE_FM_TA = 1;
    public static final int TYPE_FM_PTY31 = 2;
    public static final int TYPE_DAB_ALARM = 3;
    public static final int TYPE_DAB_TRAFFIC = 4;
    public static final int TYPE_DAB_TRANSPORT = 5;
    public static final int TYPE_DAB_WARNING = 6;
    public static final int TYPE_DAB_NEWS = 7;
    public static final int TYPE_DAB_AREA_WEATHER = 8;
    public static final int TYPE_DAB_EVENT_ANNOUNCEMENT = 9;
    public static final int TYPE_DAB_SPECIAL_EVENT = 10;
    public static final int TYPE_DAB_PROGRAM_INFORMATION = 11;
    public static final int TYPE_DAB_SPORT_REPORT = 12;
    public static final int TYPE_DAB_FINANCIAL_REPORT = 13;
    public static final int TYPE_NONE = 14;
    public static final int TYPE_ALL = 15;
    public static final short RT_SETFILTER = 1000;
    public static final short RT_ABORT = 1001;

    public void setFilter(int var1) throws DSINonFatalException, DSIFatalException;

    public void abort(int var1) throws DSINonFatalException, DSIFatalException;
}

