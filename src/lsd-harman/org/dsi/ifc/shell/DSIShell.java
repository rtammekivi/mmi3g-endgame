/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.shell;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIShell
extends DSIGlobal {
    public static final int VERSION_MAJOR = 3;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 123;
    public static final int GENERATOR_PATCH = 4;
    public static final int CS_OPERABLE = 1;
    public static final int CS_NETWORK_ERROR = 2;
    public static final int CS_VOLTAGE_ERROR = 4;
    public static final int CS_TEMPERATURE_ERROR = 8;
    public static final int CS_STARTING = 16;
    public static final int CS_STARTFAILED = 32;
    public static final int CS_VERSION_MISMATCH = 64;
    public static final int CS_UNAVAILABLE = 128;
    public static final short RT_STARTCOMPONENT = 1000;
    public static final short RT_STOPCOMPONENT = 1001;
    public static final short RP_COMPONENTSTATE = 2000;

    public void startComponent(short var1, int var2, String var3) throws DSINonFatalException, DSIFatalException;

    public void stopComponent(short var1, int var2) throws DSINonFatalException, DSIFatalException;
}

