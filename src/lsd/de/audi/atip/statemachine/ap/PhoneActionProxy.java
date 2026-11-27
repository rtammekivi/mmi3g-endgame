/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface PhoneActionProxy
extends ActionProxy {
    public static final int CALLSTACK_SCREEN_LD = 0;
    public static final int CALLSTACK_SCREEN_MC = 1;
    public static final int CALLSTACK_SCREEN_RC = 2;
    public static final int CALLSTACK_SCREEN_NONE = -1;

    public void clearNumberLabel();

    public void setPhoneBookAccessRead();

    public void setPhoneBookAccessDelete();

    public void updateConferenceMembersList();

    public void updateCallTransferList();

    public void resetMissedCallsIndicator();

    public void enterCallListScreen(int var1);

    public void exitCallListScreen(int var1);

    public void exitSOSContext();

    public void updateLockState(int var1);

    public void cancelRingingTone();

    public void setCallBarringMode(int var1);

    public void setCallDivertingMode(int var1);

    public void exitTelMem();

    public void connectedScreenEntered();

    public void enterTelApp();

    public void exitTelApp();

    public void phoneToneSetupEntered();

    public void exitNetSearch();

    public void exitNetRequest();

    public void skNWNESEPressed();

    public void flushStorage();
}

