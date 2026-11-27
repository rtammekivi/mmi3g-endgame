/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.timer.Timer;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.StationListHandler;
import de.audi.tghu.tuner.ifc.ITunerAMFMGUIHandler;

public class TunerSetupHandler {
    public static boolean protectSettings = true;
    static final byte SETUP_SIZE = 8;
    static final byte UNUSED_AMFM_I_INDEX = 0;
    static final byte AF_MODE_INDEX = 1;
    static final byte REG_MODE_INDEX = 2;
    static final byte RECP_PREF_MODE_INDEX = 3;
    static final byte HD_MODE_INDEX = 4;
    static final byte HD_INFO_MODE_INDEX = 5;
    static final byte STATION_SORT_INDEX = 7;
    public static final byte DAB_LBAND_MODE_INDEX = 0;
    public static final byte DAB_STATION_TRACE_INDEX = 1;
    static final int DISPLAY_MODE_OFF = 1;
    static final int DISPLAY_MODE_ON = 0;
    static final int DISPLAY_MODE_VAR = 2;
    private boolean scanBand = false;

    public TunerSetupHandler() {
        AbstractTuner.getModelPool().tunSetupAnnFilterList.setMaxRows(4);
        AbstractTuner.getModelPool().tunSetupAnnFilterList.setMaxColumns(2);
        for (int i = 0; i < 4; ++i) {
            ListCell[] listCellArray = new ListCell[2];
            listCellArray[0] = new IntegerListCell(i);
            listCellArray[1] = new IntegerListCell(0);
            AbstractTuner.getModelPool().tunSetupAnnFilterList.addRow(listCellArray);
        }
    }

    public boolean isLastStationModeOn() {
        return AbstractTuner.getModelPool().showLastStationsChoice.getValue() == 1 ? false : true;
    }

    public void setRecepPrefModeLocal(boolean bl) {
        AbstractTuner.getModelPool().receptionPreferenceChoice.setValue(bl ? 0 : 1);
        AbstractTuner.getStorage().storeAMFMSetup();
    }

    public boolean isRecepPrefModeLocal() {
        return AbstractTuner.getModelPool().receptionPreferenceChoice.getValue() == 1 ? false : true;
    }

    public void setStationSortChoice() {
        AbstractTuner.getStorage().storeStationSortMode(AbstractTuner.getModelPool().tunSetupFMStationSortChoice.getValue());
    }

    public void setRegMode(int n) {
        int n2;
        switch (n) {
            case 1: {
                n2 = 0;
                break;
            }
            case 2: {
                n2 = 1;
                break;
            }
            default: {
                n2 = 1;
            }
        }
        AbstractTuner.getModelPool().tunSetupFMLocalStationsChoice.setValue(n2);
        AbstractTuner.getModelPool().regionalChoice.setValue(n2);
        AbstractTuner.getStorage().storeAMFMSetup();
    }

    public int getRegMode() {
        return AbstractTuner.getModelPool().regionalChoice.getValue();
    }

    public void setSetup(int[] nArray) {
        if (nArray == null && (nArray = TunerConfiguration.getDefaultSetup()) == null) {
            return;
        }
        if (nArray.length == 0) {
            AbstractTuner.logTunerMain.log(1000000, 65541);
            nArray = TunerConfiguration.getDefaultSetup();
            if (nArray == null) {
                nArray = TunerConfiguration.getDefaultSetup();
            }
        }
        TunerProxyManager.getInstance().getAmFmTuner().switchAF(true);
        AbstractTuner.getModelPool().receptionPreferenceChoice.setValue(nArray[3]);
        AnnouncementHandler.getInstance().setActiveFilter(AbstractTuner.getStorage().loadTASetup());
        ((ListListener)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).itemSelected(10167, nArray[4], 0);
        ((ListListener)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).itemSelected(10168, nArray[5], 0);
        AbstractTuner.getStorage().amFmSetupProcessed = true;
    }

    public void setStationListSortModeFromPersistence(int n, StationListHandler stationListHandler) {
        if (Utilities.isEU()) {
            AbstractTuner.getModelPool().tunSetupFMStationSortChoice.setValue(n);
            if (n == 1) {
                stationListHandler.setSortAlgo(1);
            } else {
                stationListHandler.setSortAlgo(0);
            }
        } else {
            AbstractTuner.getModelPool().tunSetupFMStationSortChoice.setValue(1);
            stationListHandler.setSortAlgo(2);
        }
    }

    public void switchStationDisplayMode(int n) {
        ((ITunerAMFMGUIHandler)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).switchStationNameDisplayMode(n);
        AbstractTuner.getStorage().storeStationDisplayMode(n);
    }

    public void cancelTimer(Timer timer) {
    }

    public boolean isScanBand() {
        return this.scanBand;
    }

    public void setScanBand(boolean bl) {
        this.scanBand = bl;
    }
}

