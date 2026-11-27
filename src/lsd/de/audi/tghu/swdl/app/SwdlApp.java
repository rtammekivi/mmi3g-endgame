/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.sds.SDSApplication;
import de.audi.atip.statemachine.ap.SWDLActionProxy;
import de.audi.atip.swdl.CustomerUpdate;
import de.audi.atip.swdl.CustomerUpdateModelAccess;
import de.audi.atip.thread.ATIPThreadPool;
import de.audi.tghu.swdl.app.AudioMgmtDSIHandler;
import de.audi.tghu.swdl.app.CustomerDeviceInfoManager;
import de.audi.tghu.swdl.app.CustomerProgressManager;
import de.audi.tghu.swdl.app.CustomerSelectionManager;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.EngineeringDeviceInfoManager;
import de.audi.tghu.swdl.app.EngineeringLoggingManager;
import de.audi.tghu.swdl.app.EngineeringProgressManager;
import de.audi.tghu.swdl.app.EngineeringSelectionManager;
import de.audi.tghu.swdl.app.LanguageDeviceInfoManager;
import de.audi.tghu.swdl.app.LanguageProgressManager;
import de.audi.tghu.swdl.app.LanguageSelectionManager;
import de.audi.tghu.swdl.app.LoggingManager;
import de.audi.tghu.swdl.app.PopupHandler;
import de.audi.tghu.swdl.app.ProgressManager;
import de.audi.tghu.swdl.app.SWDLModelBank;
import de.audi.tghu.swdl.app.SelectionManager;
import de.audi.tghu.swdl.app.SwdlDeviceInfoDSIHandler;
import de.audi.tghu.swdl.app.SwdlLoggingDSIHandler;
import de.audi.tghu.swdl.app.SwdlProgressDSIHandler;
import de.audi.tghu.swdl.app.SwdlSelectionDSIHandler;
import de.audi.tghu.swdl.app.Utilities;
import java.io.File;
import java.io.IOException;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfo;
import org.dsi.ifc.swdllogging.DSISwdlLogging;
import org.dsi.ifc.swdlprogress.DSISwdlProgress;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.dsi.ifc.swdlselection.LameClient;
import org.osgi.framework.BundleContext;

