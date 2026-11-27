// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app;

import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.phone.app.sds.PhoneSDSProxy;
import de.audi.tghu.phone.app.common.PhoneUtils;
import org.dsi.ifc.telephone.CFData1;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.tghu.phone.app.adb.AddressBookHandler;
import de.audi.atip.msg.MessageDistributor;
import de.audi.tghu.phone.app.sms.SMSHandler;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.RingtoneHandler;
import de.audi.tghu.phone.app.SetupButtonListener;
import de.audi.tghu.phone.app.SetupChoiceListener;
import de.audi.tghu.phone.app.StorageAccess;
import de.audi.tghu.phone.app.TelephoneListener;

public class SetupListener implements SpellerListener, ListListener, MessageListener
{
    private static SetupListener instance;
    private LogChannel set;
    private StorageAccess storageAccess;
    private SetupButtonListener setupButtonListener;
    private SetupChoiceListener setupChoiceListener;
    private SMSHandler smsHandler;
    private int codeType;
    private int pinAccessMode;
    private int callBarringMode;
    private int callBarringAccessMode;
    private int callDivertingMode;
    private int callDivertingAccessMode;
    private int callWaitingMode;
    private int clirAccessMode;
    private int facilityLockMode;
    private String currentPUK;
    private String simCardID;
    private String currentPIN;
    private String changedPIN;
    private MessageDistributor msgDistributor;
    private boolean showOKMailbox;
    private boolean phoneOn;
    
    static SetupListener getInstance(final LogChannel logChannel, final StorageAccess storageAccess, final SMSHandler smsHandler) {
        if (SetupListener.instance == null) {
            SetupListener.instance = new SetupListener(logChannel, storageAccess, smsHandler);
        }
        return SetupListener.instance;
    }
    
    public static SetupListener getInstance() {
        return SetupListener.instance;
    }
    
    private SetupListener(final LogChannel set, final StorageAccess storageAccess, final SMSHandler smsHandler) {
        this.facilityLockMode = -1;
        this.showOKMailbox = false;
        this.set = set;
        this.storageAccess = storageAccess;
        this.smsHandler = smsHandler;
        this.setupButtonListener = new SetupButtonListener(set, this);
        this.setupChoiceListener = new SetupChoiceListener(set, this);
        this.start();
        this.set.log(10000000, 197142);
    }
    
    void start() {
        this.callBarringMode = 0;
        this.setCodeType(-1);
        ModelAccess.setPrivacyModeModel(1);
        ModelAccess.setMailboxNumberAvailableModel(0);
        this.registerListeners();
        this.initModelsFromStorage();
    }
    
    private void registerListeners() {
        final PhoneModelBank models = ModelAccess.getModels();
        models.barringPasswordSpeller.setSpellerListener(this);
        models.changePinSpeller.setSpellerListener(this);
        models.changeNewPinSpeller.setSpellerListener(this);
        models.changeNewPin2Speller.setSpellerListener(this);
        models.codeSpeller.setSpellerListener(this);
        models.disablePinSpeller.setSpellerListener(this);
        models.mailboxNumberSpeller.setSpellerListener(this);
        models.networkSelectionList.setListListener(this);
        models.ringTonesList.setListListener(this);
        models.callDivertingNumberSpeller.setSpellerListener(this);
    }
    
    private void initModelsFromStorage() {
        ModelAccess.setAutoPINModel(1);
        ModelAccess.setAutoAnswerModel(this.storageAccess.loadAutoAnswerFlag());
        ModelAccess.setAutoRedialModel(this.storageAccess.loadAutoRedialFlag());
        this.setupChoiceListener.itemSelectedPrivacyModeChoice(this.retrievePrivacyModeFlag());
        ModelAccess.setCallStackSortModel(this.storageAccess.loadCallStackSortFlag());
    }
    
    void stop() {
        SetupListener.instance = null;
    }
    
    public void keyPressed(final int n) {
        this.set.log(10000000, 197143, n);
    }
    
    public void keyReleased(final int n) {
        this.set.log(10000000, 197144, n);
    }
    
