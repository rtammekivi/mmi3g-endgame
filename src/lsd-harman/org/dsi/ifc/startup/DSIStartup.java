/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.startup;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSIStartup
extends DSIGlobal {
    public static final int VERSION_MAJOR = 1;
    public static final int VERSION_MINOR = 2;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_DOMAINSTATUS_ROOT = 1;
    public static final int ATTR_DOMAINSTATUS_TUNER = 2;
    public static final int ATTR_DOMAINSTATUS_MEDIA = 3;
    public static final int ATTR_DOMAINSTATUS_ADDRESSBOOK = 4;
    public static final int ATTR_DOMAINSTATUS_PHONE = 5;
    public static final int ATTR_DOMAINSTATUS_NAV = 6;
    public static final int ATTR_DOMAINSTATUS_INFO = 7;
    public static final int ATTR_DOMAINSTATUS_CAR = 8;
    public static final int ATTR_DOMAINSTATUS_AUDIO = 9;
    public static final int ATTR_DOMAINSTATUS_SDS = 10;
    public static final int ATTR_DOMAINSTATUS_SWDL = 11;
    public static final int ATTR_DOMAINSTATUS_EARLYAPPS = 12;
    public static final int ATTR_DOMAINSTATUS_POSTSTARTUP = 13;
    public static final int DOMAINID_STARTUP_DOMAIN_UNKNOWN = 0;
    public static final int DOMAINID_STARTUP_DOMAIN_ROOT = 1;
    public static final int DOMAINID_STARTUP_DOMAIN_TUNER = 2;
    public static final int DOMAINID_STARTUP_DOMAIN_MEDIA = 3;
    public static final int DOMAINID_STARTUP_DOMAIN_ADDRESSBOOK = 4;
    public static final int DOMAINID_STARTUP_DOMAIN_PHONE = 5;
    public static final int DOMAINID_STARTUP_DOMAIN_NAV = 6;
    public static final int DOMAINID_STARTUP_DOMAIN_INFO = 7;
    public static final int DOMAINID_STARTUP_DOMAIN_CAR = 8;
    public static final int DOMAINID_STARTUP_DOMAIN_AUDIO = 9;
    public static final int DOMAINID_STARTUP_DOMAIN_SDS = 10;
    public static final int DOMAINID_STARTUP_DOMAIN_SWDL = 11;
    public static final int DOMAINID_STARTUP_DOMAIN_EARLY_APPS = 12;
    public static final int DOMAINID_STARTUP_DOMAIN_POST = 13;
    public static final int DOMAINID_STARTUP_DOMAIN_NUM = 14;
    public static final int DOMAINSTATE_STARTUP_DOMAIN_STATE_NOT_INIT = 0;
    public static final int DOMAINSTATE_STARTUP_DOMAIN_STATE_NOT_STARTED = 1;
    public static final int DOMAINSTATE_STARTUP_DOMAIN_STATE_AUDIBLE = 2;
    public static final int DOMAINSTATE_STARTUP_DOMAIN_STATE_OPERABLE = 3;
    public static final int DOMAINSTATE_STARTUP_DOMAIN_STATE_FULLY_OPERABLE = 4;
    public static final int DOMAINSTATE_STARTUP_DOMAIN_STATE_ERROR = 5;
    public static final short RT_STARTDOMAIN = 1000;
    public static final short RP_STARTDOMAIN = 2000;

    public void startDomain(int var1, int var2) throws DSINonFatalException, DSIFatalException;
}

