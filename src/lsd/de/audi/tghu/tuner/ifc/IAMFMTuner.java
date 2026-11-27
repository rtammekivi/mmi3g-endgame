/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.tghu.tuner.ifc.ISimpleTuner;
import org.dsi.ifc.amfmtuner.DSIAMFMTunerListener;

public interface IAMFMTuner
extends ISimpleTuner,
DSIAMFMTunerListener {
    public boolean autostore(boolean var1);

    public void changeWaveband(int var1, boolean var2);

    public void requestStationList();

    public void tuneStation(long var1, int var3, int var4);

    public void switchAF(boolean var1);

    public void switchReg(int var1);

    public void abortSeek();

    public void amfmSelected(int var1);

    public int getSelectStatus();
}

