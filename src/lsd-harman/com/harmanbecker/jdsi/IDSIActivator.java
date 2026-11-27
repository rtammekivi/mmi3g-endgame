/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.jdsi;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public interface IDSIActivator {
    public boolean startServiceAdapter(String var1, Integer var2) throws DSIFatalException, DSINonFatalException;

    public boolean stopServiceAdapter(String var1, Integer var2) throws DSIFatalException, DSINonFatalException;
}

