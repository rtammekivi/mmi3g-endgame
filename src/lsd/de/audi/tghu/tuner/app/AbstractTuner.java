/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.tghu.tuner.app.BandListHandler;
import de.audi.tghu.tuner.app.MemoryListHandler;
import de.audi.tghu.tuner.app.MemoryListToolTipHandler;
import de.audi.tghu.tuner.app.TunerActionProxyImpl;
import de.audi.tghu.tuner.app.TunerModelBank;
import de.audi.tghu.tuner.app.TunerSetupHandler;
import de.audi.tghu.tuner.app.TunerStorage;

public class AbstractTuner {
    public static final int INIT_MODE_AUDIO = 1000;
    public static final int INIT_MODE_LM = 1001;
    public static final int INIT_MODE_FULL = 1002;
    public static final int BAND_COMPONENT_FM = 1;
    public static final int BAND_COMPONENT_MW = 2;
    public static final int BAND_COMPONENT_LW = 3;
    public static final int BAND_COMPONENT_SW = 4;
    public static final int BAND_COMPONENT_DAB = 5;
    public static final int BAND_COMPONENT_DRM = 6;
    public static final int BAND_COMPONENT_SDARS = 7;
    public static final int TRUE = 1;
    public static final int FALSE = 0;
    public static final int ON = 0;
    public static final int OFF = 1;
    public static final int ENABLED = 1;
    public static final int DISABLED = 0;
    public static final int COMBI_CURSOR_POSITION_BAND = 0;
    public static final int COMBI_CURSOR_POSITION_LIST = 1;
    public static LogChannel logTunerAmFmDSI;
    public static LogChannel logTunerAmFmHD;
    public static LogChannel logTunerAmFmList;
    public static LogChannel logTunerHMI;
    public static LogChannel logTunerAnnounce;
    public static LogChannel logTunerMain;
    public static LogChannel logTunerTimer;
    public static LogChannel logTunerSDS;
    public static LogChannel logTunerAudio;
    public static LogChannel logTunerSM;
    public static LogChannel logTunerDd;
    private static TunerModelBank modelPool;
    public static Timer timerScan;
    public static Timer timerLongPress;
    public static Timer timerTunTemp;
    private static BandListHandler bandState;
    private static MemoryListHandler memoryState;
    private static MemoryListToolTipHandler memListToolTipHandler;
    private static TunerSetupHandler tunerSetup;
    private static TunerStorage storage;
    public static TunerActionProxyImpl ap;

    public int getId() {
        return 1;
    }

    public HMIModel getModel(int n) {
        return AbstractTuner.getModelPool().getModel(n);
    }

    public HMIModel[] getModels() {
        return new HMIModel[0];
    }

    public static int getComponentIdByWaveband(int n) {
        switch (n) {
            case 3: {
                return 2;
            }
            case 4: {
                return 3;
            }
            case 2: {
                return 4;
            }
        }
        return 1;
    }

    public static int getWavebandByComponentId(int n) {
        switch (n) {
            case 4: {
                return 2;
            }
            case 2: {
                return 3;
            }
            case 3: {
                return 4;
            }
        }
        return 1;
    }

    public static void setModelPool(TunerModelBank tunerModelBank) {
        modelPool = tunerModelBank;
    }

    public static TunerModelBank getModelPool() {
        if (modelPool == null) {
            modelPool = new TunerModelBank();
        }
        return modelPool;
    }

    public static void setBandState(BandListHandler bandListHandler) {
        bandState = bandListHandler;
    }

    public static BandListHandler getBandState() {
        if (bandState == null) {
            bandState = new BandListHandler();
        }
        return bandState;
    }

    public static void setMemoryState(MemoryListHandler memoryListHandler) {
        memoryState = memoryListHandler;
    }

    public static MemoryListHandler getMemoryState() {
        if (memoryState == null) {
            memoryState = new MemoryListHandler();
        }
        return memoryState;
    }

    public static void setMemoryTTH(MemoryListToolTipHandler memoryListToolTipHandler) {
        memListToolTipHandler = memoryListToolTipHandler;
    }

    public static MemoryListToolTipHandler getMemoryTTH() {
        if (memListToolTipHandler == null) {
            memListToolTipHandler = new MemoryListToolTipHandler();
        }
        return memListToolTipHandler;
    }

    public static void setTunerSetup(TunerSetupHandler tunerSetupHandler) {
        tunerSetup = tunerSetupHandler;
    }

    public static TunerSetupHandler getTunerSetup() {
        if (tunerSetup == null) {
            tunerSetup = new TunerSetupHandler();
        }
        return tunerSetup;
    }

    public static void setStorage(TunerStorage tunerStorage) {
        storage = tunerStorage;
    }

    public static TunerStorage getStorage() {
        if (storage == null) {
            storage = new TunerStorage();
        }
        return storage;
    }
}

