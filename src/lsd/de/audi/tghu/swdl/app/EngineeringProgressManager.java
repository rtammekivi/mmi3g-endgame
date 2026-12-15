// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.swdl.app;

import java.io.File;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.ListCell;
import org.dsi.ifc.swdlprogress.DeviceOverviewProgress;
import de.audi.atip.base.Framework;
import org.dsi.ifc.swdlprogress.GeneralProgress;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.swdl.app.AbstractProgressManager;
import de.audi.tghu.swdl.app.SWDLProgressListHandler;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.Utilities;

public class EngineeringProgressManager extends AbstractProgressManager implements ButtonListener
{
    SWDLProgressListHandler swdlProgressList;
    boolean readingMetainfo;
    boolean changedToProgress;
    boolean swdlInProgress;
    String selectedProgressDetail;
    String selectedProgressDetailText;
    String[] activeDevices;
    int swdlProgressValid;
    boolean detailSelected;
    private String[][] lostDevList;
    boolean autoFinish;
    boolean autoPending;
    
    public EngineeringProgressManager(final SwdlApp swdlApp) {
        super(swdlApp);
        this.readingMetainfo = false;
        this.changedToProgress = false;
        this.swdlInProgress = false;
        this.selectedProgressDetail = "";
        this.selectedProgressDetailText = "";
        this.activeDevices = null;
        this.swdlProgressValid = 2;
        this.detailSelected = false;
        this.swdlProgressList = new SWDLProgressListHandler(this, this.getProgressList());
        this.getSummaryRetryButton().setButtonListener(this);
        this.getSummaryContinueButton().setButtonListener(this);
        this.getSummaryButton().setButtonListener(this);
        this.getInterruptCountdownLabel().setText("\n.");
    }
    
    private boolean isDetailSelected() {
        return this.selectedProgressDetail != null && this.selectedProgressDetail != "";
    }
    
    private LabelModelApp getProgressLabel() {
        return SwdlApp.modelPool.swdlProgressLabel;
    }
    
    ListModelApp getIncompDevList() {
        return SwdlApp.modelPool.swdlIncompDevList;
    }
    
    private ListModelApp getProgressList() {
        return SwdlApp.modelPool.swdlProgressList;
    }
    
    private LabelModelApp getProgressDetailLabel() {
        return SwdlApp.modelPool.swdlProgressDetailLabel;
    }
    
    LabelModelApp getLostDevicesLabel() {
        return SwdlApp.modelPool.swdlWaitForLostDevicesLabel;
    }
    
    private LabelModelApp getInterruptCountdownLabel() {
        return SwdlApp.modelPool.swdlInterruptCountdownLabel;
    }
    
    private ButtonModelApp getSummaryRetryButton() {
        return SwdlApp.modelPool.swdlSummaryRetryButton;
    }
    
    private ButtonModelApp getSummaryContinueButton() {
        return SwdlApp.modelPool.swdlSummaryContinueButton;
    }
    
    private ButtonModelApp getSummaryButton() {
        return SwdlApp.modelPool.swdlSummaryButton;
    }
    
    public void updateGeneralProgress(final GeneralProgress generalProgress) {
        SwdlApp.logHMI.log(1000000, 1114469, generalProgress);
        final StringBuffer sb = new StringBuffer();
        Utilities.formatMessage(sb, this.getI18nText(177217), new int[] { generalProgress.getCurrentStage(), generalProgress.getMaxStage(), generalProgress.getUpdatingDevices() });
        sb.append("\n");
        Utilities.formatMessage(sb, this.getI18nText(177218), new int[] { generalProgress.getFinishedDevicesWithoutError(), generalProgress.getUnavailableDevices(), generalProgress.getFinishedDevicesWithError(), generalProgress.getActiveDevices() });
        this.getProgressLabel().setText(sb.toString());
        if (!this.changedToProgress) {
            SwdlApp.logHMI.log(1000000, 1114470, generalProgress);
            Framework.getHMIService().fireSMEvent(0, 170027);
            this.changedToProgress = true;
        }
    }
    
    public void updateDevicesOverviewProgress(final DeviceOverviewProgress[] array) {
        this.swdlProgressList.updateList(array);
        if (!this.changedToProgress) {
            Framework.getHMIService().fireSMEvent(0, 170027);
            this.changedToProgress = true;
        }
    }
    
