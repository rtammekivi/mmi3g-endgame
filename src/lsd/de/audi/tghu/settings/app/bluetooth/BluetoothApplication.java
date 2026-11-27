/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app.bluetooth;

import de.audi.atip.base.Framework;
import de.audi.atip.interapp.BluetoothService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.statemachine.ap.SettingsActionProxy;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.commandlist.CommandListManager;
import de.audi.tghu.settings.app.LanguageProcessor;
import de.audi.tghu.settings.app.ModelAccess;
import de.audi.tghu.settings.app.SettingsModelBank;
import de.audi.tghu.settings.app.bluetooth.AdbBtCommunicator;
import de.audi.tghu.settings.app.bluetooth.BluetoothAccessibleHandler;
import de.audi.tghu.settings.app.bluetooth.BluetoothHMIApplication;
import de.audi.tghu.settings.app.bluetooth.BluetoothHelper;
import de.audi.tghu.settings.app.bluetooth.BluetoothItemManager;
import de.audi.tghu.settings.app.bluetooth.BluetoothPasskeyHelper;
import de.audi.tghu.settings.app.bluetooth.BluetoothServiceImpl;
import de.audi.tghu.settings.app.bluetooth.BluetoothStatusLineManager;
import de.audi.tghu.settings.app.bluetooth.BluetoothStorage;
import de.audi.tghu.settings.app.bluetooth.DeviceAddressProfileMap;
import de.audi.tghu.settings.app.bluetooth.ProfileInfo;
import de.audi.tghu.settings.app.bluetooth.ProfileSorter;
import de.audi.tghu.settings.app.bluetooth.ReconnectState;
import de.audi.tghu.settings.app.bluetooth.TrustedDeviceRow;
import de.audi.tghu.settings.app.bluetooth.commands.InquiryCommand;
import de.audi.tghu.settings.app.bluetooth.commands.InquiryManager;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.bluetooth.DSIBluetooth;

