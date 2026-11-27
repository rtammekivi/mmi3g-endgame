/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.tghu.tuner.ifc.ITunerGUIHandler;
import org.dsi.ifc.amfmtuner.RadioText;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.amfmtuner.WavebandInfo;

public interface ITunerAMFMGUIHandler
extends ITunerGUIHandler {
    public void setRadioText(RadioText var1);

    public void setStationList(Station[] var1);

    public void setSelectedStation(Station var1);

    public void setWavebandInfo(WavebandInfo[] var1);

    public void unblockList(boolean var1);

    public void blockList();

    public void switchStationNameDisplayMode(int var1);

    public boolean isBlockPTYUpdate();

    public void setBlockPTYUpdate(boolean var1);
}

