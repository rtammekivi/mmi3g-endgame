/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;

public class BluetoothHMIApplication
implements HMIApplication {
    private LogChannel logger;
    private HMIService hmiService;

    public BluetoothHMIApplication(LogChannel logChannel, HMIService hMIService) {
        this.logger = logChannel;
        this.hmiService = hMIService;
        this.logger.log(10000000, 721673);
    }

    public HMIModel getModel(int n) {
        return ModelAccess.getModel(n);
    }

    public int getId() {
        return 12;
    }

    public HMIModel[] getModels() {
        return null;
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void popupVisible(int n) {
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
    }

    public void screenVisible(int n) {
    }

    public void screenHidden(int n) {
    }

    void showPopup(int n) {
        this.logger.log(10000000, 721674, (long)n);
        switch (n) {
            case 110001: {
                this.hmiService.showPopup(n);
                this.logger.log(10000000, 721675, (long)n);
                return;
            }
            case 110004: {
                this.hmiService.showPopup(n);
                this.logger.log(10000000, 721675, (long)n);
                return;
            }
        }
        this.logger.log(10000, 721676, (long)n);
    }

    public void removePopup(int n) {
        this.logger.log(10000000, 721677);
        this.hmiService.removePopup(110001);
    }

    public String getText(int n) {
        return this.hmiService.getText(n);
    }
}

