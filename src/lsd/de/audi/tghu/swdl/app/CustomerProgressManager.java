// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.base.Framework;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;
import org.dsi.ifc.swdlprogress.GeneralProgress;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.swdl.CustomerUpdateModelAccess;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.swdl.app.AbstractProgressManager;
import de.audi.tghu.swdl.app.PopupHandler;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.Utilities;

public class CustomerProgressManager extends AbstractProgressManager implements ButtonListener
{
    private final CustomerUpdateModelAccess modelAccess;
    private static final int DLSTATE_SWITCHMEDIA = -2;
    private static final int DLSTATE_USERINTERRUPT = -1;
    private static final int DLSTATE_PROGRESS = 0;
    private static final int DLSTATE_SUMMARY = 1;
    private static final int DLSTATE_ERROR = 2;
    private static final int DLSTATE_ABORTING = 3;
    private boolean swdlInProgress;
    private int currentPopup;
    private String currentPopupId;
    private String currentUpdate;
    private int currentUpdateNr;
    
    public CustomerProgressManager(final SwdlApp swdlApp, final CustomerUpdateModelAccess modelAccess) {
        super(swdlApp);
        this.swdlInProgress = false;
        this.currentPopup = -1;
        this.currentPopupId = null;
        this.currentUpdate = null;
        this.currentUpdateNr = 0;
        this.modelAccess = modelAccess;
        this.getProgressErrorRetryButton().setButtonListener(this);
        this.getProgressErrorAbortButton().setButtonListener(this);
        this.getInterruptContinueButton().setButtonListener(this);
        this.getInterruptAbortButton().setButtonListener(this);
    }
    
    private ChoiceModelApp getProgressStateChoice() {
        return this.modelAccess.getProgressStateChoice();
    }
    
    private ChoiceModelApp getDownloadingStateChoice() {
        return this.modelAccess.getDownloadingStateChoice();
    }
    
    public ChoiceModelApp getProgressChoice() {
        return this.modelAccess.getProgressChoice();
    }
    
    public LabelModelApp getDisk1Label() {
        return this.modelAccess.getDisk1Label();
    }
    
    public LabelModelApp getDisk2Label() {
        return this.modelAccess.getDisk2Label();
    }
    
    private LabelModelApp getProgressErrorLabel() {
        return this.modelAccess.getProgressErrorLabel();
    }
    
    public ButtonModelApp getProgressErrorRetryButton() {
        return this.modelAccess.getProgressErrorRetryButton();
    }
    
    public ButtonModelApp getProgressErrorAbortButton() {
        return this.modelAccess.getProgressErrorAbortButton();
    }
    
    public ButtonModelApp getInterruptContinueButton() {
        return this.modelAccess.getInterruptContinueButton();
    }
    
    public ButtonModelApp getInterruptAbortButton() {
        return this.modelAccess.getInterruptAbortButton();
    }
    
    private LabelModelApp getProgressInterruptedLabel() {
        return this.modelAccess.getProgressInterruptedLabel();
    }
    
    private LabelModelApp getUpdateNameLabel() {
        return this.modelAccess.getUpdateNameLabel();
    }
    
    public void keyPressed(final int n) {
    }
    
    public void keyReleased(final int n) {
    }
    
    public void keyTyped(final int n) {
        SwdlApp.logHMI.log(1000000, 1114542, n);
        if (n == this.getProgressErrorRetryButton().getID()) {
            this.getProgressDSIHandler().doHandleUserSelection(this.currentPopup, this.currentPopupId, 3);
            this.showProgress();
        }
        else if (n == this.getProgressErrorAbortButton().getID()) {
            this.getProgressDSIHandler().doHandleUserSelection(this.currentPopup, this.currentPopupId, 2);
            this.showAbortingScreen();
        }
        else if (n == this.getInterruptContinueButton().getID()) {
            if (this.isUserInteruptActive()) {
                this.getProgressDSIHandler().doHandleUserSelection(this.currentPopup, this.currentPopupId, 5);
            }
            else {
                this.getProgressDSIHandler().doHandleUserSelection(this.currentPopup, this.currentPopupId, 3);
            }
            this.showProgress();
        }
        else if (n == this.getInterruptAbortButton().getID()) {
            this.getProgressDSIHandler().doHandleUserSelection(this.currentPopup, this.currentPopupId, 2);
            this.showAbortingScreen();
        }
        else {
            SwdlApp.logHMI.log(1000000, 1114543, n);
        }
    }
    
