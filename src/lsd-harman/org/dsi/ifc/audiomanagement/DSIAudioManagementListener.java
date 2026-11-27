/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.audiomanagement;

import org.dsi.ifc.base.DSIListener;

public interface DSIAudioManagementListener
extends DSIListener {
    public void updateAMAvailable(boolean var1, int var2);

    public void stopConnection(int var1);

    public void pauseConnection(int var1);

    public void startConnection(int var1);

    public void errorConnection(int var1, int var2);

    public void fadedIn(int var1);

    public void responseActiveConnection(int var1, int var2);

    public void responseActiveEntertainmentConnection(int var1, int var2);
}

