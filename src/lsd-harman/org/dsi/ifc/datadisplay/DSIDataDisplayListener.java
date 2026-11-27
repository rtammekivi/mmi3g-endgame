/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.datadisplay;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.datadisplay.CFrameStatus;
import org.dsi.ifc.datadisplay.CVersion;

public interface DSIDataDisplayListener
extends DSIListener {
    public void updateCombiState(int var1, int var2);

    public void updateCombiVersion(CVersion var1, int var2);

    public void updateNumOfStateLines(byte var1, int var2);

    public void updateNumOfListLines(byte var1, int var2);

    public void updateStateLineFrame(CFrameStatus var1, int var2);

    public void updateListFrame(CFrameStatus var1, int var2);

    public void updateRouteGuidanceFrame(CFrameStatus var1, int var2);

    public void frameState(int var1);
}

