/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.displaymanagement;

import org.dsi.ifc.base.DSIListener;

public interface DSIDisplayManagementListener
extends DSIListener {
    public void getExtents(int var1, int var2, int var3);

    public void activeContext(int var1, int var2);

    public void fadeStarted(int var1, int var2);

    public void fadeComplete(int var1, int var2);

    public void getDisplayPower(int var1, int var2);

    public void getBrightness(int var1, int var2);

    public void getContrast(int var1, int var2);

    public void getColor(int var1, int var2);

    public void getTint(int var1, int var2);
}

