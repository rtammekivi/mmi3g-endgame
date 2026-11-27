/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.tghu.swdl.app.ProgressManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlBaseDSIHandler;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdlprogress.DSISwdlProgress;
import org.dsi.ifc.swdlprogress.DSISwdlProgressListener;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;
import org.dsi.ifc.swdlprogress.GeneralProgress;

public class SwdlProgressDSIHandler
extends SwdlBaseDSIHandler
implements DSISwdlProgressListener {
    static final boolean SIMULATE = "true".equals(System.getProperty("SimulateSWDL"));
    protected ProgressManager progressManager = null;
    protected DSISwdlProgress dsi = null;
    private boolean ignoreTriggerPanel = false;
    private boolean ignoreDeviceOverviewProgress = false;

    SwdlProgressDSIHandler() {
        super("ProgressDSIHandler");
    }

    DSIBase getDSI() {
        return this.dsi;
    }

    private static String getDlProgressAsText(int n) {
        switch (n) {
            case 0: {
                return SwdlBaseDSIHandler.getI18nText(177224);
            }
            case 1: {
                return SwdlBaseDSIHandler.getI18nText(177235);
            }
            case 2: {
                return SwdlBaseDSIHandler.getI18nText(177239);
            }
            case 3: {
                return SwdlBaseDSIHandler.getI18nText(177240);
            }
            case 4: {
                return SwdlBaseDSIHandler.getI18nText(177241);
            }
            case 5: {
                return SwdlBaseDSIHandler.getI18nText(177242);
            }
            case 6: {
                return SwdlBaseDSIHandler.getI18nText(177243);
            }
            case 7: {
                return SwdlBaseDSIHandler.getI18nText(177244);
            }
            case 8: {
                return SwdlBaseDSIHandler.getI18nText(177245);
            }
            case 9: {
                return SwdlBaseDSIHandler.getI18nText(177225);
            }
            case 10: {
                return SwdlBaseDSIHandler.getI18nText(177226);
            }
            case 11: {
                return SwdlBaseDSIHandler.getI18nText(177227);
            }
            case 12: {
                return SwdlBaseDSIHandler.getI18nText(177228);
            }
            case 13: {
                return SwdlBaseDSIHandler.getI18nText(177229);
            }
            case 14: {
                return SwdlBaseDSIHandler.getI18nText(177230);
            }
            case 15: {
                return SwdlBaseDSIHandler.getI18nText(177231);
            }
            case 17: {
                return SwdlBaseDSIHandler.getI18nText(177232);
            }
            case 18: {
                return SwdlBaseDSIHandler.getI18nText(177233);
            }
            case 19: {
                return SwdlBaseDSIHandler.getI18nText(177234);
            }
            case 20: {
                return SwdlBaseDSIHandler.getI18nText(177236);
            }
            case 21: {
                return SwdlBaseDSIHandler.getI18nText(177237);
            }
            case 22: {
                return SwdlBaseDSIHandler.getI18nText(177238);
            }
        }
        return SwdlBaseDSIHandler.getI18nText(177224);
    }

    void deinit() {
        this.dsi = null;
    }

    void init(ProgressManager progressManager) {
        this.progressManager = progressManager;
    }

    void reinit(DSISwdlProgress dSISwdlProgress, ProgressManager progressManager) {
        this.init(progressManager);
        this.dsi = dSISwdlProgress;
    }

    public void startProgressUpdates() {
        SwdlApp.logDSI.log(1000000, 1114505);
        this.ignoreDeviceOverviewProgress = true;
        this.setNotification(new short[]{1, 2, 5, 6});
        this.startPanelNotification();
    }

    public void stopProgressUpdates() {
        SwdlApp.logDSI.log(1000000, 1114506);
        this.clearNotification(new short[]{1, 2, 5, 6});
    }

    public void notifyForUpdateDetails(String string) {
        if (this.checkDSI("notifyForUpdateDetails")) {
            try {
                this.dsi.getProgressDetails(string);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getProgressDetails", string, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getProgressDetails", string, dSIFatalException);
            }
        }
    }

    public void startPanelNotification() {
        SwdlApp.logDSI.log(1000000, 1114507);
        this.ignoreTriggerPanel = true;
        this.setNotification(new short[]{3});
    }

    public void stopPanelNotification() {
        SwdlApp.logDSI.log(1000000, 1114508);
        this.clearNotification(new short[]{3});
    }

    public void startLostDeviceNotification() {
        SwdlApp.logDSI.log(1000000, 1114509);
        this.setNotification(new short[]{4});
    }

    public void stopLostDeviceNotification() {
        SwdlApp.logDSI.log(1000000, 1114510);
        this.clearNotification(new short[]{4});
    }

    public void doHandleUserSelection(int n, String string, int n2) {
        if (this.checkDSI("dohandleUserSelection")) {
            try {
                SwdlApp.logDSI.log(10000000, 1114511, (Object)string, (long)n, (long)n2);
                this.dsi.handleUserSelection(n, string, n2);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("handleUserSelection", "" + n + ", " + string + ", " + n2, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("handleUserSelection", "" + n + ", " + string + ", " + n2, dSIFatalException);
            }
        }
    }

    public void updateGeneralProgress(GeneralProgress generalProgress, int n) {
        if (n == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 0x110190, (Object)generalProgress);
                this.progressManager.updateGeneralProgress(generalProgress);
            }
            catch (Exception exception) {
                this.dsiCallbackError("updateGeneralProgress", exception);
            }
        } else {
            SwdlApp.logDSI.log(1000000, 0x110191, (Object)generalProgress);
        }
    }

    public void updateDevicesOverviewProgress(DeviceOverviewProgress[] deviceOverviewProgressArray, int n) {
        if (this.ignoreDeviceOverviewProgress) {
            SwdlApp.logDSI.log(1000000, 1114514);
            this.ignoreDeviceOverviewProgress = false;
        } else if (n == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 1114515, (Object)deviceOverviewProgressArray);
                this.progressManager.updateDevicesOverviewProgress(deviceOverviewProgressArray);
            }
            catch (Exception exception) {
                this.dsiCallbackError("updateDevicesOverviewProgress", exception);
            }
        } else {
            SwdlApp.logDSI.log(1000000, 1114516, (Object)deviceOverviewProgressArray);
        }
    }

    public void updateTriggerPanel(int n, int n2) {
        if (this.ignoreTriggerPanel && !SIMULATE) {
            this.ignoreTriggerPanel = false;
            SwdlApp.logDSI.log(1000000, 1114517);
        } else if (n2 == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 1114518, (long)n);
                this.progressManager.triggerPanel(n);
            }
            catch (Exception exception) {
                this.dsiCallbackError("updateTriggerPanel", exception);
            }
        } else {
            SwdlApp.logDSI.log(1000000, 1114519, (long)n);
        }
    }

    public void updateLostDevices(String[] stringArray, int n) {
        if (n == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 1114520, (Object)stringArray);
                this.progressManager.updateLostDevices(stringArray);
            }
            catch (Exception exception) {
                this.dsiCallbackError("updateLostDevices", exception);
            }
        } else {
            SwdlApp.logDSI.log(1000000, 0x110199, (Object)stringArray);
        }
    }

    public void getStaticProgressDetails(int n, int n2, short s, String string) {
        try {
            SwdlApp.logDSI.log(1000000, 1114522, (Object)string, (long)n, (long)n2);
            this.progressManager.updateStaticProgressDetails(n, n2, s, string);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getStaticProgressDetails", exception);
        }
    }

    public void getDynamicProgressDetails(int n, byte by, String string) {
        try {
            SwdlApp.logDSI.log(1000000, 1114523, (Object)string, (long)n, (long)by);
            this.progressManager.updateDynamicProgressDetails(n == 8 ? SwdlProgressDSIHandler.getDlProgressAsText(n) : string, by);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getDynamicProgressDetails", exception);
        }
    }

    public void indicatePopUp(int n, String string, byte by, int n2, int n3, String string2) {
        try {
            SwdlApp.logDSI.log(1000000, 1114524, (Object)string, (long)n, (long)by);
            SwdlApp.logDSI.log(1000000, 1114525, (Object)string2, (long)n2, (long)n3);
            this.progressManager.indicatePopUp(n, string, by, n2, n3, string2);
        }
        catch (Exception exception) {
            this.dsiCallbackError("indicatePopUp", exception);
        }
    }

    public void indicateDismissPopUp(int n, String string) {
        try {
            SwdlApp.logDSI.log(1000000, 1114526, (Object)string, (long)n);
            this.progressManager.indicateDismissPopUp(n, string);
        }
        catch (Exception exception) {
            this.dsiCallbackError("indicateDismissPopUp", exception);
        }
    }

    public void updateActiveDevices(String[] stringArray, int n) {
        if (n == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 1114527, (Object)stringArray);
                this.progressManager.updateActiveDevices(stringArray);
            }
            catch (Exception exception) {
                this.dsiCallbackError("updateActiveDevices", exception);
            }
        } else {
            SwdlApp.logDSI.log(1000000, 0x1101A0, (Object)stringArray);
        }
    }

    public void updateOverviewStatus(int n, int n2) {
        if (n2 == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 0x1101A1, (long)n);
                this.progressManager.updateOverviewStatus(n);
            }
            catch (Exception exception) {
                this.dsiCallbackError("updateOverviewStatus", exception);
            }
        } else {
            SwdlApp.logDSI.log(1000000, 1114530, (long)n);
        }
    }
}