    private boolean isInterupted() {
        return this.getDownloadingStateChoice().getStatus() == 1 && this.getDownloadingStateChoice().getValue() < 0;
    }
    
    private boolean isUserInteruptActive() {
        return this.isInterupted() && this.getDownloadingStateChoice().getValue() == -1;
    }
    
    private boolean isAborting() {
        return this.getDownloadingStateChoice().getStatus() > 2;
    }
    
    private void showProgress() {
        SwdlApp.logHMI.log(1000000, 1114544, 0L, 0L);
        this.getDownloadingStateChoice().setValue(0);
        this.getDownloadingStateChoice().setStatus(0);
    }
    
    protected void showSummary() {
        SwdlApp.logHMI.log(1000000, 1114545, 1L, 1L);
        this.getDownloadingStateChoice().setValue(1);
        this.getDownloadingStateChoice().setStatus(1);
    }
    
    private void showErrorScreen(final String text) {
        SwdlApp.logHMI.log(1000000, 1114546, 2L, 2L);
        this.getProgressErrorLabel().setText(text);
        this.getDownloadingStateChoice().setValue(2);
        this.getDownloadingStateChoice().setStatus(2);
    }
    
    private void showInterruptScreen(final int value, final String text) {
        SwdlApp.logHMI.log(1000000, 1114547, value, 1L);
        this.getProgressInterruptedLabel().setText(text);
        this.getDownloadingStateChoice().setValue(value);
        this.getDownloadingStateChoice().setStatus(1);
    }
    
    private void showAbortingScreen() {
        SwdlApp.logHMI.log(1000000, 1114548, 3L, 3L);
        this.getDownloadingStateChoice().setValue(3);
        this.getDownloadingStateChoice().setStatus(3);
    }
    
    public void updateLostDevices(final String[] array) {
    }
    
    public void updateGeneralProgress(final GeneralProgress generalProgress) {
        SwdlApp.logHMI.log(1000000, 1114549, generalProgress);
    }
    
    public void updateDevicesOverviewProgress(final DeviceOverviewProgress[] array) {
        SwdlApp.logHMI.log(1000000, 1114550);
        if (array.length >= 1) {
            SwdlApp.logHMI.log(1000000, 1114551, array[0].getFileName(), array[0].getProgress());
            this.getProgressChoice().setValue(array[0].getProgress());
            this.setCurrentUpdate(array[0].getFileName());
        }
    }
    
    public void selectForDetails(final String s) {
    }
    
    public void updateStaticProgressDetails(final int n, final int n2, final short n3, final String s) {
    }
    
    public void updateDynamicProgressDetails(final String s, final byte b) {
    }
    
    public void triggerPanel(final int n) {
        switch (n) {
            case 0: {
                SwdlApp.logHMI.log(10000000, 1114471, n);
                break;
            }
            case 1: {
                SwdlApp.logHMI.log(10000000, 1114472, n);
                this.getRebootCountdown().setText("");
                Framework.getHMIService().showPopup(170009);
                this.getPopupHandler().disablePopups();
                this.getPopupHandler().removeAllPopups();
                this.startRebootCountdown();
                break;
            }
            case 2: {
                SwdlApp.logHMI.log(10000000, 1114473, n);
                this.swdlSummaryEntered();
                break;
            }
            default: {
                SwdlApp.logHMI.log(10000000, 1114476, n);
                break;
            }
        }
    }
    
    public void indicatePopUp(int n, String string, byte by, int n2, int n3, String string2) {
        this.currentPopup = n;
        this.currentPopupId = string;
        switch (n) {
            case 5: {
                this.getProgressDSIHandler().doHandleUserSelection(n, string, 5);
                break;
            }
            case 6: {
                this.getProgressDSIHandler().doHandleUserSelection(n, string, 6);
                this.showAbortingScreen();
            }
            case 7: {
                String string3 = Utilities.formatMessage(PopupHandler.getPopupTemplateText(n), new String[]{string, this.getUpdateNameLabel().getText(), Integer.toString(n2), Integer.toString(n3)});
                this.showInterruptScreen(-2, "\n" + this.getI18nText(177112));
                break;
            }
            case 8: {
                break;
            }
            case 2: {
                this.showErrorScreen(Utilities.formatMessage(this.getI18nText(177198), new String[]{string, this.getUpdateNameLabel().getText(), Integer.toString(n2), Integer.toString(n3)}));
                break;
            }
            case 3: 
            case 4: 
            case 9: 
            case 10: 
            case 11: {
                this.getProgressDSIHandler().doHandleUserSelection(n, string, 2);
                this.showAbortingScreen();
                break;
            }
            default:
        }
    }
    
