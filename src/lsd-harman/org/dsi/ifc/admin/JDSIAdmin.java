/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.admin;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public interface JDSIAdmin {
    public boolean startService(String var1, int var2) throws DSIFatalException, DSINonFatalException;

    public boolean stopService(String var1, int var2) throws DSIFatalException, DSINonFatalException;

    public boolean restartService(String var1, int var2) throws DSIFatalException, DSINonFatalException;

    public String[] diagnoseGetSummaryReceivedStreams();
}