    public void keyTyped(final int n) {
        this.set.log(10000000, 197145, n);
        switch (n) {
            case 30122: {
                this.keyTypedChangePINSpeller();
                break;
            }
            case 30120: {
                this.keyTypedChangeNewPINSpeller();
                break;
            }
            case 30121: {
                this.keyTypedChangeNewPIN2Speller();
                break;
            }
            case 30149: {
                this.keyTypedDisablePINSpeller();
                break;
            }
            case 30046: {
                this.keyTypedBarringPasswordSpeller();
                break;
            }
            case 30073: {
                this.keyTypedCallDivertingNumberSpeller();
                break;
            }
            case 30127: {
                this.keyTypedCodeSpeller();
                break;
            }
            case 30179: {
                this.keyTypedMailboxNumberSpeller();
                break;
            }
            default: {
                this.set.log(10000, 197146, n);
                break;
            }
        }
    }
    
    private void keyTypedMailboxNumberSpeller() {
        this.set.log(10000000, 197147);
        final PhoneModelBank models = ModelAccess.getModels();
        final SpellerModelApp mailboxNumberSpeller = models.mailboxNumberSpeller;
        final String text = mailboxNumberSpeller.getText();
        final ChoiceModelApp telMemAdrImportVoiceMailboxNumberChoice = models.telMemAdrImportVoiceMailboxNumberChoice;
        if ("".equals(text) && !this.showOKMailbox) {
            telMemAdrImportVoiceMailboxNumberChoice.setValue(1);
            final AddressBookHandler instance = AddressBookHandler.getInstance();
            instance.setMode(3);
            instance.triggerStartView(1);
        }
        else {
            telMemAdrImportVoiceMailboxNumberChoice.setValue(0);
            ModelAccess.setMailboxNumberModels(text);
            TelephoneListener.getInstance().updateNumberSpellerSymbols();
            this.setMailboxNumber(text);
        }
        mailboxNumberSpeller.fireEvent(0);
    }
    
    private void keyTypedDisablePINSpeller() {
        this.set.log(10000000, 197148);
        final SpellerModelApp disablePinSpeller = ModelAccess.getModels().disablePinSpeller;
        final String text = disablePinSpeller.getText();
        this.set.log(10000000, 197149, text);
        disablePinSpeller.setStatus(0);
        this.setFacilityLockMode(0);
        PhoneApplication.getInstance().activatePIN(text, this.pinAccessMode);
    }
    
    private void keyTypedChangePINSpeller() {
        this.set.log(10000000, 197150);
        final SpellerModelApp changePinSpeller = ModelAccess.getModels().changePinSpeller;
        this.currentPIN = changePinSpeller.getText();
        this.set.log(10000000, 197151, this.currentPIN);
        changePinSpeller.fireEvent(0);
        ModelAccess.initSpellerModel(30122, 4, 8);
    }
    
    private void keyTypedChangeNewPINSpeller() {
        this.set.log(10000000, 197152);
        final SpellerModelApp changeNewPinSpeller = ModelAccess.getModels().changeNewPinSpeller;
        this.changedPIN = changeNewPinSpeller.getText();
        this.set.log(10000000, 197153, this.changedPIN);
        changeNewPinSpeller.fireEvent(0);
        ModelAccess.initSpellerModel(30120, 4, 8);
    }
    
    private void keyTypedChangeNewPIN2Speller() {
        this.set.log(10000000, 197154);
        final PhoneModelBank models = ModelAccess.getModels();
        ModelAccess.setChangePINStateModel(0, 0);
        final SpellerModelApp changeNewPin2Speller = models.changeNewPin2Speller;
        String text = changeNewPin2Speller.getText();
        if (text == null) {
            text = "";
        }
        this.set.log(10000000, 197155, text);
        boolean b = false;
        if (!text.equals(this.changedPIN)) {
            this.set.log(10000000, 197156, text, this.changedPIN);
            ModelAccess.setChangePINModel(1);
        }
        else if (this.currentPIN == this.changedPIN) {
            this.set.log(10000000, 197157, this.currentPIN);
            ModelAccess.setChangePINModel(2);
        }
        else {
            this.set.log(10000000, 197158, this.currentPIN, this.changedPIN);
            ModelAccess.setChangePINModel(0);
            changeNewPin2Speller.setStatus(0);
            b = true;
            PhoneApplication.getInstance().changeCode(0, this.currentPIN, this.changedPIN);
        }
        changeNewPin2Speller.fireEvent(0);
        if (!b) {
            ModelAccess.initSpellerModel(30121, 4, 8);
        }
    }
    
