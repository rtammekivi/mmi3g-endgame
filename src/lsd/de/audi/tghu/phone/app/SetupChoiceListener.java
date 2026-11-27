/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.phone.app;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.phone.app.ModelAccess;
import de.audi.tghu.phone.app.PhoneApplication;
import de.audi.tghu.phone.app.PhoneModelBank;
import de.audi.tghu.phone.app.SetupListener;
import de.audi.tghu.phone.app.TelephoneListener;
import de.audi.tghu.phone.app.adb.AddressBookHandler;

public class SetupChoiceListener
implements ChoiceListener {
    private LogChannel set;
    private SetupListener setupListener;
    private boolean dirtyFlag = false;

    SetupChoiceListener(LogChannel logChannel, SetupListener setupListener) {
        this.set = logChannel;
        this.setupListener = setupListener;
        this.registerListeners();
        this.initModels();
        this.set.log(10000000, 197573);
    }

    private void registerListeners() {
        PhoneModelBank phoneModelBank = ModelAccess.getModels();
        phoneModelBank.autoAnswerChoice.setChoiceListener(this);
        phoneModelBank.autoPinChoice.setChoiceListener(this);
        phoneModelBank.autoRedialChoice.setChoiceListener(this);
        phoneModelBank.networkRegistrationTypeChoice.setChoiceListener(this);
        phoneModelBank.privateModeChoice.setChoiceListener(this);
        phoneModelBank.shutDownDelayChoice.setChoiceListener(this);
        phoneModelBank.barringActivateChoice.setChoiceListener(this);
        phoneModelBank.barringCancelChoice.setChoiceListener(this);
        phoneModelBank.barringCheckChoice.setChoiceListener(this);
        phoneModelBank.callStackSortChoice.setChoiceListener(this);
        phoneModelBank.telUser3WayChoice.setChoiceListener(this);
    }

    private void initModels() {
        ModelAccess.setCallBarringActivateModel(0, 0);
        ModelAccess.setCallBarringCancelModel(0, 0);
        ModelAccess.setCallBarringCheckModel(0, 0);
        ModelAccess.setCallDivertingStateModel(0, 0);
        ModelAccess.setCallWaitingActivateModel(0, 0);
        ModelAccess.setCallWaitingDeactivateModel(0, 0);
        ModelAccess.setCallWaitingCheckModel(0, 0);
        ModelAccess.setOwnNumberSendingActivateModel(0, 0);
        ModelAccess.setOwnNumberSendingCheckModel(0, 0);
        ModelAccess.setOwnNumberSendingDeactivateModel(0, 0);
        ModelAccess.setOwnNumberSendingNetworkModel(0, 0);
    }

    public void itemSelected(int n, int n2, int n3) {
        this.set.log(10000000, 197574, (long)n, (long)n2);
        switch (n) {
            case 30038: {
                this.itemSelectedAutoAnswerChoice(n2);
                break;
            }
            case 30039: {
                this.itemSelectedAutoPINChoice(n2);
                break;
            }
            case 30040: {
                this.itemSelectedAutoRedialChoice(n2);
                break;
            }
            case 30184: {
                this.itemSelectedNetworkRegistrationTypeChoice(n2);
                break;
            }
            case 30215: {
                this.itemSelectedPrivacyModeChoice(n2);
                break;
            }
            case 30356: {
                this.itemSelectedCallStackSortChoice(n2);
                break;
            }
            case 30234: {
                this.itemSelectedShutdownDelayChoice(n2);
                this.set.log(10000000, 197575, (long)ModelAccess.getModels().shutDownDelayChoice.getValue());
                break;
            }
            case 30041: {
                this.itemSelectedBarringActivateChoice();
                break;
            }
            case 30042: {
                this.itemSelectedBarringCancelChoice();
                break;
            }
            case 30045: {
                this.itemSelectedBarringCheckChoice();
                break;
            }
            case 30368: {
                this.itemSelectedTelUser3WayChoice(n2);
                break;
            }
            default: {
                this.set.log(10000, 197576, (long)n);
            }
        }
    }

    private void itemSelectedNetworkRegistrationTypeChoice(int n) {
        this.set.log(10000000, 197577, (long)n);
        switch (n) {
            case 0: {
                this.set.log(10000000, 197578);
                ModelAccess.setNetworkRegisterStatusModel(0, 0);
                PhoneApplication.getInstance().requestNetworkRegistration("", 1);
                break;
            }
            case 1: {
                this.set.log(10000000, 197579);
                break;
            }
            default: {
                this.set.log(10000, 197580, (long)n);
                return;
            }
        }
        this.setupListener.getSetupButtonListener().keyTypedNetworkSelectionButton(n);
    }

    private void itemSelectedAutoPINChoice(int n) {
        this.set.log(10000000, 197581, (long)n);
        switch (n) {
            case 0: {
                boolean bl = this.setupListener.unsetAutoPIN();
                boolean bl2 = this.setupListener.setAutoPINFlag(0);
                if (bl && bl2) {
                    this.set.log(10000000, "itemSelectedAutoPINChoice: autoPIN and autoPINFlag switched off!");
                    break;
                }
                this.set.log(100000, "itemSelectedAutoPINChoice: autoPIN and/or autoPINFlag NOT switched off!");
                break;
            }
            case 1: {
                if (this.setupListener.setAutoPINFlag(1)) {
                    this.set.log(10000000, "itemSelectedAutoPINChoice: autoPINFlag switched on!");
                    break;
                }
                this.set.log(100000, "itemSelectedAutoPINChoice: autoPINFlag NOT switched on!");
                break;
            }
            default: {
                this.set.log(10000, 197586, (long)n);
            }
        }
    }

    private void itemSelectedAutoRedialChoice(int n) {
        this.set.log(10000000, 197587, (long)n);
        if (this.setupListener.retrieveAutoRedialFlag() == n) {
            this.set.log(10000000, 197588);
            return;
        }
        this.setDirtyFlag(true);
        switch (n) {
            case 0: {
                this.set.log(10000000, 197589);
                TelephoneListener.getInstance().getCSHandler().cancelAutoRedialTimer();
                this.setupListener.setAutoRedialFlag(n);
                break;
            }
            case 1: {
                this.setupListener.setAutoRedialFlag(n);
                break;
            }
            default: {
                this.set.log(10000, 197590, (long)n);
            }
        }
    }

    public void switchOffAutoRedialing() {
        this.set.log(10000000, 197591);
        this.itemSelectedAutoRedialChoice(0);
    }

    private void itemSelectedAutoAnswerChoice(int n) {
        this.set.log(10000000, 197592, (long)n);
        if (this.setupListener.retrieveAutoAnswerFlag() == n) {
            this.set.log(10000000, 197593);
            return;
        }
        this.setDirtyFlag(true);
        switch (n) {
            case 0: {
                this.set.log(10000000, 197594);
                TelephoneListener.getInstance().getCSHandler().cancelAutoAnswerTimer();
                this.setupListener.setAutoAnswerFlag(n);
                break;
            }
            case 1: {
                this.setupListener.setAutoAnswerFlag(n);
                break;
            }
            default: {
                this.set.log(10000, 197595, (long)n);
            }
        }
    }

    void itemSelectedPrivacyModeChoice(int n) {
        this.set.log(10000000, 197596, (long)n);
        if (this.setupListener.retrievePrivacyModeFlag() == n) {
            this.set.log(10000000, 197597);
            return;
        }
        this.setDirtyFlag(true);
        switch (n) {
            case 0: {
                this.setupListener.setPrivacyModeFlag(n);
                break;
            }
            case 1: {
                this.set.log(10000000, 197598);
                PhoneApplication.getInstance().deleteCallStack(3);
                this.setupListener.setPrivacyModeFlag(n);
                break;
            }
            default: {
                this.set.log(10000, 197599, (long)n);
                this.setupListener.setPrivacyModeFlag(0);
            }
        }
        this.set.log(10000000, 197600);
        ModelAccess.initNumberAndDTMFSpeller();
        AddressBookHandler.getInstance().updateCallListStatus();
    }

    void itemSelectedCallStackSortChoice(int n) {
        this.set.log(10000000, 197601, (long)n);
        if (this.setupListener.retrieveCallStackSortFlag() == n) {
            this.set.log(10000000, 197602);
            return;
        }
        this.setDirtyFlag(true);
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        switch (n) {
            case 0: {
                phoneApplication.revertCallstacks(false);
                break;
            }
            case 1: {
                phoneApplication.revertCallstacks(true);
                break;
            }
            default: {
                this.set.log(10000, 197603, (long)n);
                this.setupListener.setCallStackSortFlag(0);
            }
        }
    }

    private void itemSelectedShutdownDelayChoice(int n) {
        this.set.log(10000000, 197604, (long)n);
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        switch (n) {
            case 0: {
                phoneApplication.switchPowerDownDelay(0);
                break;
            }
            case 1: {
                phoneApplication.switchPowerDownDelay(1);
                break;
            }
            default: {
                this.set.log(10000, 197605, (long)n);
            }
        }
    }

    private void itemSelectedTelUser3WayChoice(int n) {
        this.set.log(10000000, "itemSelectedTelUser3WayChoice: index=%1", (long)n);
        PhoneApplication phoneApplication = PhoneApplication.getInstance();
        switch (n) {
            case 1: {
                this.set.log(10000000, "itemSelectedTelUser3WayChoice: switch off");
                phoneApplication.switchUser3WayCalling(false);
                break;
            }
            case 0: {
                this.set.log(10000000, "itemSelectedTelUser3WayChoice: switch on");
                phoneApplication.switchUser3WayCalling(true);
                break;
            }
            default: {
                this.set.log(10000, "itemSelectedTelUser3WayChoice: Unhandled index %1!", (long)n);
            }
        }
    }

    public void keyPressed(int n) {
        this.set.log(10000000, 197606, (long)n);
    }

    public void keyReleased(int n) {
        this.set.log(10000000, 197607, (long)n);
    }

    public void keyTyped(int n) {
        this.set.log(10000000, 197608, (long)n);
    }

    private void itemSelectedBarringActivateChoice() {
        this.set.log(10000000, 197609);
        ModelAccess.setCallBarringActivateModel(0, 0);
        this.setupListener.setCallBarringAccessMode(0);
        ModelAccess.getModels().barringActivateChoice.fireEvent(0);
    }

    private void itemSelectedBarringCancelChoice() {
        this.set.log(10000000, 197610);
        ModelAccess.setCallBarringCancelModel(0, 0);
        this.setupListener.setCallBarringAccessMode(1);
        ModelAccess.getModels().barringCancelChoice.fireEvent(0);
    }

    private void itemSelectedBarringCheckChoice() {
        this.set.log(10000000, 197611);
        ModelAccess.setCallBarringCheckModel(0, 0);
        this.setupListener.setCallBarringAccessMode(2);
        this.setupListener.setFacilityLockMode(1);
        PhoneApplication.getInstance().requestCallBarring("", this.setupListener.getCallBarringMode(), 2, (short)1);
        ModelAccess.getModels().barringCheckChoice.fireEvent(0);
    }

    void setDirtyFlag(boolean bl) {
        this.dirtyFlag = bl;
        this.set.log(10000000, 197612, this.dirtyFlag);
    }

    boolean isDirtyFlagSet() {
        return this.dirtyFlag;
    }
}

