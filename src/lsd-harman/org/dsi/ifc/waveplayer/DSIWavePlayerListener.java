/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.waveplayer;

import org.dsi.ifc.base.DSIListener;

public interface DSIWavePlayerListener
extends DSIListener {
    public void updatePlayToneInfo(short var1, int var2);

    public void updateAudioRequest(int var1, int var2);

    public void setPlayTone(int var1);

    public void audioTrigger(int var1);
}