public class SwdlApp
implements HMIApplication,
SWDLActionProxy,
MessageListener,
PowerEventListener,
CustomerUpdate,
SDSApplication {
    private static final boolean SIMULATE = "true".equals(System.getProperty("SimulateSWDL"));
    private static final boolean MUTE_DURING_CUSTOMER_UPDATE = "true".equals(System.getProperty("MuteDuringCustomerUpdate"));
    private static final int[] EMPTY_ARRAY = new int[0];
    private static final int MODE_NONE = 0;
    private static final int MODE_ENGINEERING = 1;
    private static final int MODE_CUSTOMER = 2;
    private static final int MODE_LANGCHANGE = 3;
    public static final int MODULE_ID = 17;
    public static SWDLModelBank modelPool;
    static final int OFF_VALUE = 0;
    static final int ON_VALUE = 1;
    static final int ERROR_VALUE = 2;
    static LogChannel logDSI;
    static LogChannel logHMI;
    static LogChannel logMain;
    AudioMgmtDSIHandler audioHandler;
    CustomerUpdateModelAccess modelAccess = null;
    boolean langChangeDownloadStarted = false;
    private boolean swdlHMIActive = false;
    private int mode = 0;
    SwdlDeviceInfoDSIHandler deviceInfoDSIHandler;
    SwdlSelectionDSIHandler selectionDSIHandler;
    SwdlProgressDSIHandler progressDSIHandler;
    SwdlLoggingDSIHandler loggingDSIHandler;
    SelectionManager selectionManager;
    DeviceInfoManager deviceManager;
    PopupHandler popupHandler;
    ProgressManager progressManager;
    LoggingManager loggingManager;
    private boolean lameClients = false;
    private boolean pttBlocked = false;

    public SwdlApp(BundleContext bundleContext) {
        logDSI = Framework.getLogChannel("App.Swdl.DSI");
        logHMI = Framework.getLogChannel("App.Swdl.HMI");
        logMain = Framework.getLogChannel("App.Swdl.Main");
        logMain.log(1000000, 1114411);
        modelPool = new SWDLModelBank();
        this.initDSIHandlers();
        this.setupEngineeringDownload();
        if (!MUTE_DURING_CUSTOMER_UPDATE) {
            logMain.log(100000, 1114412);
        }
        this.audioHandler = new AudioMgmtDSIHandler(this);
    }

    public void initDSIHandlers() {
        this.deviceInfoDSIHandler = new SwdlDeviceInfoDSIHandler();
        this.selectionDSIHandler = new SwdlSelectionDSIHandler(this);
        this.progressDSIHandler = new SwdlProgressDSIHandler();
        this.loggingDSIHandler = new SwdlLoggingDSIHandler();
        this.initWaitForLameClients();
        if (SIMULATE) {
            this.getSelectionDSIHandler().waitForLameClients();
            Utilities.sleep(1000L);
            this.getSelectionDSIHandler().updateLameClients(new LameClient[]{new LameClient("RU", 259), new LameClient("CDC", 261)}, 1);
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(20000L);
                    SwdlApp.this.getSelectionDSIHandler().updateLameClients(new LameClient[]{new LameClient("CDC", 261)}, 1);
                    Utilities.sleep(10000L);
                    SwdlApp.this.getSelectionDSIHandler().updateLameClients(new LameClient[0], 1);
                }
            });
        }
    }

    void setSwdlDeviceInfoDSI(DSISwdlDeviceInfo dSISwdlDeviceInfo) {
        if (dSISwdlDeviceInfo == null) {
            this.getDeviceInfoDSIHandler().deinit();
        } else {
            this.getDeviceInfoDSIHandler().reinit(dSISwdlDeviceInfo, this.getDeviceManager());
        }
    }

    void setSwdlSelectionDSI(DSISwdlSelection dSISwdlSelection) {
        if (dSISwdlSelection == null) {
            this.getSelectionDSIHandler().deinit();
        } else {
            this.getSelectionDSIHandler().reinit(dSISwdlSelection, this.getSelectionManager());
        }
    }

    void setSwdlProgressDSI(DSISwdlProgress dSISwdlProgress) {
        if (dSISwdlProgress == null) {
            this.getProgressDSIHandler().deinit();
        } else {
            this.getProgressDSIHandler().reinit(dSISwdlProgress, this.getProgressManager());
        }
    }

    void setSwdlLoggingDSI(DSISwdlLogging dSISwdlLogging) {
        if (dSISwdlLogging == null) {
            this.getLoggingDSIHandler().deinit();
        } else {
            this.getLoggingDSIHandler().reinit(dSISwdlLogging, this.getLoggingManager());
        }
    }

    void muteAudio(String string, boolean bl) {
        logMain.log(10000000, 1114413, (Object)string);
        try {
            if (bl) {
                Framework.getMessageDistributor().sendMessage(5);
            }
            if (this.audioHandler != null) {
                this.audioHandler.requestAudio(7);
            }
        }
        catch (Exception exception) {
            logMain.log(100000, 1114414, (Object)string, (Throwable)exception);
        }
    }

    private void unmuteAudio(String string, boolean bl) {
        logMain.log(10000000, 1114415, (Object)string);
        try {
            if (bl) {
                Framework.getMessageDistributor().sendMessage(7);
            }
            if (this.audioHandler != null) {
                this.audioHandler.returnAudio(7);
            }
        }
        catch (Exception exception) {
            logMain.log(100000, 0x110130, (Object)string, (Throwable)exception);
        }
    }

    private LabelModelApp getLameClientsLabel() {
        return SwdlApp.modelPool.swdlLameClientsLabel;
    }

    private ChoiceModelApp getDevicesReadyChoice() {
        return SwdlApp.modelPool.swdlDevicesReadyChoice;
    }

    private ButtonModelApp getIgnoreBusyDeviceButton() {
        return SwdlApp.modelPool.swdlIgnoreBusyDeviceButton;
    }

    void initWaitForLameClients() {
        logHMI.log(10000000, 0x110131);
        String string = this.getSelectionDSIHandler().getLameClientList();
        if (string == null) {
            this.updateLameClients(false, "-");
        } else {
            this.updateLameClients(true, string);
        }
    }

    boolean isLameClients() {
        return this.lameClients;
    }

    boolean isSWDLEntered() {
        return this.swdlHMIActive;
    }

    public void updateLameClients(boolean bl, String string) {
        logHMI.log(10000000, 1114418, bl);
        this.lameClients = bl;
        this.getLameClientsLabel().setText(string);
        this.getDevicesReadyChoice().setValue(bl ? 0 : 1);
        if (!bl) {
            this.getIgnoreBusyDeviceButton().fireEvent(0);
        }
    }

    public synchronized void setupEngineeringDownload() {
        if (this.getPopupManager() == null) {
            this.setPopupManager(new PopupHandler(this.getProgressDSIHandler()));
        }
        if (this.mode != 1) {
            this.setSelectionManager(new EngineeringSelectionManager(this));
            this.setDeviceManager(new EngineeringDeviceInfoManager(this));
            this.setProgressManager(new EngineeringProgressManager(this));
            this.setLoggingManager(new EngineeringLoggingManager(this));
            this.mode = 1;
        }
    }

    public synchronized void setupSpeechSelectionDownload(String string) {
        if (this.getPopupManager() == null) {
            this.setPopupManager(new PopupHandler(this.getProgressDSIHandler()));
        }
        this.setSelectionManager(new LanguageSelectionManager(this));
        this.setDeviceManager(new LanguageDeviceInfoManager(this, string));
        this.setProgressManager(new LanguageProgressManager(this));
        this.mode = 3;
    }

    public synchronized void setupCustomerDownload(CustomerUpdateModelAccess customerUpdateModelAccess) {
        if (this.getPopupManager() == null) {
            this.setPopupManager(new PopupHandler(this.getProgressDSIHandler()));
        }
        this.modelAccess = customerUpdateModelAccess;
        this.setSelectionManager(new CustomerSelectionManager(this, customerUpdateModelAccess));
        this.setDeviceManager(new CustomerDeviceInfoManager(this, customerUpdateModelAccess));
        this.setProgressManager(new CustomerProgressManager(this, customerUpdateModelAccess));
        this.mode = 2;
    }

    public SelectionManager getSelectionManager() {
        return this.selectionManager;
    }

    public void setSelectionManager(SelectionManager selectionManager) {
        this.selectionManager = selectionManager;
        this.getSelectionDSIHandler().init(selectionManager);
    }

    public DeviceInfoManager getDeviceManager() {
        return this.deviceManager;
    }

    public void setDeviceManager(DeviceInfoManager deviceInfoManager) {
        this.deviceManager = deviceInfoManager;
        this.getDeviceInfoDSIHandler().init(deviceInfoManager);
    }

    public ProgressManager getProgressManager() {
        return this.progressManager;
    }

    public void setProgressManager(ProgressManager progressManager) {
        this.progressManager = progressManager;
        this.getProgressDSIHandler().init(progressManager);
    }

    public LoggingManager getLoggingManager() {
        return this.loggingManager;
    }

    public void setLoggingManager(LoggingManager loggingManager) {
        this.loggingManager = loggingManager;
        this.getLoggingDSIHandler().init(loggingManager);
    }

    public PopupHandler getPopupManager() {
        return this.popupHandler;
    }

    public void setPopupManager(PopupHandler popupHandler) {
        this.popupHandler = popupHandler;
    }

    public SwdlDeviceInfoDSIHandler getDeviceInfoDSIHandler() {
        return this.deviceInfoDSIHandler;
    }

    public SwdlSelectionDSIHandler getSelectionDSIHandler() {
        return this.selectionDSIHandler;
    }

    public SwdlProgressDSIHandler getProgressDSIHandler() {
        return this.progressDSIHandler;
    }

    public SwdlLoggingDSIHandler getLoggingDSIHandler() {
        return this.loggingDSIHandler;
    }

    public int getId() {
        return 17;
    }

    public HMIModel getModel(int n) {
        return modelPool.getModel(n);
    }

    public HMIModel[] getModels() {
        return new HMIModel[0];
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void popupHidden(int n) {
        this.getPopupManager().popupHidden(n);
    }

    public void popupRemoved(int n) {
        this.getPopupManager().popupRemoved(n);
    }

    public void popupVisible(int n) {
        this.getPopupManager().popupVisible(n);
    }

    public void screenHidden(int n) {
    }

    public void screenVisible(int n) {
    }

    void setAudioManagementDSI(DSIAudioManagement dSIAudioManagement) {
        if (dSIAudioManagement == null) {
            this.audioHandler.deinit();
        } else {
            this.audioHandler.init(dSIAudioManagement);
        }
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
    }

    public void processPowerEvent(int n) {
    }

    public void startLanguageChange(String string) {
        logMain.log(1000000, 0x110133, (Object)string);
        Framework.getLanguageManager().setProgressStage(0);
        this.setupSpeechSelectionDownload(string);
        this.blockPTT(true);
        Framework.getPowerManager().setExtendedPowerState(108);
        if (MUTE_DURING_CUSTOMER_UPDATE) {
            this.muteAudio("startLanguageChange", true);
        } else {
            logMain.log(100000, 1114420);
        }
        logMain.log(10000000, 1114421);
        this.getSelectionDSIHandler().requestFocus();
        this.getSelectionDSIHandler().doSetUserSwdl(true);
        logMain.log(10000000, 1114422);
        this.getSelectionManager().doGetSourceMedia();
        this.langChangeDownloadStarted = false;
        try {
            new File("/HBpersistence/SWDL/langChange.txt").createNewFile();
        }
        catch (IOException iOException) {
            logMain.log(100000, 1114423, (Object)"/HBpersistence/SWDL/langChange.txt");
        }
    }

    public void finishLangChangeDownload() {
        logMain.log(1000000, 1114424);
        if (this.langChangeDownloadStarted) {
            this.getSelectionDSIHandler().abortVersionUpload();
        }
        new File("/HBpersistence/SWDL/langChange.txt").delete();
        logMain.log(10000000, 1114425);
        this.getSelectionDSIHandler().doSetUserSwdl(false);
        this.getSelectionDSIHandler().releaseFocus();
        try {
            new File("/HBpersistence/SWDL/userUpdate.txt").delete();
        }
        catch (Exception exception) {
            logMain.log(10000000, 1114426, (Throwable)exception);
        }
        Framework.getPowerManager().setExtendedPowerState(109);
        if (MUTE_DURING_CUSTOMER_UPDATE) {
            this.unmuteAudio("doneLanguageChange", true);
        } else {
            logMain.log(100000, 1114427);
        }
        this.blockPTT(false);
        this.setupEngineeringDownload();
    }

    public void doneLanguageChange(int n, boolean bl) {
        logMain.log(1000000, 1114428);
        this.langChangeDownloadStarted = bl;
        Framework.getLanguageManager().downloadCompleted(n);
        if (MUTE_DURING_CUSTOMER_UPDATE) {
            this.unmuteAudio("doneLanguageChange", true);
        } else {
            logMain.log(100000, 1114427);
        }
    }

    public void initCustomerUpdate(CustomerUpdateModelAccess customerUpdateModelAccess, int n, int n2, boolean bl) {
        logMain.log(1000000, 1114429, bl);
        this.setupCustomerDownload(customerUpdateModelAccess);
        this.blockPTT(true);
        if (MUTE_DURING_CUSTOMER_UPDATE) {
            this.muteAudio("initCustomerUpdate", true);
        } else {
            logMain.log(100000, 1114420);
        }
        Framework.getPowerManager().setExtendedPowerState(108);
        logMain.log(10000000, 1114430);
        this.getSelectionDSIHandler().requestFocus();
        this.getSelectionDSIHandler().doSetUserSwdl(true);
        if (bl) {
            this.swdlProgressEntered();
        } else {
            this.getDeviceManager().setReplaceUpToDateDevices(n2 < 0);
            this.getDeviceManager().setIgnoreOldVersion(n2 == 0);
            this.getSelectionManager().preSelectDestinationMedium(n2);
            this.getSelectionManager().preSelectSourceMedium(n);
        }
    }

    public void customerUpdateDone() {
        logMain.log(1000000, 1114431);
        logMain.log(10000000, 0x110140);
        this.getSelectionDSIHandler().doSetUserSwdl(false);
        this.getSelectionDSIHandler().releaseFocus();
        this.getProgressStateChoice().setValue(0);
        Framework.getPowerManager().setExtendedPowerState(109);
        if (MUTE_DURING_CUSTOMER_UPDATE) {
            this.unmuteAudio("doneCustomerUpdate", true);
        } else {
            logMain.log(100000, 1114427);
        }
        this.blockPTT(false);
        if (Framework.getStartupManager().isUserDownloadActive()) {
            this.getProgressDSIHandler().updateTriggerPanel(1, 1);
        } else {
            this.setupEngineeringDownload();
        }
        Framework.getCustomerUpdateManager().downloadCompleted();
    }

    private ChoiceModelApp getProgressStateChoice() {
        return this.modelAccess.getProgressStateChoice();
    }

    private ChoiceModelApp getDownloadingStateChoice() {
        return this.modelAccess.getDownloadingStateChoice();
    }

    public void abortProgress() {
        logMain.log(1000000, 0x110141);
        this.getProgressManager().abortProgress();
    }

    public void abortProgressError() {
        logMain.log(1000000, 1114434);
        this.getProgressManager().abortProgressError();
    }

    public void abortProgressInterrupt() {
        logMain.log(1000000, 1114435);
        this.getProgressManager().abortProgressInterrupt();
    }

    public void abortSelection() {
        logMain.log(1000000, 0x110144);
        if (this.getProgressStateChoice().getValue() != 2) {
            this.getSelectionManager().leaveReadingMetainfo();
            this.getSelectionManager().leaveReadingReleases();
            this.getProgressStateChoice().setValue(0);
        }
    }

    public void leaveCustomerUpdate() {
        logMain.log(1000000, 1114437);
        int n = this.getProgressStateChoice().getValue();
        logMain.log(1000000, 1114438, (long)n);
        if (n <= 2) {
            this.customerUpdateDone();
        } else if (n == 4) {
            this.getSelectionDSIHandler().abortVersionUpload();
            this.customerUpdateDone();
        }
        this.getDownloadingStateChoice().setValue(0);
        this.getDownloadingStateChoice().setStatus(0);
    }

    public void readyForCustomerUpdate() {
        logMain.log(1000000, 1114439);
        if (!Framework.getStartupManager().isUserDownloadActive()) {
            this.getProgressManager().swdlProgressEntered();
            this.getSelectionDSIHandler().startDownload();
        }
    }

    public void swdlEntered() {
        logMain.log(1000000, 1114440);
        this.swdlHMIActive = true;
        logMain.log(10000000, 1114441);
        Framework.getHMIService().disablePopups();
        this.setupEngineeringDownload();
        this.blockPTT(true);
        if (!Framework.getSysApp().isSwdlActive()) {
            this.muteAudio("swdlEntered", false);
        }
        logMain.log(10000000, 1114442);
        this.getSelectionDSIHandler().requestFocus();
        this.getSelectionDSIHandler().doSetUserSwdl(false);
        if (!Framework.getSysApp().isSwdlActive()) {
            logMain.log(10000000, 1114443);
            this.getSelectionManager().doGetSourceMedia();
        } else {
            logMain.log(10000000, 1114444);
            Framework.getHMIService().enablePopups();
        }
    }

    public void swdlExit() {
        logMain.log(1000000, 1114445);
        this.swdlHMIActive = false;
        logMain.log(10000000, 1114446);
        this.getSelectionDSIHandler().releaseFocus();
        logMain.log(10000000, 1114447);
        Framework.getHMIService().enablePopups();
        if (!Framework.getSysApp().isSwdlActive()) {
            this.unmuteAudio("swdlExit", false);
        }
        this.blockPTT(false);
    }

    public void swdlProgressEntered() {
        logMain.log(1000000, 0x110150);
        this.getProgressManager().swdlProgressEntered();
    }

    public void swdlProgressExit() {
        logMain.log(1000000, 0x110151);
        this.getProgressManager().swdlProgressExit();
    }

    public void swdlProgressDetailEntered() {
        logMain.log(1000000, 1114450);
        this.getProgressManager().swdlProgressDetailEntered();
    }

    public void swdlProgressDetailExit() {
        logMain.log(1000000, 1114451);
        this.getProgressManager().swdlProgressDetailExit();
    }

    public void swdlRebootEntered() {
        logMain.log(1000000, 1114452);
        logHMI.log(1000000, 1114452);
    }

    public void swdlStartWaitLostDevices() {
        logMain.log(1000000, 0x110155);
        this.getProgressManager().swdlStartWaitLostDevices();
    }

    public void swdlStopWaitLostDevices() {
        logMain.log(1000000, 1114454);
        this.getProgressManager().swdlStopWaitLostDevices();
    }

    public void swdlSummaryEntered() {
        logMain.log(1000000, 1114455);
        this.getProgressManager().swdlSummaryEntered();
    }

    public void swdlSummaryExit() {
        logMain.log(1000000, 1114456);
        logHMI.log(1000000, 1114456);
        this.getDeviceInfoDSIHandler().stopSummaryChangedNotification();
    }

    public void swdlTriggerEntered() {
        logMain.log(1000000, 1114457);
        logHMI.log(1000000, 1114457);
        this.getProgressDSIHandler().startProgressUpdates();
    }

    public void swdlTriggerExit() {
        logMain.log(1000000, 1114458);
        logHMI.log(1000000, 1114458);
        this.getProgressDSIHandler().stopPanelNotification();
    }

    public void swdlDeviceSelectEntered() {
        logMain.log(1000000, 1114459);
        this.getDeviceManager().doGetDevices(1, null, false);
    }

    public void swdlModuleSelectEntered() {
        logMain.log(1000000, 1114460);
        logHMI.log(1000000, 1114460);
        this.getDeviceInfoDSIHandler().doGetModules();
        if (SIMULATE) {
            ATIPThreadPool.getDefault().execute(new Runnable(){

                public void run() {
                    Utilities.sleep(500L);
                    SwdlApp.this.getDeviceInfoDSIHandler().getModules(new String[]{"AMP", "AM/FM", "DAB", "X", "Y", "Z", "Mod_7", "Mod_8", "Mod_9", "Mod_10", "Mod_11", "Mod_12", "Mod_13", "Mod_14", "Mod_15", "Mod_16"}, new int[]{1, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, new short[]{2, 3, 4, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2});
                }
            });
        }
    }

    public void swdlInterruptDownload() {
        logMain.log(1000000, 1114461);
        logHMI.log(1000000, 1114461);
        String string = this.getProgressManager().getSelectedDevice();
        logMain.log(10000000, 1114462, (Object)string);
        this.getPopupManager().indicatePopUp(1, string, (byte)20, 0, 0, "Interrupt download ?");
    }

    public void swdlAbortReadingMetainfo() {
        logMain.log(1000000, 1114463);
        this.getSelectionManager().leaveReadingMetainfo();
    }

    public void swdlAbortReadingReleases() {
        logMain.log(1000000, 0x110160);
        this.getSelectionManager().leaveReadingReleases();
    }

    public void swdlLeaveSummaryChanged() {
        logMain.log(1000000, 0x110161);
        this.getDeviceManager().leaveSummaryChanged();
    }

    public void swdlLeavePopupByHKReturn() {
        logMain.log(1000000, 1114466);
        this.getPopupManager().handleHKReturn();
    }

    public void swdlLoggingEntered() {
        logMain.log(10000000, 1114467);
        this.getLoggingManager().doGetHistory();
    }

    public void blockPTT(boolean bl) {
        logMain.log(1000000, 1114468, bl);
        this.pttBlocked = bl;
    }

    public int[] getCommands() {
        return EMPTY_ARRAY;
    }

    public String getStatus(int n) {
        return null;
    }

    public boolean isPTTBlocked() {
        return this.pttBlocked;
    }

    public void processCommand(int n, String string, String string2) {
    }

    public void pttTyped() {
    }

    public void sessionEnded() {
    }
}

