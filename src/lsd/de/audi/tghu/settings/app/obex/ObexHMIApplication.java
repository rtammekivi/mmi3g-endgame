/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.obex;

import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.settings.app.ModelAccess;

public class ObexHMIApplication
implements HMIApplication {
    private LogChannel logger;
    private HMIService hmiService;

    public ObexHMIApplication(LogChannel logChannel, HMIService hMIService) {
        this.logger = logChannel;
        this.hmiService = hMIService;
        this.logger.log(10000000, 721908);
    }

    public HMIModel getModel(int n) {
        return ModelAccess.getModel(n);
    }

    public int getId() {
        return 77;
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
        this.logger.log(10000000, 721909, (long)n);
    }

    public void popupHidden(int n) {
        this.logger.log(10000000, 721910, (long)n);
    }

    public void popupRemoved(int n) {
        this.logger.log(10000000, 721911, (long)n);
    }

    public void screenVisible(int n) {
        this.logger.log(10000000, 721912, (long)n);
    }

    public void screenHidden(int n) {
        this.logger.log(10000000, 721913, (long)n);
    }

    void showPopup(int n) {
        this.logger.log(10000000, 721914, (long)n);
        switch (n) {
            case 110002: {
                this.hmiService.showPopup(n);
                this.logger.log(10000000, 721915, (long)n);
                return;
            }
        }
        this.logger.log(10000, 721916, (long)n);
    }

    public void removePopup(int n) {
        this.logger.log(10000000, 721917);
        this.hmiService.removePopup(n);
    }

    public String getText(int n) {
        return this.hmiService.getText(n);
    }
}