    public String getSelectedDevice() {
        if (this.swdlInProgress) {
            int n = this.getProgressList().getSelected();
            if (n < 0) {
                n = 0;
            }
            ListCell[] listCellArray = new ListCell[4];
            if (this.getProgressList().getRow(n, listCellArray)) {
                String string = ((TextListCell)listCellArray[0]).getText();
                int n3 = string.indexOf(47);
                if (n3 > 0) {
                    string = string.substring(0, n3);
                }
                int n2;
                if ((n2 = string.indexOf(58)) < 0) {
                    string = string + ":0";
                }
                return string;
            }
        }
        return "";
    }
    
    public void selectForDetails(final String selectedProgressDetail) {
        this.selectedProgressDetail = selectedProgressDetail;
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
                Framework.getHMIService().fireSMEvent(0, 170023);
                this.getPopupHandler().disablePopups();
                this.getPopupHandler().removeAllPopups();
                this.startRebootCountdown();
                break;
            }
            case 2: {
                SwdlApp.logHMI.log(10000000, 1114473, n);
                Framework.getHMIService().fireSMEvent(0, 170025);
                this.autoFinish = true;
                break;
            }
            case 3: {
                SwdlApp.logHMI.log(10000000, 1114474, n);
                if (!this.changedToProgress) {
                    this.readingMetainfo = true;
                    Framework.getHMIService().fireSMEvent(0, 170024);
                    break;
                }
                SwdlApp.logHMI.log(10000000, 1114475, n);
                break;
            }
            default: {
                SwdlApp.logHMI.log(10000000, 1114476, n);
                break;
            }
        }
    }
    
    void summaryReady(final int[] array) {
        if (!this.autoFinish) {
            return;
        }
        boolean updated = false;
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == 3) {
                this.autoFinish = false;
                return;
            }
            updated |= array[i] == 2 || array[i] == 4;
        }
        if (!updated) {
            return;
        }
        this.autoFinish = false;
        this.autoPending = true;
        ATIPThreadPool.getDefault().execute(new Runnable() {
            public void run() {
                Utilities.sleep(8000L);
                if (!EngineeringProgressManager.this.autoPending) {
                    return;
                }
                EngineeringProgressManager.this.keyTyped(170136);
                Utilities.sleep(3000L);
                EngineeringProgressManager.this.getProgressDSIHandler().updateTriggerPanel(1, 1);
                EngineeringProgressManager.this.getSwdlApp().getSelectionDSIHandler().abortVersionUpload();
            }
        });
    }
    
    public void updateLostDevices(final String[] array) {
        SwdlApp.logHMI.log(1000000, 1114477, array);
        final StringBuffer sb = new StringBuffer();
        sb.append(this.getI18nText(177219));
        sb.append("\n");
        final String i18nText = this.getI18nText(177220);
        for (int i = 0; i < array.length; ++i) {
            if (i > 0) {
                sb.append(i18nText);
            }
            sb.append(array[i]);
        }
        this.getLostDevicesLabel().setText(sb.toString());
    }
    
    public void updateActiveDevices(final String[] activeDevices) {
        SwdlApp.logHMI.log(1000000, 1114478, activeDevices);
        this.activeDevices = activeDevices;
        if (this.isDetailSelected()) {
            String s = this.selectedProgressDetail;
            final int index = s.indexOf("/");
            if (index > 0) {
                s = s.substring(0, index - 1);
            }
            for (int i = 0; i < activeDevices.length; ++i) {
                String substring = activeDevices[i];
                if (substring.length() > s.length()) {
                    substring = substring.substring(0, s.length());
                }
                if (s.equals(substring)) {
                    return;
                }
            }
            Framework.getHMIService().fireSMEvent(0, 121);
        }
    }
    
    public void updateStaticProgressDetails(final int n, final int n2, final short n3, final String s) {
        SwdlApp.logHMI.log(1000000, 1114479, s, n, n2);
        final StringBuffer sb = new StringBuffer();
        sb.append(s);
        sb.append(" %2%%\n");
        if (n >= 0 && n2 >= 0) {
            Utilities.formatMessage(sb, this.getI18nText(177222), new int[] { n, n2 });
            sb.append("\n");
        }
        sb.append(this.getI18nText(177221));
        sb.append("\n");
        Utilities.formatMessage(sb, this.getI18nText(177223), new int[] { n3 });
        this.selectedProgressDetailText = sb.toString();
        this.updateDynamicProgressDetails("", (byte)0);
    }
    
    public void updateDynamicProgressDetails(final String s, final byte b) {
        SwdlApp.logHMI.log(1000000, 1114480, s, b);
        this.getProgressDetailLabel().setText(Utilities.formatMessage(this.selectedProgressDetailText, new String[] { s, Byte.toString(b) }));
    }
    
    public void indicatePopUp(final int n, final String s, final byte b, final int n2, final int n3, final String s2) {
        this.getPopupHandler().indicatePopUp(n, s, b, n2, n3, s2);
    }
    
    public void indicateDismissPopUp(final int n, final String s) {
        this.getPopupHandler().indicateDismissPopUp(n, s);
    }
    
    public void swdlProgressEntered() {
        SwdlApp.logMain.log(1000000, 1114448);
        this.getProgressDSIHandler().startProgressUpdates();
        this.swdlInProgress = true;
        if (AbstractProgressManager.SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    int n = 0;
                    while (EngineeringProgressManager.this.swdlInProgress) {
                        EngineeringProgressManager.this.getProgressDSIHandler().updateGeneralProgress(new GeneralProgress((short)2, (short)5, (short)1, (short)n, (short)2, (short)3, (short)4), EngineeringProgressManager.this.swdlProgressValid);
                        EngineeringProgressManager.this.getProgressDSIHandler().updateDevicesOverviewProgress(new DeviceOverviewProgress[] { new DeviceOverviewProgress("AMP_ASK/App/xxxxxxxx/xxxxxxxxxxxx/XXXXXXXXXXXXXXX/XXXXXXXXXX/XXXXXXXX", (byte)((n * 10 > 100) ? -1 : (n * 10))), new DeviceOverviewProgress("RUNIT/Bolo", (byte)((n * 5 - 1 > 100) ? -1 : (n * 5))), new DeviceOverviewProgress("MU/IFS/App", (byte)(((n << 3) - 1 > 100) ? -1 : (n << 3))) }, EngineeringProgressManager.this.swdlProgressValid);
                        n = (n + 1) % 20;
                        Utilities.sleep(1000L);
                    }
                }
            });
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    while (EngineeringProgressManager.this.swdlProgressValid == 2) {
                        Utilities.sleep(1000L);
                    }
                    Utilities.sleep(5000L);
                    EngineeringProgressManager.this.getProgressDSIHandler().indicatePopUp(4, "AMP_ASK/App(5)", (byte)5, 0, 0, "");
                    Utilities.sleep(5000L);
                    Utilities.sleep(5000L);
                    EngineeringProgressManager.this.getProgressDSIHandler().indicatePopUp(4, "AMP_ASK/App(5)", (byte)5, 0, 0, "");
                }
            });
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    while (EngineeringProgressManager.this.swdlProgressValid == 2) {
                        Utilities.sleep(1000L);
                    }
                    Utilities.sleep(60000L);
                    EngineeringProgressManager.this.getProgressDSIHandler().indicatePopUp(8, "", (byte)60, 0, 0, "Amp&IDC&MainU&ARU");
                    Utilities.sleep(1000L);
                    EngineeringProgressManager.this.getProgressDSIHandler().indicatePopUp(8, "", (byte)60, 0, 0, "Amp&IDC&ARU");
                    Utilities.sleep(1000L);
                    EngineeringProgressManager.this.getProgressDSIHandler().indicatePopUp(8, "", (byte)60, 0, 0, "IDC");
                    Utilities.sleep(1000L);
                    EngineeringProgressManager.this.getProgressDSIHandler().indicatePopUp(8, "", (byte)60, 0, 0, "");
                    Utilities.sleep(1000L);
                    EngineeringProgressManager.this.getProgressDSIHandler().updateTriggerPanel(2, 1);
                }
            });
        }
    }
    
    public void swdlProgressExit() {
        SwdlApp.logMain.log(1000000, 1114449);
        this.getProgressDSIHandler().stopProgressUpdates();
        this.swdlInProgress = false;
    }
    
    public void swdlProgressDetailEntered() {
        this.getProgressDSIHandler().notifyForUpdateDetails(this.selectedProgressDetail);
        if (AbstractProgressManager.SIMULATE) {
            this.detailSelected = true;
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    EngineeringProgressManager.this.getProgressDSIHandler().getStaticProgressDetails(212, 200, (short)5, EngineeringProgressManager.this.selectedProgressDetail);
                    int n = 0;
                    while (EngineeringProgressManager.this.detailSelected) {
                        n = (n + 1) % 10;
                        Utilities.sleep(1000L);
                        if (n == 3) {
                            EngineeringProgressManager.this.getProgressDSIHandler().getStaticProgressDetails(-1, -1, (short)5, EngineeringProgressManager.this.selectedProgressDetail);
                        }
                        if (n == 6) {
                            EngineeringProgressManager.this.getProgressDSIHandler().getStaticProgressDetails(213, 100, (short)5, EngineeringProgressManager.this.selectedProgressDetail);
                        }
                        EngineeringProgressManager.this.getProgressDSIHandler().getDynamicProgressDetails(n, (byte)(n * 10 + 7), "userInfo");
                    }
                }
            });
        }
    }
    
    public void swdlProgressDetailExit() {
        this.selectedProgressDetail = "";
        this.getProgressDSIHandler().notifyForUpdateDetails("");
        if (AbstractProgressManager.SIMULATE) {
            this.detailSelected = false;
        }
    }
    
    public void swdlStartWaitLostDevices() {
        SwdlApp.logHMI.log(1000000, 1114453);
        this.getProgressDSIHandler().startLostDeviceNotification();
        this.getProgressDSIHandler().startProgressUpdates();
        this.getLostDevicesLabel().setText(this.getI18nText(177219));
        if (AbstractProgressManager.SIMULATE) {
            this.lostDevList = new String[][] { { "a", "b", "c", "d", "e" }, { "a", "b", "d" }, { "b", "d" }, { "b" }, new String[0] };
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    Utilities.sleep(200L);
                    for (int i = 0; i < EngineeringProgressManager.this.lostDevList.length; ++i) {
                        EngineeringProgressManager.this.getProgressDSIHandler().updateLostDevices(EngineeringProgressManager.this.lostDevList[i], 1);
                        Utilities.sleep(1000L);
                    }
                    for (int j = 0; j < 10; ++j) {
                        EngineeringProgressManager.this.getProgressDSIHandler().indicatePopUp(5, "", (byte)0, 0, 0, "ARU9332_" + j);
                        Utilities.sleep(1000L);
                    }
                    EngineeringProgressManager.this.getProgressDSIHandler().updateTriggerPanel(3, 1);
                    Utilities.sleep(5000L);
                    EngineeringProgressManager.this.swdlProgressValid = 1;
                }
            });
        }
    }
    
    public void swdlStopWaitLostDevices() {
        SwdlApp.logHMI.log(1000000, 1114454);
        this.getProgressDSIHandler().stopLostDeviceNotification();
    }
    
    public void swdlSummaryEntered() {
        SwdlApp.logHMI.log(1000000, 1114455);
        if (AbstractProgressManager.SIMULATE) {
            this.swdlProgressValid = 2;
            new File("/HBpersistence/SWDL/update.txt").delete();
            ATIPThreadPool.getDefault().execute(new Runnable() {
                public void run() {
                    for (int i = 0; i < 2; ++i) {
                        Utilities.sleep(10000L);
                        EngineeringProgressManager.this.getDeviceInfoDSIHandler().updateSummaryChanged("Tuner", 1);
                    }
                }
            });
        }
        this.getDeviceInfoDSIHandler().startSummaryChangedNotification();
        this.getDeviceInfoManager().doGetDevices(2, null, true);
    }
    
    public void keyPressed(final int n) {
        switch (n) {
            case 170135: {
                this.getDeviceInfoManager().doGetDevices(2, null, true);
                this.getSummaryButton().fireEvent(0);
                break;
            }
            default: {
                SwdlApp.logHMI.log(100000000, 1114290, n);
                break;
            }
        }
    }
    
    public void keyReleased(final int n) {
        SwdlApp.logHMI.log(100000000, 1114291, n);
    }
    
    public void keyTyped(final int n) {
        SwdlApp.logHMI.log(1000000, 1114292, n);
        switch (n) {
            case 170139: {
                this.autoPending = false;
                this.getDeviceInfoManager().doGetDevices(1, "Retry Download", true);
                this.getSummaryRetryButton().fireEvent(0);
                break;
            }
            case 170136: {
                this.autoPending = false;
                this.getSelectionManager().doStartVersionUpload();
                this.getSummaryContinueButton().fireEvent(0);
                break;
            }
            case 170135: {
                this.getDeviceInfoManager().doGetDevices(2, null, true);
                this.getSummaryButton().fireEvent(0);
                break;
            }
            default: {
                SwdlApp.logHMI.log(10000000, 1114293, n);
                break;
            }
        }
    }
}
