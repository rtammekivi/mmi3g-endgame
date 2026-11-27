/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.SelectionManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlDeviceInfoDSIHandler;
import de.audi.tghu.swdl.app.SwdlSelectionDSIHandler;

public abstract class AbstractDeviceInfoManager
implements DeviceInfoManager {
    static final boolean SIMULATE = "true".equals(System.getProperty("SimulateSWDL"));
    private SwdlApp swdlApp = null;
    private int accessType = 1;

    public AbstractDeviceInfoManager(SwdlApp swdlApp) {
        this.setSwdlApp(swdlApp);
        this.setAccessType(1);
    }

    private void setSwdlApp(SwdlApp swdlApp) {
        this.swdlApp = swdlApp;
    }

    SwdlApp getSwdlApp() {
        return this.swdlApp;
    }

    public void setReplaceUpToDateDevices(boolean bl) {
    }

    public void setIgnoreOldVersion(boolean bl) {
    }

    SelectionManager getSelectionManager() {
        return this.swdlApp.getSelectionManager();
    }

    SwdlDeviceInfoDSIHandler getDeviceInfoDSIHandler() {
        return this.swdlApp.getDeviceInfoDSIHandler();
    }

    SwdlSelectionDSIHandler getSelectionDSIHandler() {
        return this.swdlApp.getSelectionDSIHandler();
    }

    String getI18nText(int n) {
        return Framework.getHMIService().getText(n);
    }

    public int getAccessType() {
        return this.accessType;
    }

    private void setAccessType(int n) {
        this.accessType = n;
    }

    public boolean isAccessSelection() {
        return this.getAccessType() == 1;
    }

    public boolean isSummarySelection() {
        return this.getAccessType() == 2;
    }

    public boolean isPreCondition() {
        return this.getAccessType() == 3;
    }

    public boolean isPostCondition() {
        return this.getAccessType() == 4;
    }

    public void doGetDevices(int n, String string, boolean bl) {
        this.setAccessType(n);
        this.getDeviceInfoDSIHandler().doSetAccessType(n);
    }

    public void displayLanguageInfo(String string) {
    }

    public void updateInfoFilePath(String string, String string2) {
    }
}

