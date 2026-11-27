/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.tghu.tuner.app.sdars.SDARSAdvisoryHandler;
import de.audi.tghu.tuner.ifc.ISimpleTuner;
import org.dsi.ifc.sdarstuner.DSISDARSTunerListener;
import org.dsi.ifc.sdarstuner.StationInfo;

public interface ISDARSTuner
extends ISimpleTuner,
DSISDARSTunerListener {
    public void selectNextStation(boolean var1);

    public void selectStation(StationInfo var1);

    public void selectStation(int var1, int var2);

    public void selectStationAndHighlight(StationInfo var1, boolean var2);

    public void sdarsSelected();

    public void stationListEntered();

    public SDARSAdvisoryHandler getAdvisoryHandler();
}

