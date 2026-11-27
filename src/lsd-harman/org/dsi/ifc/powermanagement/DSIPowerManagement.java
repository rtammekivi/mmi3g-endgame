/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.powermanagement;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIPowerManagement
extends DSIGlobal {
    public static final int VERSION_MAJOR = 3;
    public static final int VERSION_MINOR = 4;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_POWERMANAGEMENTSTATE = 1;
    public static final int POWERSTATE_OFF = 0;
    public static final int POWERSTATE_ON = 1;
    public static final int POWERSTATE_ON_NODISPLAY = 2;
    public static final int POWERSTATE_STANDBY = 3;
    public static final int POWERSTATE_STANDBY_SHUTDOWN = 4;
    public static final int POWERSTATE_ON_SLEEPSCREEN = 5;
    public static final int POWERSTATE_ON_REARVIEW = 6;
    public static final int POWERSTATE_CRIT_TEMPR = 7;
    public static final int DEVICETYPE_POWERMANAGEMENT = 0;
    public static final short RT_SETHMIREADY = 1000;
    public static final short RT_REBOOTSYSTEM = 1001;
    public static final short RT_DISPLAYREADY = 1002;

    public void setHMIReady() throws DSINonFatalException, DSIFatalException;

    public void RebootSystem() throws DSINonFatalException, DSIFatalException;

    public void DisplayReady() throws DSINonFatalException, DSIFatalException;
}

