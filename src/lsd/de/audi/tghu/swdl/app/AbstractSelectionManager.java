/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.PopupHandler;
import de.audi.tghu.swdl.app.ProgressManager;
import de.audi.tghu.swdl.app.SelectionManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlProgressDSIHandler;
import de.audi.tghu.swdl.app.SwdlSelectionDSIHandler;
import de.audi.tghu.swdl.app.Utilities;

public abstract class AbstractSelectionManager
implements SelectionManager {
    static final boolean SIMULATE = "true".equals(System.getProperty("SimulateSWDL"));
    SwdlApp swdlApp = null;
    private boolean userDownload = false;

    public AbstractSelectionManager(SwdlApp swdlApp) {
        SwdlApp.logHMI.log(10000000, 1114341);
        this.setSwdlApp(swdlApp);
        this.getIpSpeller().setMaxLength(15);
    }

    PopupHandler getPopupHandler() {
        return this.swdlApp.getPopupManager();
    }

    DeviceInfoManager getDeviceInfoManager() {
        return this.swdlApp.getDeviceManager();
    }

    ProgressManager getProgressManager() {
        return this.swdlApp.getProgressManager();
    }

    public SwdlSelectionDSIHandler getSelectionDSIHandler() {
        return this.swdlApp.getSelectionDSIHandler();
    }

    public SwdlProgressDSIHandler getProgressDSIHandler() {
        return this.swdlApp.getProgressDSIHandler();
    }

    public void setSwdlApp(SwdlApp swdlApp) {
        this.swdlApp = swdlApp;
    }

    SwdlApp getSwdlApp() {
        return this.swdlApp;
    }

    String getI18nText(int n) {
        return Framework.getHMIService().getText(n);
    }

    LabelModelApp getMessageLabel() {
        return SwdlApp.modelPool.swdlMessageLabel;
    }

    ChoiceModelApp getUserDefinedChoice() {
        return SwdlApp.modelPool.swdlUserdefinedModeChoice;
    }

    ButtonModelApp getIgnoreBusyDeviceButton() {
        return SwdlApp.modelPool.swdlIgnoreBusyDeviceButton;
    }

    SpellerModelApp getIpSpeller() {
        return SwdlApp.modelPool.swdlIpIPSpeller;
    }

    public void updateRingNotOk(boolean bl) {
        SwdlApp.logMain.log(10000000, 1114342, bl);
        if (this.getPopupHandler() != null && bl) {
            this.getPopupHandler().indicateDismissAllPopUps(4);
        }
    }

    public void updateUserSwdl(boolean bl) {
        SwdlApp.logMain.log(10000000, 1114343, bl);
        this.userDownload = bl;
    }

    boolean isUserSwdl() {
        return this.userDownload;
    }

    public void updateNfsIpAddress(String string) {
        SwdlApp.logHMI.log(1000000, 1114344, (Object)string);
        this.getIpSpeller().setText(string);
    }

    String getNfsIpAddress() {
        return this.getIpSpeller().getText();
    }

    public void doGetSourceMedia() {
        SwdlApp.logHMI.log(1000000, 1114345);
        this.getSelectionDSIHandler().doGetSourceMedia();
        if (SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(500L);
                    AbstractSelectionManager.this.getSelectionDSIHandler().getMedia(new int[]{2, 3, 4, 5});
                }
            });
        }
    }

    public void preSelectSourceMedium(int n) {
    }

    public abstract void updateSourceMediaList(int[] var1);

    public void doSelectSourceMediumId(int n) {
        SwdlApp.logHMI.log(1000000, "AbstractSelectionManager.doSelectMedium( %1 )", (long)n);
        this.getSelectionDSIHandler().doSetSourceMedium(n);
    }

    public abstract void doSelectSourceMediumIndex(int var1);

    public void doGetDestinationMedia() {
    }

    public void updateDestinationMediaList(int[] nArray) {
    }

    public void doSelectDestinationMediumId(int n) {
        SwdlApp.logHMI.log(1000000, "AbstractSelectionManager.doSelectMedium( %1 )", (long)n);
        this.getSelectionDSIHandler().doSetDestinationMedium(n);
    }

    public void doSelectDestinationMediumIndex(int n) {
    }

    public void preSelectDestinationMedium(int n) {
    }

    public void updateDestinationMedium(int n, long l, long l2, long l3) {
    }

    public abstract void updateReleaseList(String[] var1, String var2, int var3);

    public abstract void doSelectRelease(int var1);

    public abstract void updateReleaseResult(String var1, int var2);

    public void leaveReadingReleases() {
        SwdlApp.logHMI.log(1000000, 1114346);
        this.getSelectionDSIHandler().doAbortSetMedium();
    }

    public void leaveReadingMetainfo() {
        SwdlApp.logHMI.log(1000000, 1114347);
        this.getSelectionDSIHandler().doAbortSetRelease();
    }

    public void updateUserDefinedAllowed(boolean bl) {
        this.getUserDefinedChoice().setValue(bl ? 1 : 0);
    }

    void doSetInstallationType(boolean bl) {
        this.getSelectionDSIHandler().doSetInstallationType(bl);
    }

    public boolean isUserDefinedAllowed() {
        return this.getSelectionDSIHandler().isUserDefinedAllowed();
    }

    public void updateSelectedLanguage(short s) {
        this.getDeviceInfoManager().updateSelectedLanguage(s);
    }

    public void doCheckStartDownload() {
        SwdlApp.logHMI.log(1000000, 1114348);
        this.getSelectionDSIHandler().doCheckConsistency();
        if (SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(500L);
                    AbstractSelectionManager.this.getSelectionDSIHandler().checkConsistency(1);
                }
            });
        }
    }

    public void doStartVersionUpload() {
    }

    public void versionUploadDone(boolean bl) {
    }
}

