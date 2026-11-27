// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.base.Framework;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;
import org.dsi.ifc.swdlprogress.GeneralProgress;

public class LanguageProgressManager extends AbstractProgressManager
{
    boolean swdlInProgress;
    
    public LanguageProgressManager(final SwdlApp swdlApp) {
        super(swdlApp);
        this.swdlInProgress = false;
    }
    
    public void updateLostDevices(final String[] array) {
    }
    
    public void updateGeneralProgress(final GeneralProgress generalProgress) {
        SwdlApp.logHMI.log(1000000, 1114638, generalProgress);
    }
    
    public void updateDevicesOverviewProgress(final DeviceOverviewProgress[] array) {
        SwdlApp.logHMI.log(1000000, 1114639);
        if (array.length >= 1) {
            SwdlApp.logHMI.log(1000000, 1114640, array[0].getFileName(), array[0].getProgress());
            Framework.getLanguageManager().setProgress(array[0].getFileName(), array[0].getProgress());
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
    
    public void indicatePopUp(final int n, final String s, final byte b, final int n2, final int n3, final String s2) {
        if (n == 0 || n < 0 || n > 11) {
            return;
        }
        if (n == 8 || n == 5) {
            this.getProgressDSIHandler().doHandleUserSelection(n, s, 5);
        }
        if (n == 8) {
            return;
        }
        if (PopupHandler.hmiPopupButtons[n][1] > 0) {
            Framework.getLanguageManager().setErrorCode(4);
            this.getProgressDSIHandler().doHandleUserSelection(n, s, 2);
        }
        else if (PopupHandler.hmiPopupButtons[n][5] > 0) {
            Framework.getLanguageManager().setErrorCode(4);
            this.getProgressDSIHandler().doHandleUserSelection(n, s, 6);
        }
        else {
            Framework.getLanguageManager().setErrorCode(4);
            this.getProgressDSIHandler().doHandleUserSelection(n, s, 4);
        }
    }
    
    public void indicateDismissPopUp(final int n, final String s) {
    }
    
    public void swdlProgressEntered() {
        SwdlApp.logMain.log(1000000, 1114448);
        this.getProgressDSIHandler().startProgressUpdates();
        Framework.getLanguageManager().setProgressStage(1);
        if (AbstractProgressManager.SIMULATE) {
            this.swdlInProgress = true;
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    int n = 0;
                    while (LanguageProgressManager.this.swdlInProgress) {
                        LanguageProgressManager.this.getProgressDSIHandler().updateGeneralProgress(new GeneralProgress((short)2, (short)5, (short)1, (short)n, (short)2, (short)3, (short)4), 1);
                        LanguageProgressManager.this.getProgressDSIHandler().updateDevicesOverviewProgress(new DeviceOverviewProgress[] { new DeviceOverviewProgress("tts", (byte)((n * 5 > 100) ? -1 : (n * 5))) }, 1);
                        n = (n + 1) % 20;
                        Utilities.sleep(1000L);
                    }
                }
            });
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(5000L);
                    LanguageProgressManager.this.getProgressDSIHandler().indicatePopUp(4, "tts(5)", (byte)5, 0, 0, "");
                }
            });
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(20000L);
                    LanguageProgressManager.this.getProgressDSIHandler().updateTriggerPanel(2, 1);
                }
            });
        }
    }
    
    public void swdlProgressExit() {
        SwdlApp.logMain.log(1000000, 1114449);
        this.getProgressDSIHandler().stopProgressUpdates();
        Framework.getLanguageManager().setProgress("Speech tts", 100);
        Framework.getLanguageManager().setProgress("Speech recog", 100);
        Framework.getLanguageManager().setProgressStage(2);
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
    }
}
