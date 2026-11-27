/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.infotainmentrecorder;

import org.dsi.ifc.base.DSIListener;

public interface DSIInfotainmentRecorderListener
extends DSIListener {
    public void updateEnabledTriggers(boolean[] var1, int var2);

    public void updateAvailableFids(int[] var1, int var2);
}

