/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.swdl.app.ProgressManager;
import de.audi.tghu.swdl.app.SWDLListHandler;
import de.audi.tghu.swdl.app.SwdlApp;
import java.util.ArrayList;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;

public class SWDLProgressListHandler
extends SWDLListHandler {
    private ArrayList progressData;
    private ProgressManager progressManager = null;

    public SWDLProgressListHandler(ProgressManager progressManager, ListModelApp listModelApp) {
        super(listModelApp, listModelApp.getID(), 3);
        this.progressManager = progressManager;
        this.progressData = new ArrayList();
    }

    final ProgressManager getProgressManager() {
        return this.progressManager;
    }

    public ListCell[] getNewRow() {
        ListCell[] listCellArray = new ListCell[this.getNrCol()];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new TextListCell("");
        listCellArray[2] = new IntegerListCell(-1, 99);
        return listCellArray;
    }

    void logList(String string, DeviceOverviewProgress[] deviceOverviewProgressArray) {
        SwdlApp.logDSI.log(10000000, 0x110171, (Object)string);
        if (SwdlApp.logDSI.getCurrentLogThreshold() == 100000000) {
            for (int i = 0; i < deviceOverviewProgressArray.length; ++i) {
                SwdlApp.logDSI.log(100000000, 1114482, (Object)deviceOverviewProgressArray[i].fileName, (long)deviceOverviewProgressArray[i].progress);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        if (this.getListId() == n) {
            ListCell[] listCellArray = new ListCell[this.getNrCol()];
            if (this.getList().getRow(n2, listCellArray)) {
                this.getProgressManager().selectForDetails(((TextListCell)listCellArray[0]).getText());
                this.getList().fireEvent(0);
            }
        } else {
            SwdlApp.logDSI.log(100000, 1114483, (long)n, (long)this.getListId());
        }
    }

    private synchronized void resetProgress() {
        this.progressData.clear();
    }

    private synchronized void updateProgress(DeviceOverviewProgress deviceOverviewProgress) {
        for (int i = 0; i < this.progressData.size(); ++i) {
            DeviceOverviewProgress deviceOverviewProgress2 = this.getProgressData(i);
            if (deviceOverviewProgress2.fileName.equals(deviceOverviewProgress.fileName)) {
                if (deviceOverviewProgress.progress >= 0) {
                    this.progressData.set(i, deviceOverviewProgress);
                } else {
                    this.progressData.remove(i);
                }
                return;
            }
        }
        if (deviceOverviewProgress.progress >= 0) {
            this.progressData.add(deviceOverviewProgress);
        }
    }

    private DeviceOverviewProgress getProgressData(int n) {
        return (DeviceOverviewProgress)this.progressData.get(n);
    }

    public void updateList(DeviceOverviewProgress[] deviceOverviewProgressArray) {
        this.logList("Progress", deviceOverviewProgressArray);
        this.resetProgress();
        for (int i = 0; i < deviceOverviewProgressArray.length; ++i) {
            this.updateProgress(deviceOverviewProgressArray[i]);
        }
        this.adjustListLength(this.progressData.size());
        ListCell[] listCellArray = new ListCell[this.getNrCol()];
        int n = 0;
        for (int i = 0; i < this.progressData.size(); ++i) {
            DeviceOverviewProgress deviceOverviewProgress = this.getProgressData(i);
            if (!(deviceOverviewProgress.progress < 0)) {
                this.getList().getRow(n, listCellArray);
                ((TextListCell)listCellArray[0]).setText(deviceOverviewProgress.fileName);
                ((TextListCell)listCellArray[1]).setText("" + deviceOverviewProgress.progress + "%");
                ((IntegerListCell)listCellArray[2]).setValue(i);
                this.getList().setRow(n, listCellArray);
                ++n;
            }
        }
    }
}

