/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi.impl;

public class JDSIProperties {
    public static final String PROPERTY_JDSI3SOFTOSGI = "jdsi.3SoftOSGi";
    public static final String PROPERTY_JDSIDBGINFODISPATCHER = "jdsi.dbginfo_dispatcher";
    public static final String PROPERTY_JDSILOGFILE = "jdsi.logfile";
    public static final String PROPERTY_JDSILOGLEVEL = "jdsi.loglevel";
    public static final String PROPERTY_JDSILOGPORT = "jdsi.logport";
    public static final String PROPERTY_JDSINODISPATCHER = "jdsi.noDispatcher";
    public static final String PROPERTY_JDSINOSTATEREFLECTION = "jdsi.noStateReflection";
    public static final String PROPERTY_JDSINOTRACE = "jdsi.noTrace";
    public static final String PROPERTY_JDSIVERSIONVERIFICATIONDISABLED = "jdsi.versionVerificationDisabled";
    public static final String PROPERTY_JDSIUSEEXTERNALNAVIGATION = "jdsi.useExternalNavigation";
    public static final String PROPERTY_JDSIUSECHANNELEXTA = "jdsi.useChannelExtA";
    public static final String PROPERTY_JDSINOEXTERNALCOMPONENTCHECK = "jdsi.noExternalComponentCheck";

    public static boolean isPropertySet(String string) {
        String string2 = System.getProperty(string);
        if (null == string2) {
            return false;
        }
        if (string2.equalsIgnoreCase("true") || string2.equals("")) {
            return true;
        }
        return false;
    }

    public static final int getPropertyDbginfoDispatcher() {
        String string = System.getProperty(PROPERTY_JDSIDBGINFODISPATCHER);
        return null == string ? 0 : 1;
    }

    public static final String getPropertyLogFilename() {
        return System.getProperty(PROPERTY_JDSILOGFILE);
    }

    public static final String getPropertyLogLevel() {
        String string = System.getProperty(PROPERTY_JDSILOGLEVEL);
        if (null == string || 0 >= string.length()) {
            string = System.getProperty("dsi.debuglevel");
        }
        return string;
    }

    public static final String getPropertyLogPort() {
        return System.getProperty(PROPERTY_JDSILOGPORT);
    }

    public static boolean isPropertyNoDispatcher() {
        return JDSIProperties.isPropertySet(PROPERTY_JDSINODISPATCHER);
    }

    public static boolean isPropertyNoStateReflection() {
        return JDSIProperties.isPropertySet(PROPERTY_JDSINOSTATEREFLECTION);
    }

    public static boolean isPropertyNoTrace() {
        return JDSIProperties.isPropertySet(PROPERTY_JDSINOTRACE);
    }

    public static final boolean isPropertyUse3SoftOsgi() {
        return JDSIProperties.isPropertySet(PROPERTY_JDSI3SOFTOSGI);
    }

    public static boolean isVersionVerificationDisabled() {
        return JDSIProperties.isPropertySet(PROPERTY_JDSIVERSIONVERIFICATIONDISABLED);
    }

    public static boolean useChannelExtA() {
        if (null != System.getProperty(PROPERTY_JDSIUSEEXTERNALNAVIGATION)) {
            return JDSIProperties.isPropertySet(PROPERTY_JDSIUSEEXTERNALNAVIGATION);
        }
        if (null != System.getProperty(PROPERTY_JDSIUSECHANNELEXTA)) {
            return JDSIProperties.isPropertySet(PROPERTY_JDSIUSECHANNELEXTA);
        }
        return false;
    }
}