public class BluetoothApplication
implements SettingsActionProxy,
MessageListener {
    private DSIBluetooth bluetooth;
    private ProfileSorter profileSorter;
    private BluetoothStorage storage;
    private String deviceAddress = "";
    private String trustedDeviceAddress = "";
    private String deviceName = "";
    private boolean activeLocalBondingProcess = false;
    private boolean simapBonding = false;
    private boolean requestingProfiles = false;
    private int btState = -1;
    private int sclampState = 0;
    private DeviceAddressProfileMap deviceAddressProfileMap;
    private ProfileInfo currentProfile;
    private LogChannel logger;
    private BluetoothAccessibleHandler bluetoothAccessibleHandler;
    private BluetoothItemManager itemManager;
    private BluetoothStatusLineManager statusLineManager;
    private boolean isSimInBths;
    private ReconnectState reconnectState;
    private InquiryManager inquiryManager;
    private CommandListManager cmdListManager;
    private AdbBtCommunicator btInterApp;
    private BluetoothHMIApplication btHmiApp;
    private BluetoothServiceImpl btService;
    private BluetoothPasskeyHelper passkeyHelper;
    private boolean bluetoothEntered = false;

    public BluetoothApplication(LogChannel logChannel, int n, BluetoothHMIApplication bluetoothHMIApplication, BluetoothStorage bluetoothStorage) {
        this.start();
        this.profileSorter = new ProfileSorter();
        this.logger = logChannel;
        this.storage = bluetoothStorage;
        this.btHmiApp = bluetoothHMIApplication;
        this.passkeyHelper = new BluetoothPasskeyHelper(this, this.logger);
        this.btInterApp = new AdbBtCommunicator(this.logger, this);
        this.deviceAddressProfileMap = new DeviceAddressProfileMap(this, logChannel);
        this.itemManager = new BluetoothItemManager(this, this.logger);
        this.statusLineManager = new BluetoothStatusLineManager(this.logger, this);
        this.reconnectState = new ReconnectState();
        this.inquiryManager = new InquiryManager(this, this.logger);
        this.bluetoothAccessibleHandler = new BluetoothAccessibleHandler(this.logger, n, this);
        this.btService = new BluetoothServiceImpl(this, this.logger);
        this.logger.log(1000000, 721126);
        this.bluetoothAccessibleHandler.register();
        this.logger.log(10000000, 721127);
    }

    private void checkAmiActivation() {
        if (BluetoothHelper.isAmiActivated()) {
            this.logger.log(10000000, 721128);
            this.getItemManager().enableProfilesForHmi(new int[]{1024, 262144});
            this.logger.log(10000000, 721129);
        } else {
            this.logger.log(10000000, 721130);
            SettingsModelBank settingsModelBank = ModelAccess.getModels();
            settingsModelBank.btHideAudioSearchChoice.setValue(1);
            this.getItemManager().disableProfilesForHmi(new int[]{1024, 262144});
            this.logger.log(10000000, 721131);
        }
    }

    void start() {
    }

    public void stop() {
    }

    boolean isBluetoothAppEntered() {
        return this.bluetoothEntered;
    }

    public AdbBtCommunicator getAdbBtCommunicator() {
        return this.btInterApp;
    }

    public BluetoothPasskeyHelper getPasskeyHelper() {
        return this.passkeyHelper;
    }

    public BluetoothService getBluetoothService() {
        return this.btService;
    }

    public int getBtState() {
        return this.btState;
    }

    public ProfileSorter getProfileSorter() {
        return this.profileSorter;
    }

    public BluetoothHMIApplication getHmiApp() {
        return this.btHmiApp;
    }

    public InquiryManager getInquiryManager() {
        return this.inquiryManager;
    }

    public ReconnectState getReconnectState() {
        return this.reconnectState;
    }

    public CommandListManager getCmdListManager() {
        return this.cmdListManager;
    }

    public void setCmdListManager(CommandListManager commandListManager) {
        this.cmdListManager = commandListManager;
    }

    public void setBluetooth(DSIBluetooth dSIBluetooth) {
        this.logger.log(1000000, 721132);
        this.bluetooth = dSIBluetooth;
        this.checkAmiActivation();
    }

    void changeClampSState(int n) {
        this.logger.log(10000000, 721133, (long)n);
        if (n == 0) {
            this.bluetoothAccessibleHandler.updateClampSState(false);
        } else {
            this.bluetoothAccessibleHandler.updateClampSState(true);
        }
    }

    void clampSStateChanged(int n) {
        this.logger.log(10000000, 721134, (long)n);
        this.sclampState = n;
        this.checkSClampAndBtState();
    }

    void accessibleModeSelectedInHMI(int n) {
        this.logger.log(1000000, 721135, (long)n);
        this.bluetoothAccessibleHandler.accessibleModeSelectedInHMI(n);
    }

    void accessibleModeUpdated(int n) {
        this.bluetoothAccessibleHandler.updateAccessibleMode(n);
    }

    public void btStateChanged(int n) {
        this.logger.log(10000000, 721136, (long)n);
        this.btState = n;
        this.checkSClampAndBtState();
    }

    private void checkSClampAndBtState() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        if (this.sclampState == 1 && this.btState == 0) {
            this.logger.log(10000000, 721137);
            if (settingsModelBank.btGreyOutSettingsItemsChoice.getValue() == 1) {
                settingsModelBank.btGreyOutSettingsItemsChoice.setValue(0);
            }
        } else {
            this.logger.log(10000000, 721138);
            if (settingsModelBank.btGreyOutSettingsItemsChoice.getValue() == 0) {
                settingsModelBank.btGreyOutSettingsItemsChoice.setValue(1);
            }
        }
    }

    public void switchBTState(int n) {
        this.logger.log(1000000, 721139);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721140);
            return;
        }
        try {
            this.bluetooth.requestSwitchBTState(n);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public void searchForBTDevices() {
        this.logger.log(1000000, 721141);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721142);
            return;
        }
        try {
            this.bluetooth.requestInquiry(8, 20, 4);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    void removeAuthentication(String string) {
        this.logger.log(1000000, 721143, (Object)string, (Object)this.deviceName);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721144);
            return;
        }
        try {
            this.bluetooth.requestRemoveAuthentication(string);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public void rejectExternalBonding(String string, String string2) {
        this.logger.log(1000000, 721145, (Object)string, (Object)string2);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721146);
            return;
        }
        try {
            this.bluetooth.requestPasskeyResponse(string, string2, 0, 0);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    void sendPasskey(String string, String string2) {
        this.logger.log(1000000, 721147, (Object)string, (Object)string2);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721148);
            return;
        }
        try {
            this.bluetooth.requestPasskeyResponse(string, string2, 1, 1);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public boolean setSDPRecord(long l) {
        this.logger.log(1000000, 721149, (Object)Long.toBinaryString(l), l);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721150);
            return false;
        }
        try {
            this.bluetooth.requestSetCurrentSDPRecord(l);
            return true;
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
            return false;
        }
    }

    public void continueReconnect() {
        this.logger.log(1000000, 721151);
    }

    public void abortReconnect() {
        this.logger.log(1000000, 721154);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721155);
            return;
        }
        try {
            this.bluetooth.requestReconnectAbort();
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    void acceptIncomingRequest(String string, int n, boolean bl) {
        this.logger.log(1000000, 721156, (Object)string, (long)n);
        this.logger.log(1000000, 721157, bl);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721158);
            return;
        }
        try {
            this.bluetooth.requestAcceptIncomingServiceRequest(string, n, bl);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    void setAccessibleMode(int n) {
        this.logger.log(1000000, 721161, (long)n);
        this.getStatusLineManager().discoverabilityChanged(n);
        if (this.bluetooth == null) {
            this.logger.log(1000000, 721162);
            return;
        }
        try {
            this.bluetooth.setAccessibleMode(n);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public void abortInquiry() {
        this.logger.log(1000000, 721163);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721164);
            return;
        }
        try {
            this.bluetooth.abortInquiry();
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public void cancelConnect(String string) {
        this.logger.log(1000000, 721165, (Object)string, (Object)this.deviceName);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721166);
            return;
        }
        try {
            this.bluetooth.abortConnectService(string);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    void restoreFactorySettings() {
        this.logger.log(1000000, 721167);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721168);
            return;
        }
        try {
            this.bluetooth.requestRestoreFactorySettings();
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public void connectBTService(String string, int n) {
        this.logger.log(1000000, 721169, (Object)string, (long)n);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721170);
            return;
        }
        try {
            this.bluetooth.requestConnectService(string, n);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public void disconnectBTService(String string, int n) {
        this.logger.log(1000000, 721171, (Object)string, (Object)this.deviceName);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721172);
            return;
        }
        try {
            this.bluetooth.requestDisconnectService(string, n);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    void setUserFriendlyName(String string) {
        this.logger.log(1000000, 721173, (Object)string);
        if (this.bluetooth == null) {
            this.logger.log(10000, 721174);
            return;
        }
        try {
            this.bluetooth.setUserFriendlyName(string);
        }
        catch (Exception exception) {
            this.logger.log(10000, exception);
        }
    }

    public String getCurrentDeviceAddress() {
        return this.deviceAddress;
    }

    public void setCurrentDeviceAddress(String string) {
        this.deviceAddress = string;
    }

    String getCurrentTrustedDeviceAddress() {
        return this.trustedDeviceAddress;
    }

    public void setCurrentTrustedDeviceAddress(String string) {
        this.trustedDeviceAddress = string;
    }

    String getCurrentDeviceName() {
        return this.deviceName;
    }

    void setCurrentDeviceName(String string) {
        this.deviceName = string;
    }

    ProfileInfo getCurrentProfileInfo() {
        return this.currentProfile;
    }

    void setCurrentProfileInfo(ProfileInfo profileInfo) {
        this.currentProfile = profileInfo;
    }

    boolean isActiveLocalBondingProcess() {
        return this.activeLocalBondingProcess;
    }

    public void setActiveLocalBondingProcess(boolean bl) {
        this.activeLocalBondingProcess = bl;
    }

    boolean isActiveProfileRequest() {
        return this.requestingProfiles;
    }

    void setActiveProfileRequest(boolean bl) {
        this.requestingProfiles = bl;
    }

    boolean isSimapBonding() {
        return this.simapBonding;
    }

    void setSimapBonding(boolean bl) {
        this.simapBonding = bl;
    }

    public DeviceAddressProfileMap getDeviceAddressProfileMap() {
        return this.deviceAddressProfileMap;
    }

    BluetoothAccessibleHandler getBtAccessibleHandler() {
        return this.bluetoothAccessibleHandler;
    }

    public BluetoothItemManager getItemManager() {
        return this.itemManager;
    }

    public BluetoothStatusLineManager getStatusLineManager() {
        return this.statusLineManager;
    }

    BluetoothStorage getStorage() {
        return this.storage;
    }

    boolean isSimInBths() {
        return this.isSimInBths;
    }

    void setSimInBths(boolean bl) {
        this.logger.log(10000000, 721175, bl);
        this.isSimInBths = bl;
        this.logger.log(10000000, 721176);
        this.statusLineManager.phoneModeChanged();
    }

    public String[] getBthsDevices() {
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        int n = settingsModelBank.btDeviceList.getLength();
        this.logger.log(10000000, 721177, (long)n);
        List arrayList = new ArrayList();
        TrustedDeviceRow trustedDeviceRow = null;
        for (int i = 0; i < n; ++i) {
            trustedDeviceRow = new TrustedDeviceRow();
            settingsModelBank.btDeviceList.getRow(i, trustedDeviceRow.getCells());
            List list = this.deviceAddressProfileMap.getProfiles(trustedDeviceRow.getDeviceAddress());
            if (list != null) {
                int n2 = list.size();
                ProfileInfo profileInfo = null;
                for (int j = 0; j < n2; ++j) {
                    this.logger.log(10000000, 721178, (Object)trustedDeviceRow.getDeviceName());
                    profileInfo = (ProfileInfo)list.get(j);
                    this.logger.log(10000000, 721179, (long)profileInfo.getProfile(), (long)profileInfo.getServiceActive());
                    if (!(profileInfo.getServiceActive() != 2 || profileInfo.getProfile() != 16)) {
                        this.logger.log(10000000, 721180, (Object)trustedDeviceRow.getDeviceName());
                        arrayList.add(trustedDeviceRow.getDeviceName());
                    }
                }
                continue;
            }
            this.logger.log(10000000, 721181, (Object)trustedDeviceRow.getDeviceAddress(), (Object)trustedDeviceRow.getDeviceName());
        }
        String[] stringArray = (String[])(Object)arrayList.toArray(new String[arrayList.size()]);
        return stringArray;
    }

    public void bluetoothInquiryLeft() {
        this.logger.log(10000000, "[BluetoothApplication#bluetoothInquiryLeft] User left the inquiry screen -> abort inquiry!");
        CommandList commandList = this.getCmdListManager().getActiveCommandList();
        if (commandList != null && commandList.getCurrentCommand() != null) {
            this.logger.log(10000000, "[BluetoothApplication#bluetoothInquiryLeft] Current command: '%1'", (Object)commandList.getCurrentCommand());
            if (commandList.getCurrentCommand().toString().equals((de.audi.tghu.settings.app.bluetooth.commands.InquiryCommand.class).getName())) {
                this.logger.log(10000000, "[BluetoothApplication#bluetoothInquiryLeft] Current command: '%1'", (Object)commandList.getCurrentCommand());
                InquiryCommand inquiryCommand = (InquiryCommand)commandList.getCurrentCommand();
                inquiryCommand.abort();
            }
        } else {
            this.logger.log(10000000, "[BluetoothApplication#bluetoothInquiryLeft] No active command for abortion present, do nothing!");
        }
        this.logger.log(10000000, 721183);
        this.continueReconnect();
    }

    public void bluetoothAppEntered() {
        this.logger.log(10000000, 721184);
        this.bluetoothEntered = true;
    }

    public void bluetoothAppLeft() {
        this.logger.log(10000000, 721185);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.settingsColorSchemeChoice.setValue(0);
        settingsModelBank.btExitToApplicationChoice.setValue(-1);
        CommandList commandList = this.getCmdListManager().getActiveCommandList();
        if (commandList != null && commandList.getCurrentCommand() != null) {
            this.logger.log(10000000, 721186, (Object)commandList.getCurrentCommand());
            commandList.getCurrentCommand().abort();
        } else {
            this.logger.log(10000000, 721187);
        }
        this.bluetoothEntered = false;
    }

    public void clearBtEntrySwitchModel() {
        this.logger.log(10000000, 721188);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.btSwitchEntyStateChoice.setValue(0);
    }

    public void abortConnectByHkReturn() {
        this.logger.log(10000000, 721189);
        CommandList commandList = this.getCmdListManager().getActiveCommandList();
        if (commandList != null && commandList.getCurrentCommand() != null) {
            this.logger.log(10000000, 721190, (Object)commandList.getCurrentCommand());
            commandList.getCurrentCommand().abort();
        } else {
            this.logger.log(10000000, 721191);
        }
    }

    public void setCursorInBluetoothMain(int n) {
        this.logger.log(10000000, 721192, (long)n);
        SettingsModelBank settingsModelBank = ModelAccess.getModels();
        settingsModelBank.bluetoothMainCursorposChoice.setValue(n);
    }

    public void bondingProgressPinReturn() {
        this.logger.log(10000000, 721193);
    }

    public void abortPairingByHkReturnDuringInquiry() {
        this.logger.log(10000000, 721194);
        CommandList commandList = this.getCmdListManager().getActiveCommandList();
        if (commandList != null && commandList.getCurrentCommand() != null) {
            this.logger.log(10000000, 721195, (Object)commandList.getCurrentCommand());
            if (commandList.getCurrentCommand().toString().equals((de.audi.tghu.settings.app.bluetooth.commands.InquiryCommand.class).getName())) {
                this.logger.log(10000000, 721195, (Object)commandList.getCurrentCommand());
                InquiryCommand inquiryCommand = (InquiryCommand)commandList.getCurrentCommand();
                inquiryCommand.pairingAbortedDuringInquiry();
            }
        } else {
            this.logger.log(10000000, 721196);
        }
        ModelAccess.setBtSearchStateChoiceToWaiting();
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
        if (n == 23) {
            this.logger.log(10000000, 721197);
            this.restoreFactorySettings();
        }
    }

    public void obexAbortedbyHkReturn() {
    }

    public void abortProgress() {
        Framework.getCustomerUpdateManager().abortProgress();
    }

    public void abortProgressError() {
        Framework.getCustomerUpdateManager().abortProgressError();
    }

    public void abortProgressInterrupt() {
        Framework.getCustomerUpdateManager().abortProgressInterrupt();
    }

    public void abortSelection() {
        Framework.getCustomerUpdateManager().abortSelection();
    }

    public void leaveCustomerUpdate() {
        Framework.getCustomerUpdateManager().leaveCustomerUpdate();
    }

    public void readyForCustomerUpdate() {
        Framework.getCustomerUpdateManager().readyForCustomerUpdate();
    }

    public void settingsLangBasicCdExit() {
        LanguageProcessor.settingsLangBasicCdExit();
    }

    public void langFailureLeft() {
        LanguageProcessor.langFailureLeft();
    }

    public void startLangChangeFromPopup() {
        LanguageProcessor.startLangChangeFromPopup();
    }

    public void settingsIncludesLeft() {
        Framework.getCustomerUpdateManager().resetJumpToCustomerUpdate();
        LanguageProcessor.settingsIncludesLeft();
    }

}

