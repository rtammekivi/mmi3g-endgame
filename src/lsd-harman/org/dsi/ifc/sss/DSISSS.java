/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sss;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSISSS
extends DSIGlobal {
    public static final int VERSION_MAJOR = 6;
    public static final int VERSION_MINOR = 2;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_GCFSTATE = 1;
    public static final int ATTR_AVAILABLELANGUAGES = 2;
    public static final int GCF_NOT_READY = 0;
    public static final int GCF_READY = 1;
    public static final int RESULT_RESULT_OK = 0;
    public static final int RESULT_ERROR_GENERAL = 1;
    public static final int ERROR_LANGUAGENOTSUPPORTED = 2;
    public static final short RT_GCFCOMMAND = 1000;
    public static final short RT_SETLANGUAGE = 1001;
    public static final short RP_GCFCOMMAND = 2000;
    public static final short RP_SETLANGUAGE = 2001;

    public void gcfCommand(String var1) throws DSINonFatalException, DSIFatalException;

    public void setLanguage(String var1) throws DSINonFatalException, DSIFatalException;
}