    public void indicateDismissPopUp(final int n, final String s) {
        if (!this.isAborting()) {
            this.showProgress();
        }
    }
    
    private void setCurrentUpdateNr(final int currentUpdateNr) {
        this.currentUpdateNr = currentUpdateNr;
        this.getDisk1Label().setText(Integer.toString(currentUpdateNr));
    }
    
    private void setCurrentUpdate(final String currentUpdate) {
        if (currentUpdate != null && !currentUpdate.equals(this.currentUpdate)) {
            this.currentUpdate = currentUpdate;
            this.setCurrentUpdateNr(this.currentUpdateNr + 1);
        }
    }
    
    public void swdlProgressEntered() {
        SwdlApp.logMain.log(1000000, 1114448);
        this.getProgressDSIHandler().startPanelNotification();
        this.getProgressChoice().setStatus(0);
        this.getProgressChoice().setValue(0);
        this.getDisk1Label().setText("1");
        this.getDisk2Label().setText("1");
        this.setCurrentUpdateNr(0);
        this.showProgress();
        this.getProgressStateChoice().setValue(3);
        this.getProgressDSIHandler().startProgressUpdates();
        if (AbstractProgressManager.SIMULATE) {
            this.swdlInProgress = true;
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    int n = 0;
                    while (CustomerProgressManager.this.swdlInProgress) {
                        CustomerProgressManager.this.getProgressDSIHandler().updateGeneralProgress(new GeneralProgress((short)2, (short)5, (short)1, (short)n, (short)2, (short)3, (short)4), 1);
                        CustomerProgressManager.this.getProgressDSIHandler().updateDevicesOverviewProgress(new DeviceOverviewProgress[] { new DeviceOverviewProgress("boardbook", (byte)((n * 5 / 2 > 100) ? -1 : (n * 5 / 2))) }, 1);
                        n = (n + 1) % 40;
                        Utilities.sleep(1000L);
                    }
                }
            });
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(5000L);
                    CustomerProgressManager.this.getProgressDSIHandler().indicatePopUp(4, "boardbook(5)", (byte)5, 0, 0, "");
                    Utilities.sleep(5000L);
                    CustomerProgressManager.this.getProgressDSIHandler().indicatePopUp(7, "boardbook(5)", (byte)5, 0, 0, "Disk 2");
                }
            });
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(40000L);
                    CustomerProgressManager.this.getProgressDSIHandler().updateTriggerPanel(2, 1);
                }
            });
        }
    }
    
    public void swdlProgressExit() {
        SwdlApp.logMain.log(1000000, 1114449);
        this.getProgressDSIHandler().stopProgressUpdates();
        if (AbstractProgressManager.SIMULATE) {
            this.swdlInProgress = false;
        }
    }
    
    public void swdlProgressDetailEntered() {
    }
    
    public void swdlProgressDetailExit() {
    }
    
    public void swdlStartWaitLostDevices() {
    }
    
    public void swdlStopWaitLostDevices() {
    }
    
    public void swdlSummaryEntered() {
        SwdlApp.logMain.log(1000000, 1114455);
        this.swdlProgressExit();
        this.getDeviceInfoManager().doGetDevices(2, null, true);
        this.getProgressStateChoice().setValue(4);
    }
    
    public void abortProgress() {
        SwdlApp.logMain.log(1000000, 1114433);
        this.showInterruptScreen(-1, "\n" + this.getI18nText(177113) + "\n");
        this.currentPopup = 1;
        this.currentPopupId = "";
    }
    
    public void abortProgressError() {
        SwdlApp.logMain.log(1000000, 1114434);
        this.getProgressDSIHandler().doHandleUserSelection(this.currentPopup, this.currentPopupId, 2);
        this.showAbortingScreen();
    }
    
    public void abortProgressInterrupt() {
        SwdlApp.logMain.log(1000000, 1114435);
        this.getProgressDSIHandler().doHandleUserSelection(this.currentPopup, this.currentPopupId, 2);
        this.showAbortingScreen();
    }
}
