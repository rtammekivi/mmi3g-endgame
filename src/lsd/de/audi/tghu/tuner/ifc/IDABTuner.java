/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.ifc;

import de.audi.atip.hmi.model.BufferedFolderListContentModel;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.ifc.ISimpleTuner;
import org.dsi.ifc.dabtuner.DSIDABTunerListener;

public interface IDABTuner
extends ISimpleTuner,
DSIDABTunerListener {
    public BufferedFolderListContentModel getFullDABList();

    public void dabSelected();

    public void selectService(int var1, long var2, int var4, short var5, int var6);

    public void selectServiceAndHighlight(int var1, TunerObjectContainer var2);

    public void selectNextService(int var1, boolean var2, boolean var3);

    public void selectEnsemble(int var1, int var2, int var3);

    public void switchLinking(int var1);

    public void switchAnnouncementMode(int var1);

    public void switchFrequencyTable(int var1);

    public void selectDataService(long var1, int var3, short var4, int var5);

    public int getCurSyncState();

    public int getCurLinkState();

    public void restartRadioTextTimer();

    public String getNameOfCurrentService();
}

