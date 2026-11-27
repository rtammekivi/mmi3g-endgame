// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.phone.app;

import org.dsi.ifc.telephone.CFData1;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.tghu.phone.app.common.PhoneBTGateway;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.RingtoneHandler;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.TelephoneListener;

public class SetupButtonListener implements ButtonListener
{
    private LogChannel set;
    private SetupListener setupListener;
    
    SetupButtonListener(final LogChannel set, final SetupListener setupListener) {
        this.set = set;
        this.setupListener = setupListener;
        this.registerListeners();
        this.set.log(10000000, 197755);
    }
    
    private void registerListeners() {
        final PhoneModelBank models = ModelAccess.getModels();
        models.abortActivateWaitingButton.setButtonListener(this);
        models.abortAutoReconnectButton.setButtonListener(this);
        models.abortCallDivertingButton.setButtonListener(this);
        models.abortCallBarringButton.setButtonListener(this);
        models.abortCallForwardingButton.setButtonListener(this);
        models.abortCancelWaitingButton.setButtonListener(this);
        models.abortCheckWaitingButton.setButtonListener(this);
        models.activatePinButton.setButtonListener(this);
        models.barringCancelAllButton.setButtonListener(this);
        models.callDivertingActivateButton.setButtonListener(this);
        models.callDivertingCancelButton.setButtonListener(this);
        models.callDivertingCancelAllButton.setButtonListener(this);
        models.callDivertingCheckButton.setButtonListener(this);
        models.callWaitingActivateButton.setButtonListener(this);
        models.callWaitingCheckButton.setButtonListener(this);
        models.callWaitingDeactivateButton.setButtonListener(this);
        models.cancelNetworkConnectionButton.setButtonListener(this);
        models.cancelNetworkSearchButton.setButtonListener(this);
        models.cancelOwnNumberActivateButton.setButtonListener(this);
        models.cancelOwnNumberCheckButton.setButtonListener(this);
        models.cancelOwnNumberDeactivateButton.setButtonListener(this);
        models.cancelOwnNumberNetworkButton.setButtonListener(this);
        models.cancelSupplementaryServiceRequestButton.setButtonListener(this);
        models.changeRingToneButton.setButtonListener(this);
        models.deactivatePinButton.setButtonListener(this);
        models.deleteAllDialedButton.setButtonListener(this);
        models.deleteAllMissedButton.setButtonListener(this);
        models.deleteAllReceivedButton.setButtonListener(this);
        models.deleteAllCallstacksButton.setButtonListener(this);
        models.networkSelectionButton.setButtonListener(this);
        models.ownNumberActivateButton.setButtonListener(this);
        models.ownNumberCheckButton.setButtonListener(this);
        models.ownNumberDeactivateButton.setButtonListener(this);
        models.ownNumberNetworkButton.setButtonListener(this);
        models.pinDontSaveButton.setButtonListener(this);
        models.pinSaveButton.setButtonListener(this);
        models.savePinAutoButton.setButtonListener(this);
        models.switchOffButton.setButtonListener(this);
        models.switchOnButton.setButtonListener(this);
        models.telBtSearchMobilesButton.setButtonListener(this);
        models.mailboxNumberTextfield.setButtonListener(this);
        models.telActivateBluetoothButton.setButtonListener(this);
    }
    
    public void keyPressed(final int n) {
        this.set.log(10000000, 197756, n);
    }
    
    public void keyReleased(final int n) {
        this.set.log(10000000, 197757, n);
    }
    