    void responseChangeCode(final int n, final int n2) {
        this.set.log(10000000, "responseChangeCode: type=%1, result=%2", n, n2);
        if (n != 0) {
            this.set.log(10000, 197160, n);
            return;
        }
        switch (n2) {
            case 0: {
                this.set.log(10000000, "responseChangeCode: PIN was changed, displaying TEL_SETUP_SECURITY_PIN_CHANGED!", n2);
                this.setCodeType(-1);
                ModelAccess.setChangePINStateModel(1, 1);
                break;
            }
            case 2:
            case 7: {
                this.set.log(100000, "responseChangeCode: Error %1 occurred, PIN NOT changed, displaying TEL_SETUP_SECURITY_PIN_ERR_1!", n2);
                ModelAccess.setChangePINStateModel(2, -1);
                break;
            }
            default: {
                this.set.log(100000, "responseChangeCode: Unhandled result %1, PIN not changed, displaying TEL_SETUP_SECURITY_PIN_ERR_3!", n2);
                ModelAccess.setChangePINStateModel(1, -1);
                break;
            }
        }
        ModelAccess.initSpellerModel(30121, 4, 8);
    }
    
    void responseActivatePIN(final int n, final int n2) {
        this.set.log(10000000, 197161, n, n2);
        if (n2 != 0) {
            this.set.log(100000, 197162);
            ModelAccess.setDisablePINModel(3);
        }
        else {
            switch (n) {
                case 1: {
                    ModelAccess.setDisablePINModel(1);
                    ModelAccess.setPINActiveModel(1);
                    this.set.log(10000000, 197163);
                    break;
                }
                case 0: {
                    ModelAccess.setDisablePINModel(2);
                    ModelAccess.setPINActiveModel(0);
                    this.set.log(10000000, 197164);
                    break;
                }
                default: {
                    this.set.log(10000, 197165, n);
                    ModelAccess.setDisablePINModel(3);
                    break;
                }
            }
        }
        ModelAccess.setDisablePINStateModel(1, 1);
    }
    
    String retrieveAutoPIN() {
        if (this.simCardID == null) {
            this.set.log(10000000, 197166);
            return null;
        }
        return this.storageAccess.loadAutoPIN(this.simCardID);
    }
    
    int retrieveAutoPINFlag() {
        if (this.simCardID == null) {
            this.set.log(10000000, 197167);
            return 1;
        }
        return this.storageAccess.loadAutoPINFlag(this.simCardID);
    }
    
    String retrieveMailboxNumber() {
        final String text1 = ModelAccess.getModels().mailboxNumberTextfield.getText1();
        if (text1 != null && !text1.equals("")) {
            return text1;
        }
        if (this.simCardID == null) {
            this.set.log(10000000, 197168);
            return null;
        }
        return this.storageAccess.loadMailboxNumber(this.simCardID);
    }
    
    int retrieveAutoAnswerFlag() {
        return this.storageAccess.loadAutoAnswerFlag();
    }
    
    int retrieveAutoRedialFlag() {
        return this.storageAccess.loadAutoRedialFlag();
    }
    
    int retrievePrivacyModeFlag() {
        return this.storageAccess.loadPrivacyModeFlag();
    }
    
    int retrieveCallStackSortFlag() {
        return this.storageAccess.loadCallStackSortFlag();
    }
    
