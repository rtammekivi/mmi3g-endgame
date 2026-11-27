/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tmc;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.global.DSIGlobal;

public interface DSITmcOnRoute
extends DSIGlobal {
    public static final int VERSION_MAJOR = 6;
    public static final int VERSION_MINOR = 0;
    public static final int VERSION_BUILD = 0;
    public static final int GENERATOR_MAJOR = 1;
    public static final int GENERATOR_MINOR = 138;
    public static final int GENERATOR_PATCH = 3;
    public static final int ATTR_TMCMESSAGESAHEAD = 1;
    public static final int ATTR_URGENTMESSAGES = 2;
    public static final short RT_GETTMCMESSAGE = 1000;
    public static final short RP_TMCMESSAGE = 2000;

    public void getTmcMessage(int var1) throws DSINonFatalException, DSIFatalException;
}