    public void keyTyped(final int n) {
        this.set.log(10000000, 197758, n);
        final PhoneApplication instance = PhoneApplication.getInstance();
        final PhoneBTGateway instance2 = PhoneBTGateway.getInstance();
        final HMIModel model = ModelAccess.getModel(n);
        switch (n) {
            case 30001:
            case 30003:
            case 30004:
            case 30005:
            case 30006:
            case 30007:
            case 30115:
            case 30116:
            case 30117:
            case 30118:
            case 30119: {
                instance.requestAbortServiceCode();
                model.fireEvent(0);
                break;
            }
            case 30069: {
                this.keyTypedCallDivertingActivateButton();
                break;
            }
            case 30070: {
                this.keyTypedCallDivertingCancelButton();
                break;
            }
            case 30071: {
                this.keyTypedCallDivertingCancelAllButton();
                break;
            }
            case 30072: {
                this.keyTypedCallDivertingCheckButton();
                break;
            }
            case 30113: {
                instance.requestAbortNetworkRegistration();
                break;
            }
            case 30114: {
                instance.requestAbortNetworkSearch();
                model.fireEvent(0);
                break;
            }
            case 30011: {
                this.keyTypedActivatePINButton();
                break;
            }
            case 30138: {
                this.keyTypedDeactivatePINButton();
                break;
            }
            case 30211: {
                this.keyTypedPINSaveButton();
                break;
            }
            case 30209: {
                this.keyTypedPINDontSaveButton();
                break;
            }
            case 30225: {
                this.keyTypedPINAutoButton();
                break;
            }
            case 30140: {
                instance.deleteCallStack(0);
                model.fireEvent(0);
                break;
            }
            case 30141: {
                instance.deleteCallStack(2);
                model.fireEvent(0);
                break;
            }
            case 30142: {
                instance.deleteCallStack(1);
                model.fireEvent(0);
                break;
            }
            case 30139: {
                instance.deleteCallStack(3);
                model.fireEvent(0);
                break;
            }
            case 30096: {
                this.keyTypedCallWaitingActivateButton();
                break;
            }
            case 30097: {
                this.keyTypedCallWaitingCheckButton();
                break;
            }
            case 30099: {
                this.keyTypedCallWaitingDeactivateButton();
                break;
            }
            case 30197: {
                this.keyTypedOwnNumberActivateButton();
                break;
            }
            case 30199: {
                this.keyTypedOwnNumberCheckButton();
                break;
            }
            case 30201: {
                this.keyTypedOwnNumberDeactivateButton();
                break;
            }
            case 30203: {
                this.keyTypedOwnNumberNetworkButton();
                break;
            }
            case 30298: {
                this.keyTypedSwitchOffButton();
                break;
            }
            case 30299: {
                instance.switchPhone(true);
                break;
            }
            case 30043: {
                ModelAccess.setCallBarringCancelModel(0, 0);
                this.setupListener.setCallBarringMode(6);
                this.setupListener.setCallBarringAccessMode(1);
                model.fireEvent(0);
                break;
            }
            case 30125: {
                RingtoneHandler.getInstance().setSelectedRingTone();
                model.fireEvent(0);
                break;
            }
            case 30187: {
                this.keyTypedNetworkSelectionButton(1);
                break;
            }
            case 30178: {
                final String text1 = ModelAccess.getModels().mailboxNumberTextfield.getText1();
                this.setupListener.setExitButtonInMailboxSpeller(text1 == null || text1.equals("") ? false : true);
                model.fireEvent(0);
                break;
            }
            case 30301: {
                instance2.searchForMobiles();
                model.fireEvent(0);
                break;
            }
            case 30002: {
                instance2.abortReconnect();
                model.fireEvent(0);
                break;
            }
            case 30300: {
                instance2.activateBluetooth();
                model.fireEvent(0);
                break;
            }
            default: {
                this.set.log(10000, 197759, n);
                break;
            }
        }
    }
    
    private void keyTypedSwitchOffButton() {
        final PhoneApplication instance = PhoneApplication.getInstance();
        final int telMode = TelephoneListener.getInstance().getTelMode();
        if (telMode != 3) {
            this.set.log(10000000, 197760, telMode, 3L);
            instance.hangup(255);
        }
        instance.switchPhone(false);
        ModelAccess.getModels().switchOffButton.fireEvent(0);
    }
    