    private void keyTypedBarringPasswordSpeller() {
        this.set.log(10000000, 197169);
        final SpellerModelApp barringPasswordSpeller = ModelAccess.getModels().barringPasswordSpeller;
        final String password = barringPasswordSpeller.getText();
        PhoneApplication.getInstance().requestCallBarring(password, this.callBarringMode, this.callBarringAccessMode, (short)1);
        this.setFacilityLockMode(1);
        barringPasswordSpeller.fireEvent(0);
        ModelAccess.initSpellerModel(30046, 0, 40);
    }
    
    private void keyTypedCallDivertingNumberSpeller() {
        this.set.log(10000000, 197170);
        ModelAccess.setCallDivertingStateModel(0, 0);
        final SpellerModelApp callDivertingNumberSpeller = ModelAccess.getModels().callDivertingNumberSpeller;
        final String text = callDivertingNumberSpeller.getText();
        final CFData1 cfData = new CFData1(this.callDivertingAccessMode, this.retrieveTelConditionForDiverting(), text, this.retrieveTelClassForDiverting(), (short)PhoneUtils.getNumType(text), (short)0);
        PhoneApplication.getInstance().requestCallForwarding(new CFData1[] { cfData });
        callDivertingNumberSpeller.fireEvent(0);
        ModelAccess.initSpellerModel(30073, 0, 40);
    }
    
    short retrieveTelClassForDiverting() {
        switch (this.callDivertingMode) {
            case 0: {
                return 255;
            }
            case 2:
            case 3:
            case 5:
            case 6: {
                return 1;
            }
            case 1: {
                return 2;
            }
            case 4: {
                return 4;
            }
            default: {
                this.set.log(100000, 197171, this.callDivertingMode);
                return 1;
            }
        }
    }
    
    int retrieveTelConditionForDiverting() {
        switch (this.callDivertingMode) {
            case 3: {
                return 1;
            }
            case 6: {
                return 2;
            }
            case 5: {
                return 3;
            }
            case 1:
            case 2:
            case 4: {
                return 0;
            }
            default: {
                this.set.log(100000, 197172, this.callDivertingMode);
                return 0;
            }
        }
    }
    
    private void keyTypedCodeSpeller() {
        this.set.log(10000000, 197173);
        final PhoneModelBank models = ModelAccess.getModels();
        final int value = models.lockStateChoice.getValue();
        this.set.log(10000000, 197174, value);
        final String text = models.codeSpeller.getText();
        switch (value) {
            case 1: {
                this.keyTypedRequirePIN(text);
                break;
            }
            case 4: {
                this.keyTypedRequirePUK(text);
                break;
            }
            case 7: {
                this.keyTypedPINInvalid(text);
                break;
            }
            case 8: {
                this.keyTypedPINConfirm();
                break;
            }
            default: {
                this.set.log(10000, 197175, value);
                break;
            }
        }
    }
    
    private void keyTypedRequirePIN(final String currentPIN) {
        this.currentPIN = currentPIN;
        this.set.log(10000000, 197176, currentPIN, this.currentPIN);
        TelephoneListener.getInstance().setEnteringManualPIN(true);
        PhoneApplication.getInstance().enable(0, currentPIN, "");
        PhoneSDSProxy.getInstance().getSDSHandler().silentAbort();
    }
    
    private void keyTypedRequirePUK(final String currentPUK) {
        this.set.log(10000000, 197177, currentPUK);
        this.currentPUK = currentPUK;
        this.set.log(10000000, 197178, this.currentPUK);
        ModelAccess.initCodeSpeller();
        ModelAccess.setLockStateModel(7);
    }
    
    private void keyTypedPINInvalid(final String changedPIN) {
        this.set.log(10000000, 197179, changedPIN);
        this.changedPIN = changedPIN;
        ModelAccess.initCodeSpeller();
        ModelAccess.setLockStateModel(8);
    }
    
