/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface SettingsActionProxy
extends ActionProxy {
    public void bluetoothInquiryLeft();

    public void clearBtEntrySwitchModel();

    public void bluetoothAppLeft();

    public void bluetoothAppEntered();

    public void langFailureLeft();

    public void setCursorInBluetoothMain(int var1);

    public void bondingProgressPinReturn();

    public void obexAbortedbyHkReturn();

    public void leaveCustomerUpdate();

    public void abortSelection();

    public void abortProgress();

    public void abortProgressError();

    public void abortProgressInterrupt();

    public void abortConnectByHkReturn();

    public void settingsLangBasicCdExit();

    public void abortPairingByHkReturnDuringInquiry();

    public void startLangChangeFromPopup();

    public void readyForCustomerUpdate();

    public void settingsIncludesLeft();
}