    void keyTypedNetworkSelectionButton(final int requestedNetworkRegistrationTypeModel) {
        this.set.log(10000000, "keyTypedNetworkSelectionButton: regType=%1", requestedNetworkRegistrationTypeModel);
        ModelAccess.setRequestedNetworkRegistrationTypeModel(requestedNetworkRegistrationTypeModel);
        if (requestedNetworkRegistrationTypeModel == 1) {
            this.set.log(10000000, "keyTypedNetworkSelectionButton: Manual registration requested, requesting network search!");
            ModelAccess.setNetworkSearchStatusModel(0, 0);
            PhoneApplication.getInstance().requestNetworkSearch();
        }
        else {
            this.set.log(10000000, "keyTypedNetworkSelectionButton: Automatic registration requested => NOP!");
        }
        ModelAccess.getModels().networkSelectionButton.fireEvent(0);
    }
    
    private void keyTypedCallDivertingActivateButton() {
        this.set.log(10000000, 197761);
        this.setupListener.setCallDivertingAccessMode(3);
        ModelAccess.initSpellerModel(30073, 0, 40);
        ModelAccess.getModels().callDivertingActivateButton.fireEvent(0);
    }
    
    private void keyTypedCallDivertingCancelButton() {
        this.set.log((int)10000000, (int)197762);
        int n = 4;
        this.setupListener.setCallDivertingAccessMode((int)n);
        ModelAccess.setCallDivertingStateModel((int)0, (int)0);
        CFData1 cFData1 = new CFData1((int)n, (int)this.setupListener.retrieveTelConditionForDiverting(), (String)"", (short)this.setupListener.retrieveTelClassForDiverting(), (short)129, (short)0);
        PhoneApplication.getInstance().requestCallForwarding(new CFData1[]{cFData1});
        ModelAccess.getModels().callDivertingCancelButton.fireEvent((int)0);
    }
    
    private void keyTypedCallDivertingCancelAllButton() {
        this.set.log((int)10000000, (int)197763);
        int n = 4;
        this.setupListener.setCallDivertingMode((int)0);
        this.setupListener.setCallDivertingAccessMode((int)n);
        ModelAccess.setCallDivertingStateModel((int)0, (int)0);
        int n2 = 4;
        short s = 129;
        short s2 = 0;
        CFData1 cFData1 = new CFData1((int)n, (int)n2, (String)"", (short)1, (short)s, (short)s2);
        CFData1 cFData12 = new CFData1((int)n, (int)n2, (String)"", (short)2, (short)s, (short)s2);
        CFData1 cFData13 = new CFData1((int)n, (int)n2, (String)"", (short)4, (short)s, (short)s2);
        PhoneApplication.getInstance().requestCallForwarding(new CFData1[]{cFData1, cFData12, cFData13});
        ModelAccess.getModels().callDivertingCancelAllButton.fireEvent((int)0);
    }
    
    private void keyTypedCallDivertingCheckButton() {
        this.set.log((int)10000000, (int)197764);
        int n = 2;
        this.setupListener.setCallDivertingAccessMode((int)n);
        ModelAccess.setCallDivertingStateModel((int)0, (int)0);
        CFData1 cFData1 = new CFData1((int)n, (int)this.setupListener.retrieveTelConditionForDiverting(), (String)"", (short)this.setupListener.retrieveTelClassForDiverting(), (short)129, (short)0);
        PhoneApplication.getInstance().requestCallForwarding(new CFData1[]{cFData1});
        ModelAccess.getModels().callDivertingCheckButton.fireEvent((int)0);
    }
    
    private void keyTypedActivatePINButton() {
        this.set.log(10000000, 197765);
        ModelAccess.initSpellerModel(30149, 4, 8);
        this.setupListener.setPINAccessMode(0);
        ModelAccess.setDisablePINStateModel(0, 0);
        ModelAccess.getModels().activatePinButton.fireEvent(0);
    }
    
    private void keyTypedDeactivatePINButton() {
        this.set.log(10000000, 197766);
        ModelAccess.initSpellerModel(30149, 4, 8);
        this.setupListener.setPINAccessMode(1);
        ModelAccess.setDisablePINStateModel(0, 0);
        ModelAccess.getModels().deactivatePinButton.fireEvent(0);
    }
    