    private void keyTypedPINConfirm() {
        this.set.log(10000000, 197180, this.changedPIN);
        final PhoneModelBank models = ModelAccess.getModels();
        final String text = models.codeSpeller.getText();
        if (text.equals(this.changedPIN)) {
            this.currentPIN = this.changedPIN;
            this.set.log(10000000, 197181, this.changedPIN, this.currentPIN);
            TelephoneListener.getInstance().setEnteringManualPIN(true);
            PhoneApplication.getInstance().enable(2, this.currentPUK, this.changedPIN);
            return;
        }
        this.set.log(10000000, 197182, text);
        models.codeSpeller.fireEvent(0);
        ModelAccess.initCodeSpeller();
    }
    
    public void itemSelected(final int n, final int n2, final int n3) {
        this.set.log(10000000, 197183, n, n2, n3);
        switch (n) {
            case 30188: {
                this.itemSelectedNetworkSelectionList(n2);
                break;
            }
            case 30223: {
                this.itemSelectedRingTonesList(n2);
                break;
            }
            default: {
                this.set.log(10000, 197184, n);
                break;
            }
        }
    }
    
    private void itemSelectedRingTonesList(int n) {
        this.set.log(10000000, 197185, (long)n);
        RingtoneHandler.getInstance().setRingTone((short)n);
        TelephoneListener telephoneListener = TelephoneListener.getInstance();
        if (telephoneListener.getCSHandler().getMPCallState() == 0) {
            this.set.log(10000000, 197186);
            RingtoneHandler.getInstance().play(0);
        } else {
            this.set.log(100000, 197187);
        }
    }
    
    private void itemSelectedNetworkSelectionList(final int n) {
        this.set.log(10000000, 197188, n);
        ModelAccess.setNetworkRegisterStatusModel(0, 0);
        final ListModelApp networkSelectionList = ModelAccess.getModels().networkSelectionList;
        final String text = ((TextListCell)networkSelectionList.getCell(n, 0)).getText();
        final String text2 = ((TextListCell)networkSelectionList.getCell(n, 2)).getText();
        this.set.log(10000000, 197189, text, text2);
        PhoneApplication.getInstance().requestNetworkRegistration(text2, 0);
        ModelAccess.getModels().networkSelectionList.fireEvent(0);
    }
    
    public void itemReleased(final int n, final int n2, final int n3) {
        this.set.log(10000000, 197190, n, n2, n3);
    }
    
    public void itemFocused(final int n, final int n2, final int n3) {
        this.set.log(10000000, 197191, n, n2, n3);
    }
    
    public void textChanged(final int n, final String s) {
        this.set.log(10000000, 197192, s, n);
        switch (n) {
            case 30127: {
                this.textChangedCodeSpeller(s);
                break;
            }
            case 30179: {
                this.textChangedMailboxnumberSpeller(s);
                break;
            }
            default: {
                this.set.log(10000000, 197193, n);
                break;
            }
        }
    }
    
    private void textChangedCodeSpeller(final String s) {
        this.set.log(10000000, 197194, s, ModelAccess.getModels().codeSpeller.getText());
        PhoneSDSProxy.getInstance().getSDSHandler().matchTextWithPINSequence(s);
    }
    
    private void textChangedMailboxnumberSpeller(final String s) {
        this.set.log(10000000, 197195, s);
        if (s != null && !s.equals("")) {
            this.set.log(10000000, 197196);
            this.setExitButtonInMailboxSpeller(true);
        }
        else {
            this.set.log(10000000, 197197);
        }
    }
    
    public void commandPressed(final int n, final int n2) {
        this.set.log(10000000, 197198, n, n2);
    }
    
    boolean setAutoPIN(final String s) {
        this.set.log(10000000, 197199, s);
        if (this.simCardID == null) {
            this.set.log(10000000, 197200);
            return false;
        }
        return this.storageAccess.storeAutoPIN(s, this.simCardID);
    }
    
    boolean unsetAutoPIN() {
        this.set.log(10000000, 197201);
        if (this.simCardID == null) {
            this.set.log(10000000, 197202);
            return false;
        }
        return this.storageAccess.storeAutoPIN(null, this.simCardID);
    }
    
