/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.tghu.tuner.ifc.IStationListHandler;

public interface ITunerGUIHandler
extends ListListener,
ChoiceListener,
RangeListener {
    public static final int SCAN_MODE_STOP = 0;
    public static final int SCAN_MODE_START = 1;
    public static final int SCAN_MODE_CONTINUE = 2;

    public void scan(int var1);

    public void itemLongSelected(int var1, int var2);

    public boolean isInitialized();

    public IStationListHandler getStationListHandler();

    public void setPowerState(int var1);

    public void releaseCommonModels();

    public void occupyCommonModels();

    public void flushModelGroup();
}