    private void keyTypedPINAutoButton() {
        this.set.log(10000000, 197767);
        String string = this.setupListener.getChangedPIN();
        boolean bl = this.setupListener.setAutoPIN(string);
        if (bl) {
            this.set.log(10000000, 197768, (Object)string);
        } else {
            this.set.log(100000, 197769, (Object)string);
        }
        ModelAccess.getModels().savePinAutoButton.fireEvent(0);
    }
    
    private void keyTypedPINSaveButton() {
        this.set.log(10000000, 197770);
        final String currentPIN = this.setupListener.getCurrentPIN();
        this.setupListener.setCurrentPIN("");
        if (this.setupListener.setAutoPIN(currentPIN)) {
            this.set.log(10000000, "keyTypedPINSaveButton: curPIN %1 saved for automatic entry!", currentPIN);
        }
        else {
            this.set.log(100000, "curPIN %1 NOT saved!", currentPIN);
        }
        ModelAccess.setPINSaveDialogModel(0);
        ModelAccess.getModels().pinSaveButton.fireEvent(0);
    }
    
    private void keyTypedPINDontSaveButton() {
        this.set.log(10000000, 197773);
        if (this.setupListener.unsetAutoPIN()) {
            this.set.log(10000000, "keyTypedPINDontSaveButton: autoPIN deleted!");
        }
        else {
            this.set.log(100000, "keyTypedPINDontSaveButton: autoPIN NOT deleted!");
        }
        ModelAccess.setPINSaveDialogModel(0);
        ModelAccess.getModels().pinDontSaveButton.fireEvent(0);
    }
    
    private void keyTypedCallWaitingActivateButton() {
        this.set.log(10000000, 197776);
        ModelAccess.setCallWaitingActivateModel(0, 0);
        this.setupListener.setCallWaitingMode(1);
        PhoneApplication.getInstance().requestCallWaiting(1, (short)1);
        ModelAccess.getModels().callWaitingActivateButton.fireEvent(0);
    }
    
    private void keyTypedCallWaitingCheckButton() {
        this.set.log(10000000, 197777);
        ModelAccess.setCallWaitingCheckModel(0, 0);
        this.setupListener.setCallWaitingMode(2);
        PhoneApplication.getInstance().requestCallWaiting(2, (short)1);
        ModelAccess.getModels().callWaitingCheckButton.fireEvent(0);
    }
    
    private void keyTypedCallWaitingDeactivateButton() {
        this.set.log(10000000, 197778);
        ModelAccess.setCallWaitingDeactivateModel(0, 0);
        this.setupListener.setCallWaitingMode(0);
        PhoneApplication.getInstance().requestCallWaiting(0, (short)1);
        ModelAccess.getModels().callWaitingDeactivateButton.fireEvent(0);
    }
    
    private void keyTypedOwnNumberActivateButton() {
        this.set.log(10000000, 197779);
        ModelAccess.setOwnNumberSendingActivateModel(0, 0);
        this.setupListener.setCLIRAccessMode(2);
        PhoneApplication.getInstance().requestCLIR(2);
        ModelAccess.getModels().ownNumberActivateButton.fireEvent(0);
    }
    
    private void keyTypedOwnNumberCheckButton() {
        this.set.log(10000000, 197780);
        ModelAccess.setOwnNumberSendingCheckModel(0, 0);
        this.setupListener.setCLIRAccessMode(3);
        PhoneApplication.getInstance().requestCLIR(3);
        ModelAccess.getModels().ownNumberCheckButton.fireEvent(0);
    }
    
    private void keyTypedOwnNumberDeactivateButton() {
        this.set.log(10000000, 197781);
        ModelAccess.setOwnNumberSendingDeactivateModel(0, 0);
        this.setupListener.setCLIRAccessMode(1);
        PhoneApplication.getInstance().requestCLIR(1);
        ModelAccess.getModels().ownNumberDeactivateButton.fireEvent(0);
    }
    
    private void keyTypedOwnNumberNetworkButton() {
        this.set.log(10000000, 197782);
        ModelAccess.setOwnNumberSendingNetworkModel(0, 0);
        this.setupListener.setCLIRAccessMode(0);
        PhoneApplication.getInstance().requestCLIR(0);
        ModelAccess.getModels().ownNumberNetworkButton.fireEvent(0);
    }
}