    boolean setAutoPINFlag(final int autoPINModel) {
        this.set.log(10000000, 197203, autoPINModel);
        ModelAccess.setAutoPINModel(autoPINModel);
        if (this.simCardID == null) {
            this.set.log(10000000, 197204);
            return false;
        }
        return this.storageAccess.storeAutoPINFlag(autoPINModel, this.simCardID);
    }
    
    boolean setMailboxNumber(final String s) {
        this.set.log(10000000, 197205, s);
        if (this.simCardID == null) {
            this.set.log(10000000, 197206);
            return false;
        }
        return this.storageAccess.storeMailboxNumber(s, this.simCardID);
    }
    
    boolean setSIMCardID(final String simCardID) {
        this.simCardID = simCardID;
        this.set.log(10000000, 197207, simCardID);
        if (simCardID == null) {
            this.set.log(10000000, 197208);
            ModelAccess.setMailboxNumberAvailableModel(0);
            this.set.log(10000000, 197209);
            ModelAccess.setMailboxNumberModels("");
            return false;
        }
        if (ModelAccess.getModels().lockStateChoice.getValue() == 0) {
            this.set.log(10000000, 197210);
            ModelAccess.setMailboxNumberAvailableModel(1);
        }
        final String loadMailboxNumber = this.storageAccess.loadMailboxNumber(simCardID);
        if (loadMailboxNumber != null) {
            ModelAccess.setMailboxNumberModels(loadMailboxNumber);
        }
        TelephoneListener.getInstance().updateNumberSpellerSymbols();
        ModelAccess.setAutoPINModel(this.storageAccess.loadAutoPINFlag(simCardID));
        return this.storageAccess.touch(simCardID);
    }
    
    boolean setAutoAnswerFlag(final int autoAnswerModel) {
        this.set.log(10000000, 197211, autoAnswerModel);
        ModelAccess.setAutoAnswerModel(autoAnswerModel);
        return this.storageAccess.storeAutoAnswerFlag(autoAnswerModel);
    }
    
    boolean setAutoRedialFlag(final int autoRedialModel) {
        this.set.log(10000000, 197212, autoRedialModel);
        ModelAccess.setAutoRedialModel(autoRedialModel);
        return this.storageAccess.storeAutoRedialFlag(autoRedialModel);
    }
    
    boolean setPrivacyModeFlag(final int privacyModeModel) {
        this.set.log(10000000, 197213, privacyModeModel);
        ModelAccess.setPrivacyModeModel(privacyModeModel);
        return this.storageAccess.storePrivacyModeFlag(privacyModeModel);
    }
    
    boolean setCallStackSortFlag(final int callStackSortModel) {
        this.set.log(10000000, 197214, callStackSortModel);
        if (this.retrieveCallStackSortFlag() == callStackSortModel) {
            this.set.log(10000000, 197215);
            return false;
        }
        ModelAccess.setCallStackSortModel(callStackSortModel);
        return this.storageAccess.storeCallStackSortFlag(callStackSortModel);
    }
    
    void restoreFactorySettings() {
        this.set.log(10000000, 197087);
        RingtoneHandler.getInstance().setRingTone((short)0);
        this.storageAccess.reset();
        this.initModelsFromStorage();
        final PhoneApplication instance = PhoneApplication.getInstance();
        instance.initSetupSpellers();
        instance.initCallRelatedSpellers();
        instance.switchPowerDownDelay(1);
        this.smsHandler.restoreFactorySettings();
        instance.restoreFactorySettings();
        instance.deleteCallStack(3);
    }
    
    public void addMessageDistributor(final MessageDistributor msgDistributor) {
        this.set.log(10000000, 197216, msgDistributor);
        this.msgDistributor = msgDistributor;
    }
    
    private void setPhoneOn() {
        final int activationState = TelephoneListener.getInstance().getActivationState();
        this.phoneOn = (activationState == 5 || activationState == 1 || activationState == 7 || activationState == 9 || activationState == 0);
        this.set.log(10000000, 197217, PhoneUtils.toOnOffLogOutput(this.phoneOn));
    }
    
