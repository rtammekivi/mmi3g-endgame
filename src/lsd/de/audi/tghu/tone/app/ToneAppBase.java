/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.storage.StorageManager;
import de.audi.tghu.tone.app.DSIHandlerBase;
import de.audi.tghu.tone.app.Logger;
import de.audi.tghu.tone.app.SoundListener;
import de.audi.tghu.tone.app.ToneModelBank;
import de.audi.tghu.tone.app.ToneStorage;
import de.audi.tghu.tone.app.conn.ConnectionStore;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.audiomanagement.DSIAudioManagementListener;
import org.dsi.ifc.sound.DSISound;

public abstract class ToneAppBase
implements HMIApplication {
    private static final int STATUS_LINE_MUTE_OFF = 0;
    private static final int STATUS_LINE_MUTE_ON = 1;
    static final int HMI_APP_ID = 10;
    public final Logger logger;
    final ToneModelBank modelBank;
    final ConnectionStore connStore;
    final HMIService hmiService;
    final ToneStorage storage;
    final SoundListener soundListener;

    ToneAppBase(Logger logger, HMIService hMIService, ConnectionStore connectionStore, ToneModelBank toneModelBank, StorageManager storageManager) {
        this.logger = logger;
        this.hmiService = hMIService;
        this.connStore = connectionStore;
        this.modelBank = toneModelBank;
        this.storage = new ToneStorage(storageManager, logger);
        this.soundListener = new SoundListener(this);
    }

    ToneAppBase(ToneAppBase toneAppBase) {
        this.logger = toneAppBase.logger;
        this.hmiService = toneAppBase.hmiService;
        this.connStore = toneAppBase.connStore;
        this.modelBank = toneAppBase.modelBank;
        this.storage = toneAppBase.storage;
        this.soundListener = toneAppBase.soundListener;
    }

    public abstract DSIHandlerBase getDSIHandler();

    abstract short[] getSoundNotifications();

    abstract DSIAudioManagementListener getDSIAudioManagementListener();

    void setDSISound(DSISound dSISound) {
        this.getDSIHandler().registerDSI(dSISound);
        this.setDSISoundNotifications();
    }

    void setDSISoundNotifications() {
        this.getDSIHandler().setDSISoundNotifications(this.soundListener, this.getSoundNotifications());
    }

    void setDSIAudioManagement(DSIAudioManagement dSIAudioManagement) {
        this.getDSIHandler().registerDSI(dSIAudioManagement);
    }

    Object addService(Object object) {
        this.logger.app.log(1000000, 655594, object);
        if (object == null) {
            return null;
        }
        if (object instanceof DSIAudioManagement) {
            this.setDSIAudioManagement((DSIAudioManagement)object);
            return object;
        }
        if (object instanceof DSISound) {
            this.setDSISound((DSISound)object);
            return object;
        }
        return null;
    }

    void removeService(Object object) {
        this.logger.app.log(1000000, 655595, object);
        if (object instanceof DSIAudioManagement) {
            this.getDSIHandler().deregisterDSIAudioManagement();
        } else if (object instanceof DSISound) {
            this.getDSIHandler().deregisterDSISound();
        }
    }

    void showMuteSymbol() {
        this.logger.app.log(10000000, 655596);
        this.modelBank.statusBarEntMuteChoice.setValue(1);
    }

    void hideMuteSymbol() {
        if (this.connStore.isStarted(8)) {
            this.logger.app.log(1000000, 655597);
        } else if (this.connStore.isStarted(96)) {
            this.logger.app.log(1000000, 655598);
        } else {
            this.logger.app.log(10000000, 655599);
            this.modelBank.statusBarEntMuteChoice.setValue(0);
        }
    }

    void updateActiveConnection(int n) {
        ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)this.hmiService.getModel(1));
        choiceModelApp.setValue(n);
    }

    void toggleOnOffButton() {
        int n = this.connStore.getStartedTaConnection();
        if (n == 0) {
            if (!this.connStore.isStarted(3)) {
                if (this.connStore.isEntMuteActive()) {
                    this.logger.app.log(10000000, 655600);
                    this.getDSIHandler().releaseConnection(8);
                } else if (!this.connStore.isMuteActive()) {
                    this.logger.app.log(10000000, 655601);
                    this.getDSIHandler().requestConnection(8);
                }
            } else {
                this.logger.app.log(10000000, 655602);
            }
        } else {
            this.logger.app.log(10000000, 655603, (long)n);
            this.getDSIHandler().releaseConnection(n);
        }
    }

    public int getId() {
        return 10;
    }

    public HMIModel getModel(int n) {
        return this.modelBank.getModel(n);
    }

    public HMIModel[] getModels() {
        int[] nArray = this.modelBank.getAllModelIds();
        HMIModel[] hMIModelArray = new HMIModel[nArray.length];
        for (int i = 0; i < hMIModelArray.length; ++i) {
            hMIModelArray[i] = this.modelBank.getModel(nArray[i]);
        }
        return hMIModelArray;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        switch (n) {
            case 3: {
                return (ButtonModelGUI)((Object)this.modelBank.volumeRange);
            }
            case 4: {
                return (ButtonModelGUI)((Object)this.modelBank.mflVolumeButton);
            }
        }
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return new ButtonModelGUI[]{(ButtonModelGUI)((Object)this.modelBank.volumeRange), (ButtonModelGUI)((Object)this.modelBank.mflVolumeButton)};
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
    }

    public void popupVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    public void screenVisible(int n) {
    }
}

