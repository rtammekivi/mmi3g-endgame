/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.google;

import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public interface DSIGoogle
extends DSIBase {
    public void poiStartSelection(String var1, int var2, int var3, int var4) throws DSINonFatalException, DSIFatalException;

    public void poiStartSelection(String var1, String var2, int var3) throws DSINonFatalException, DSIFatalException;

    public void poiStopSelection() throws DSINonFatalException, DSIFatalException;

    public void poiRequestValueList(int var1, int var2) throws DSINonFatalException, DSIFatalException;
}