    public void processMessage(final int n) {
        this.set.log(10000000, 197218, n);
        final PhoneApplication instance = PhoneApplication.getInstance();
        switch (n) {
            case 31: {
                this.set.log(10000000, 197219);
                this.restoreFactorySettings();
                break;
            }
            case 2: {
                this.set.log(10000000, 197220);
                this.smsHandler.languageChanged();
                break;
            }
            case 5: {
                this.setPhoneOn();
                this.set.log(10000000, 197221);
                this.set.log(10000000, 197222);
                instance.switchPhone(false);
                break;
            }
            case 7: {
                this.set.log(10000000, 197223);
                if (this.phoneOn) {
                    this.set.log(10000000, 197224);
                    instance.switchPhone(true);
                    break;
                }
                this.set.log(10000000, 197225);
                break;
            }
            case 4: {
                break;
            }
            default: {
                this.set.log(10000000, 197226, n);
                break;
            }
        }
    }
    
    void setExitButtonInMailboxSpeller(final boolean showOKMailbox) {
        this.showOKMailbox = showOKMailbox;
        this.set.log(10000000, 197227, this.showOKMailbox, this.showOKMailbox ? "OK" : "LIST");
        ModelAccess.getModels().mailboxNumberSpeller.setExitButtonText(this.showOKMailbox ? 0 : 1);
    }
    
    String getCurrentPIN() {
        return this.currentPIN;
    }
    
    String getChangedPIN() {
        return this.changedPIN;
    }
    
    String getSIMCardID() {
        return this.simCardID;
    }
    
    int getCallBarringMode() {
        return this.callBarringMode;
    }
    
    void setCallBarringMode(final int callBarringMode) {
        this.callBarringMode = callBarringMode;
    }
    
    int getCallBarringAccessMode() {
        return this.callBarringAccessMode;
    }
    
    int getPINAccessMode() {
        return this.pinAccessMode;
    }
    
    void setPINAccessMode(final int pinAccessMode) {
        this.pinAccessMode = pinAccessMode;
    }
    
    void setCallBarringAccessMode(final int callBarringAccessMode) {
        this.callBarringAccessMode = callBarringAccessMode;
    }
    
    int getCallDivertingMode() {
        return this.callDivertingMode;
    }
    
    void setCallDivertingMode(final int callDivertingMode) {
        this.callDivertingMode = callDivertingMode;
    }
    
    int getCallDivertingAccessMode() {
        return this.callDivertingAccessMode;
    }
    
    void setCallDivertingAccessMode(final int callDivertingAccessMode) {
        this.callDivertingAccessMode = callDivertingAccessMode;
    }
    
    int getCallWaitingMode() {
        return this.callWaitingMode;
    }
    
    void setCallWaitingMode(final int callWaitingMode) {
        this.callWaitingMode = callWaitingMode;
    }
    
    int getCLIRAccessMode() {
        return this.clirAccessMode;
    }
    
    void setCLIRAccessMode(final int clirAccessMode) {
        this.clirAccessMode = clirAccessMode;
    }
    
    int getCodeType() {
        return this.codeType;
    }
    
    void setCodeType(final int codeType) {
        this.codeType = codeType;
        this.set.log(10000000, 197228, this.codeType);
    }
    
    void setChangedPIN(final String changedPIN) {
        this.changedPIN = changedPIN;
    }
    
    void setCurrentPIN(final String currentPIN) {
        this.currentPIN = currentPIN;
        this.set.log(10000000, 197229, this.currentPIN);
    }
    
    void setCurrentPUK(final String currentPUK) {
        this.currentPUK = currentPUK;
    }
    
    SetupButtonListener getSetupButtonListener() {
        return this.setupButtonListener;
    }
    
    public SetupChoiceListener getSetupChoiceListener() {
        return this.setupChoiceListener;
    }
    
    MessageDistributor getMsgDistributor() {
        return this.msgDistributor;
    }
    
    int getFacilityLockMode() {
        return this.facilityLockMode;
    }
    
    void setFacilityLockMode(final int facilityLockMode) {
        this.facilityLockMode = facilityLockMode;
    }
    
    static {
        SetupListener.instance = null;
    }
}
