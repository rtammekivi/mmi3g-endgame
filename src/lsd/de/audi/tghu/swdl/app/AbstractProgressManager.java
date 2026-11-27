/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.PopupHandler;
import de.audi.tghu.swdl.app.ProgressManager;
import de.audi.tghu.swdl.app.SelectionManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlDeviceInfoDSIHandler;
import de.audi.tghu.swdl.app.SwdlProgressDSIHandler;

public abstract class AbstractProgressManager
implements ProgressManager {
    static final boolean SIMULATE = "true".equals(System.getProperty("SimulateSWDL"));
    SwdlApp swdlApp = null;

    public AbstractProgressManager(SwdlApp swdlApp) {
        this.swdlApp = swdlApp;
    }

    PopupHandler getPopupHandler() {
        return this.swdlApp.getPopupManager();
    }

    DeviceInfoManager getDeviceInfoManager() {
        return this.swdlApp.getDeviceManager();
    }

    SelectionManager getSelectionManager() {
        return this.swdlApp.getSelectionManager();
    }

    SwdlApp getSwdlApp() {
        return this.swdlApp;
    }

    String getI18nText(int n) {
        return Framework.getHMIService().getText(n);
    }

    SwdlProgressDSIHandler getProgressDSIHandler() {
        return this.swdlApp.getProgressDSIHandler();
    }

    SwdlDeviceInfoDSIHandler getDeviceInfoDSIHandler() {
        return this.swdlApp.getDeviceInfoDSIHandler();
    }

    public void updateActiveDevices(String[] stringArray) {
        SwdlApp.logHMI.log(1000000, 1114582, (Object)stringArray);
    }

    public void updateOverviewStatus(int n) {
        SwdlApp.logHMI.log(1000000, 1114583, (long)n);
    }

    public String getSelectedDevice() {
        return "";
    }

    public void abortProgress() {
    }

    public void abortProgressError() {
    }

    public void abortProgressInterrupt() {
    }

    protected LabelModelApp getRebootCountdown() {
        return SwdlApp.modelPool.swdlRebootCountdownLabel;
    }

    protected void startRebootCountdown() {
        new Timer(1000L, false, new TimerListener(){
            String text = "";

            public void cancelTimer(Timer timer) {
                AbstractProgressManager.this.getRebootCountdown().setText("");
            }

            public void fireTimer(Timer timer) {
                this.text = this.text + ".";
                AbstractProgressManager.this.getRebootCountdown().setText(this.text);
            }
        }).start();
    }
}

