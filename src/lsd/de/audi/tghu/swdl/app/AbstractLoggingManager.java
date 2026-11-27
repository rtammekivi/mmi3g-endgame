/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.LoggingManager;
import de.audi.tghu.swdl.app.PopupHandler;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlDeviceInfoDSIHandler;
import de.audi.tghu.swdl.app.SwdlLoggingDSIHandler;

public abstract class AbstractLoggingManager
implements LoggingManager {
    static final boolean SIMULATE = "true".equals(System.getProperty("SimulateSWDL"));
    SwdlApp swdlApp = null;

    public AbstractLoggingManager(SwdlApp swdlApp) {
        this.swdlApp = swdlApp;
    }

    PopupHandler getPopupHandler() {
        return this.swdlApp.getPopupManager();
    }

    DeviceInfoManager getDeviceInfoManager() {
        return this.swdlApp.getDeviceManager();
    }

    SwdlApp getSwdlApp() {
        return this.swdlApp;
    }

    String getI18nText(int n) {
        return Framework.getHMIService().getText(n);
    }

    SwdlDeviceInfoDSIHandler getDeviceInfoDSIHandler() {
        return this.swdlApp.getDeviceInfoDSIHandler();
    }

    SwdlLoggingDSIHandler getLoggingDSIHandler() {
        return this.swdlApp.getLoggingDSIHandler();
    }
}

